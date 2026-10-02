"""Directed tests for the coverage gaps left by the image tests.

Images (MNIST test-set indices) were chosen with the bit-exact golden model
(model/full_golden_model.py) over the first 1,000 test images:
  7    first 9 in the test set (result_class bit 3)
  61   first 8 in the test set (result_class bit 3)
  236  first image whose conv1 requantization exceeds 127 before the clip (max 128)
  60   first image whose conv2 requantization exceeds 127 before the clip (max 130)
  54   first image whose fc1 requantization exceeds 127 before the clip (max 133)
AXI: reads of 0x0 and 0xC (both return 0), and an unaligned read and write at
0x3, which take the default arm of each address decoder and must change nothing.
"""
import os
import sys

import cocotb
import numpy as np
from cocotb.clock import Clock

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import test_real_mnist as base  # helpers only; its tests are not collected here
from common.mnist_input import quantize_pixel, load_mnist  # path set by base
import full_golden_model as golden  # path set by base

IMAGES = [(7, "first 9"), (61, "first 8"), (236, "conv1 clip"),
          (60, "conv2 clip"), (54, "fc1 clip")]


def golden_digit(pixels, params):
    sp = [q - 256 if q > 127 else q for q in (quantize_pixel(int(b)) for b in pixels)]
    d, _ = golden.predict(np.array(sp, dtype=np.int64), params)
    return int(d)


@cocotb.test()
async def test_axi_unmapped_and_unaligned(dut):
    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())
    await base.reset_dut(dut)
    status0 = await base.axi_read(dut, base.AXI_STATUS)
    for a in (0x0, 0xC, 0x3):
        v = await base.axi_read(dut, a)
        assert v == 0, f"read 0x{a:X} returned 0x{v:08X}, expected 0"
        cocotb.log.info(f"AXI read 0x{a:X} = 0x{v:08X}")
    await base.axi_write(dut, 0x3, 0xFFFFFFFF)
    for _ in range(5):
        await base.RisingEdge(dut.clk)
    status1 = await base.axi_read(dut, base.AXI_STATUS)
    state = int(dut.u_fsm.state.value)
    cocotb.log.info(f"unaligned write 0x3: status 0x{status0:X} -> 0x{status1:X}, controller state {state}")
    assert status1 == status0, "unaligned write changed STATUS"
    assert state == 0, "unaligned write moved the controller out of IDLE"


@cocotb.test()
async def test_saturation_and_digits_8_9(dut):
    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())
    await base.reset_dut(dut)
    imgs, labels = load_mnist(max(i for i, _ in IMAGES) + 1)
    params = golden.load_params()
    bad = []
    for idx, why in IMAGES:
        rtl = await base.run_real_inference(dut, imgs[idx], idx)
        py = golden_digit(imgs[idx], params)
        cocotb.log.info(f"Gap image {idx} ({why}): label={int(labels[idx])} golden={py} rtl={rtl}")
        if rtl != py:
            bad.append((idx, py, rtl))
        await base.reset_dut(dut)
    assert not bad, f"RTL differs from the golden model: {bad}"


FSM_REGS = {
    "fsm_controller.state": lambda d: int(d.u_fsm.state.value),
    "fsm_controller.(state,sub)": lambda d: (int(d.u_fsm.state.value), int(d.u_fsm.sub.value)),
    "conv_engine.state": lambda d: int(d.u_conv.state.value),
    "fc_layer.state": lambda d: int(d.u_fc.state.value),
    "top.bload_state": lambda d: int(d.bload_state.value),
}
FSM_DECLARED = {"fsm_controller.state": set(range(10)), "conv_engine.state": set(range(9)),
                "fc_layer.state": set(range(5)), "top.bload_state": set(range(5))}


async def _watch_fsms(dut, seen, arcs, run):
    prev = {}
    while run["on"]:
        await base.RisingEdge(dut.clk)
        for name, get in FSM_REGS.items():
            try:
                v = get(dut)
            except ValueError:
                continue
            seen[name].add(v)
            p = prev.get(name)
            if p is not None and p != v:
                arcs[name].add((p, v))
            prev[name] = v


@cocotb.test()
async def test_fsm_state_arc_monitor(dut):
    """Every state and every state change of the five state registers over one
    full inference plus the return to IDLE; written to FSM_COV_OUT as JSON."""
    import json
    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())
    await base.reset_dut(dut)
    seen = {k: set() for k in FSM_REGS}
    arcs = {k: set() for k in FSM_REGS}
    run = {"on": True}
    cocotb.start_soon(_watch_fsms(dut, seen, arcs, run))
    imgs, _ = load_mnist(1)
    await base.run_real_inference(dut, imgs[0], 0)
    await base.reset_dut(dut)
    for _ in range(5):
        await base.RisingEdge(dut.clk)
    run["on"] = False
    out = {k: {"states": sorted(map(str, seen[k])), "arcs": sorted("%s->%s" % a for a in arcs[k])} for k in FSM_REGS}
    path = os.environ.get("FSM_COV_OUT")
    if path:
        with open(path, "w") as f:
            json.dump(out, f, indent=1)
    for k in FSM_REGS:
        cocotb.log.info(f"FSM {k}: {len(seen[k])} states {sorted(seen[k])}; {len(arcs[k])} arcs {sorted(arcs[k])}")
    missing = {k: sorted(FSM_DECLARED[k] - seen[k]) for k in FSM_DECLARED if FSM_DECLARED[k] - seen[k]}
    assert not missing, f"declared states never entered: {missing}"
