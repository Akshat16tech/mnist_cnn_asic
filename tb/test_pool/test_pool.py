"""
test_pool — unit tests for the LIVE inline pooling path in mnist_cnn_top.v.

WHY THIS FILE EXISTS
--------------------
This testbench used to target `max_pool.v`, a module that was deleted after
being confirmed dead. The real pooling logic is inline in mnist_cnn_top.v:

    mp_feed_cnt / mp_acc_r  -> 4-way max accumulator
    mp_relu_clip            -> clamp to [0,127]
    pool_out_captured_r     -> the captured window result
    pool_wr_en_r / pool_wr_addr_r -> the write bus into feature_buffer

Because that logic is not a module, it cannot be elaborated standalone. These
tests therefore elaborate the full top and monitor the pooling *write bus*.
That makes them integration-level in mechanism but unit-level in scope: the
expected values are computed from what the RTL's own conv stage actually wrote,
NOT from a software model of conv. So a conv bug cannot make these tests fail,
and cannot make them pass either. They test pooling and only pooling.

(If pooling is ever extracted into a real module, these same expectations port
over unchanged and the tests become true unit tests. That extraction is a
separate change and is deliberately not done here.)

CHECKER DISCIPLINE (D-008)
--------------------------
Four measurement defects were found on 2026-08-11/12, and every one of them is
avoided here deliberately:

  * ungated monitor         -> writes are bucketed by fsm_state, and pool writes
                               are separated from conv writes by pool_wr_en_r.
  * positional comparison   -> every comparison is keyed by the RTL's OWN
                               address (pool_wr_addr_r), never by arrival index.
  * post-hoc buffer read    -> nothing is read out of feature_buffer after the
                               run; values are captured on the write bus at the
                               cycle they are written, before POOL2 can overwrite
                               bank1[0..399].
  * stimulus not adequate   -> test_stimulus_exercises_all_four_positions asserts
                               the chosen image actually puts the window maximum
                               in each of the 4 positions somewhere. Without it,
                               a degenerate image could pass while the RTL only
                               ever looked at one sample -- which is exactly the
                               defect the deleted max_pool.v had.
"""

import os
import sys
sys.path.insert(0, os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')))
from common.mnist_input import quantize_pixel, load_mnist
import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge, ReadOnly
import numpy as np

AXI_CTRL, AXI_STATUS, AXI_RESULT, AXI_ADDR = 0x0, 0x4, 0x8, 0xC

ST_CONV1, ST_POOL1, ST_CONV2, ST_POOL2 = 2, 3, 4, 5

# Geometry, from fsm_controller.v / mnist_cnn_top.v pool_total
CONV1_W, CONV1_CH = 26, 8      # 26x26x8 = 5408
POOL1_W, POOL1_N = 13, 1352    # 13x13x8
CONV2_W, CONV2_CH = 11, 16     # 11x11x16 = 1936
POOL2_W, POOL2_N = 5, 400      # 5x5x16

IMAGE_INDEX = 0                # same image the D-008 trace used, for comparability

# quantizer and loader: common/mnist_input.py


def load_image(index):
    return load_mnist(1, offset=index)[0][0]


async def axi_write(dut, addr, data):
    """Holds valids THROUGH the ready pulse -- the slave latches on
    (awvalid && awready && wvalid && wready) and both readys are single-cycle.
    Dropping them early is the bug behind several 'every image predicts 5' runs."""
    await RisingEdge(dut.clk)
    dut.s_awaddr.value, dut.s_awvalid.value = addr, 1
    dut.s_wdata.value, dut.s_wvalid.value = data, 1
    dut.s_bready.value = 1
    for _ in range(20):
        await RisingEdge(dut.clk)
        if dut.s_awready.value == 1 and dut.s_wready.value == 1:
            break
    await RisingEdge(dut.clk)
    dut.s_awvalid.value = 0
    dut.s_wvalid.value = 0


WEIGHT_HEX = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "weights", "hex", "weights_all.hex")


async def write_weights(dut):
    """Host weight stream: all 14,344 weight bytes as 3,586 little-endian words
    at AXI 0x4. Each write is held until the slave accepts it (the loader stalls
    wready while its 2 KB window is full)."""
    with open(WEIGHT_HEX) as f:
        b = [int(l, 16) for l in f if l.strip()]
    assert len(b) == 14344, len(b)
    for i in range(0, len(b), 4):
        w = b[i] | (b[i + 1] << 8) | (b[i + 2] << 16) | (b[i + 3] << 24)
        await RisingEdge(dut.clk)
        dut.s_awaddr.value = 0x4
        dut.s_awvalid.value = 1
        dut.s_wdata.value = w
        dut.s_wvalid.value = 1
        dut.s_bready.value = 1
        for _ in range(2000000):
            await RisingEdge(dut.clk)
            if dut.s_awready.value == 1 and dut.s_wready.value == 1:
                break
        else:
            assert False, f"weight word {i // 4} never accepted"
        await RisingEdge(dut.clk)
        dut.s_awvalid.value = 0
        dut.s_wvalid.value = 0


async def axi_read(dut, addr):
    await RisingEdge(dut.clk)
    dut.s_araddr.value, dut.s_arvalid.value = addr, 1
    dut.s_rready.value = 1
    for _ in range(20):
        await RisingEdge(dut.clk)
        if dut.s_arready.value == 1:
            break
    await RisingEdge(dut.clk)
    val = int(dut.s_rdata.value)
    dut.s_arvalid.value = 0
    return val


async def reset_dut(dut):
    dut.rst.value = 1
    for sig in ("s_awaddr", "s_awvalid", "s_wdata", "s_wvalid",
                "s_bready", "s_araddr", "s_arvalid", "s_rready"):
        getattr(dut, sig).value = 0
    for _ in range(8):
        await RisingEdge(dut.clk)
    dut.rst.value = 0
    for _ in range(2):
        await RisingEdge(dut.clk)


# --------------------------------------------------------------------------
# One inference, captured once, shared by every test in this module.
# --------------------------------------------------------------------------
CAP = {}


async def write_bus_monitor(dut, cap):
    """Bucket every feature_buffer write by fsm_state, keyed by the RTL's own
    address. Pool writes are identified by pool_wr_en_r, which is what actually
    drives the write mux -- not by state alone, because the final pool write of
    a phase can land as the state advances."""
    # The last output group of a conv phase drains a few cycles after
    # fsm_state has moved on, so a non-pool write shortly after a conv phase
    # still belongs to that phase.
    TRAIL = 16
    last_conv, since_conv = None, TRAIL + 1
    while True:
        await RisingEdge(dut.clk)
        await ReadOnly()
        try:
            state = int(dut.fsm_state.value)
            if state == ST_CONV1:
                last_conv, since_conv = "conv1", 0
            elif state == ST_CONV2:
                last_conv, since_conv = "conv2", 0
            else:
                since_conv += 1
            if int(dut.fb_wr_en.value) != 1:
                continue
            addr = int(dut.fb_wr_addr.value)
            data = int(dut.fb_wr_data.value)
            if int(dut.pool_wr_en_r.value) == 1:
                cap["pool_order"].append((addr, data))
            elif last_conv and since_conv <= TRAIL:
                cap[last_conv][addr] = data
        except Exception:
            pass


async def ensure_run(dut):
    """Run the inference exactly once for the whole module."""
    if CAP.get("done"):
        return CAP

    CAP.update({"conv1": {}, "conv2": {}, "pool_order": [], "done": False})

    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())
    await reset_dut(dut)
    cocotb.start_soon(write_bus_monitor(dut, CAP))

    pixels = load_image(IMAGE_INDEX)
    for i, px in enumerate(pixels):
        await axi_write(dut, AXI_ADDR, i)
        await axi_write(dut, AXI_RESULT, quantize_pixel(int(px)))
    await axi_write(dut, AXI_CTRL, 1); cocotb.start_soon(write_weights(dut))

    for _ in range(500000):
        await RisingEdge(dut.clk)
        if (await axi_read(dut, AXI_STATUS)) & 0x1:
            break
    else:
        assert False, "inference never asserted done"

    CAP["done"] = True
    cocotb.log.info(
        f"captured: conv1={len(CAP['conv1'])} conv2={len(CAP['conv2'])} "
        f"pool_writes={len(CAP['pool_order'])}")
    return CAP


def split_pool_phases(pool_order):
    """POOL1 completes before POOL2 begins, so the first POOL1_N writes are
    POOL1's and the next POOL2_N are POOL2's. Returns address-keyed dicts."""
    p1 = {addr: data for addr, data in pool_order[:POOL1_N]}
    p2 = {addr: data for addr, data in pool_order[POOL1_N:POOL1_N + POOL2_N]}
    return p1, p2


def expected_pool(src, src_w, n_ch, out_w, ch_stride_in_src):
    """2x2 max-pool of the RTL's own conv output.

    src is keyed conv-style: addr = pixel*n_ch + ch  (pixel-major, channel-minor)
    result is keyed pool-style: addr = ch*out_w*out_w + prow*out_w + pcol
    (channel-major -- pool_out_cnt is a plain contiguous counter incrementing
    col fastest, then row, then channel)."""
    exp, argpos = {}, {}
    for ch in range(n_ch):
        for prow in range(out_w):
            for pcol in range(out_w):
                samples = []
                for dr in (0, 1):
                    for dc in (0, 1):
                        pix = (2 * prow + dr) * src_w + (2 * pcol + dc)
                        samples.append(src[pix * ch_stride_in_src + ch])
                out_addr = ch * out_w * out_w + prow * out_w + pcol
                exp[out_addr] = max(samples)
                argpos[out_addr] = samples.index(max(samples))
    return exp, argpos


@cocotb.test()
async def test_pool_write_counts_and_addresses(dut):
    """The count and address range of pooling writes.

    This is the assertion that would have made the 2026-08-11 '1752 vs 1352'
    confusion self-evident: 1752 is correct for the write bus as a whole
    (1352 POOL1 + 400 POOL2), and only looks like an error if the observer is
    not separating the two phases."""
    cap = await ensure_run(dut)
    total = len(cap["pool_order"])
    assert total == POOL1_N + POOL2_N, (
        f"expected {POOL1_N}+{POOL2_N}={POOL1_N + POOL2_N} pooling writes, got {total}")

    p1, p2 = split_pool_phases(cap["pool_order"])
    assert len(p1) == POOL1_N, f"POOL1 wrote {len(p1)} distinct addresses, expected {POOL1_N}"
    assert len(p2) == POOL2_N, f"POOL2 wrote {len(p2)} distinct addresses, expected {POOL2_N}"
    assert set(p1) == set(range(POOL1_N)), "POOL1 addresses are not contiguous 0..1351"
    assert set(p2) == set(range(POOL2_N)), "POOL2 addresses are not contiguous 0..399"


@cocotb.test()
async def test_pool1_reduces_conv1_correctly(dut):
    """Every POOL1 output is the 2x2 max of the conv1 values the RTL itself wrote."""
    cap = await ensure_run(dut)
    assert len(cap["conv1"]) == CONV1_W * CONV1_W * CONV1_CH, (
        f"conv1 capture incomplete: {len(cap['conv1'])} of {CONV1_W*CONV1_W*CONV1_CH}")

    p1, _ = split_pool_phases(cap["pool_order"])
    exp, _ = expected_pool(cap["conv1"], CONV1_W, CONV1_CH, POOL1_W, CONV1_CH)

    bad = [(a, exp[a], p1.get(a)) for a in sorted(exp) if p1.get(a) != exp[a]]
    assert not bad, (f"POOL1: {len(bad)}/{POOL1_N} windows wrong. "
                     f"First 10 (addr, expected, rtl): {bad[:10]}")


@cocotb.test()
async def test_pool2_reduces_conv2_correctly(dut):
    """Every POOL2 output is the 2x2 max of the conv2 values the RTL itself wrote.

    11 is odd, so the last row/column of conv2 is dropped by design (11 -> 5)."""
    cap = await ensure_run(dut)
    assert len(cap["conv2"]) == CONV2_W * CONV2_W * CONV2_CH, (
        f"conv2 capture incomplete: {len(cap['conv2'])} of {CONV2_W*CONV2_W*CONV2_CH}")

    _, p2 = split_pool_phases(cap["pool_order"])
    exp, _ = expected_pool(cap["conv2"], CONV2_W, CONV2_CH, POOL2_W, CONV2_CH)

    bad = [(a, exp[a], p2.get(a)) for a in sorted(exp) if p2.get(a) != exp[a]]
    assert not bad, (f"POOL2: {len(bad)}/{POOL2_N} windows wrong. "
                     f"First 10 (addr, expected, rtl): {bad[:10]}")


@cocotb.test()
async def test_stimulus_exercises_all_four_positions(dut):
    """Stimulus adequacy, not RTL behaviour.

    mp_feed_cnt walks 4 samples per window. If this image happened to put the
    maximum at position 0 in every window, the two tests above would pass even
    against an accumulator that ignored samples 1..3 -- which is precisely the
    defect the deleted max_pool.v had (acc_in_1..3 hardwired to 0). Assert the
    image is discriminating before trusting a pass."""
    cap = await ensure_run(dut)
    _, argpos = expected_pool(cap["conv1"], CONV1_W, CONV1_CH, POOL1_W, CONV1_CH)
    hist = {p: sum(1 for v in argpos.values() if v == p) for p in range(4)}
    cocotb.log.info(f"POOL1 window-max position histogram: {hist}")
    missing = [p for p, n in hist.items() if n == 0]
    assert not missing, (
        f"image {IMAGE_INDEX} never places the window max at position(s) {missing}; "
        f"this stimulus cannot detect a partially-connected 4-way reduce. "
        f"histogram={hist}")


@cocotb.test()
async def test_pool_outputs_within_relu_clip_range(dut):
    """mp_relu_clip clamps to [0,127]. Nothing on the write bus may escape it."""
    cap = await ensure_run(dut)
    out_of_range = [(a, d) for a, d in cap["pool_order"] if not (0 <= d <= 127)]
    assert not out_of_range, (
        f"{len(out_of_range)} pooled values outside [0,127]: {out_of_range[:10]}")
