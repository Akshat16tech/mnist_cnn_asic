"""Directed host-interface tests for mnist_cnn_top.
Back-to-back runs, the done pulse, RESULT before done, slow polling,
reset mid-run and start while busy. Run with MODULE=test_directed."""
import os
import sys
import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge
import numpy as np

sys.path.insert(0, os.environ.get("TB_TOP_DIR", os.path.dirname(os.path.abspath(__file__))))
from test_real_mnist import axi_write, axi_read, reset_dut, WEIGHT_HEX
from test_real_mnist import AXI_CTRL, AXI_STATUS, AXI_RESULT, AXI_ADDR
from common.mnist_input import quantize_pixel, load_mnist
import full_golden_model as golden

NORMAL_CLOCKS = 347627


def _words():
    with open(WEIGHT_HEX) as f:
        b = [int(l, 16) for l in f if l.strip()]
    assert len(b) == 14344, len(b)
    return [b[i] | (b[i + 1] << 8) | (b[i + 2] << 16) | (b[i + 3] << 24) for i in range(0, len(b), 4)]


WORDS = _words()
_P = []


def golden_digit(pixels):
    if not _P:
        _P.append(golden.load_params())
    sp = [q - 256 if q > 127 else q for q in (quantize_pixel(int(b)) for b in pixels)]
    d, _ = golden.predict(np.array(sp, dtype=np.int64), _P[0])
    return int(d)


class Counter:
    def __init__(self):
        self.n = 0


async def count_clocks(dut, c):
    while True:
        await RisingEdge(dut.clk)
        c.n += 1


async def watch_done(dut, widths):
    run = 0
    while True:
        await RisingEdge(dut.clk)
        if int(dut.u_fsm.inference_done.value) == 1:
            run += 1
        elif run:
            widths.append(run)
            run = 0


async def load_pixels(dut, pixels):
    for i, px in enumerate(pixels):
        await axi_write(dut, AXI_ADDR, i)
        await axi_write(dut, AXI_RESULT, quantize_pixel(int(px)))


async def stream(dut, inject_at, log):
    for n, w in enumerate(WORDS):
        if inject_at is not None and n == inject_at:
            await axi_write(dut, AXI_CTRL, 1)
            for _ in range(3):
                await RisingEdge(dut.clk)
            log["busy_after_inject"] = int(dut.u_fsm.busy.value)
            log["w_loaded_after_inject"] = int(dut.w_loaded.value)
            log["state_at_inject"] = int(dut.u_fsm.state.value)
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
            assert False, f"weight word {n} never accepted"
        await RisingEdge(dut.clk)
        dut.s_awvalid.value = 0
        dut.s_wvalid.value = 0
    log["words_sent"] = len(WORDS)


def stop(task):
    if task.done():
        return
    if hasattr(task, "cancel"):
        task.cancel()
    else:
        task.kill()


async def run_image(dut, c, pixels, poll_gap=0, limit=NORMAL_CLOCKS * 2, inject_at=None, mid_read_at=None):
    await load_pixels(dut, pixels)
    await axi_write(dut, AXI_CTRL, 1)
    t0 = c.n
    r = dict(done_reads=0, busy_seen=False, mid_result=None, finished=False, digit=None)
    task = cocotb.start_soon(stream(dut, inject_at, r))
    while c.n - t0 < limit:
        for _ in range(poll_gap):
            await RisingEdge(dut.clk)
        if mid_read_at is not None and r["mid_result"] is None and c.n - t0 >= mid_read_at:
            r["mid_result"] = (await axi_read(dut, AXI_RESULT)) & 0xF
        s = await axi_read(dut, AXI_STATUS)
        if r.get("first_status") is None:
            r["first_status"] = s
        if s & 2:
            r["busy_seen"] = True
        if s & 1:
            r["done_reads"] += 1
        if r["busy_seen"] and not (s & 2):
            r["finished"] = True
            break
    r["clocks"] = c.n - t0
    r["state_end"] = int(dut.u_fsm.state.value)
    r["w_loaded_end"] = int(dut.w_loaded.value)
    if r["finished"]:
        r["digit"] = (await axi_read(dut, AXI_RESULT)) & 0xF
    r["task"] = task
    return r


async def setup(dut):
    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())
    c = Counter()
    cocotb.start_soon(count_clocks(dut, c))
    await reset_dut(dut)
    imgs, labels = load_mnist(2)
    return c, imgs, labels


def show(tag, r):
    keys = sorted(k for k in r if k.startswith("task") is False)
    cocotb.log.info("DIRECTED " + tag + " " + " ".join(f"{k}={r[k]}" for k in keys))


@cocotb.test()
async def test_directed_done_pulse_back_to_back(dut):
    c, imgs, labels = await setup(dut)
    widths = []
    cocotb.start_soon(watch_done(dut, widths))
    g0, g1 = golden_digit(imgs[0]), golden_digit(imgs[1])
    r0 = await run_image(dut, c, imgs[0], mid_read_at=1000)
    show("run0", r0)
    for _ in range(1000):
        await RisingEdge(dut.clk)
    st0 = await axi_read(dut, AXI_STATUS)
    cocotb.log.info(f"DIRECTED status 1,000 idle clocks after run0 = {st0}")
    assert st0 == 1, f"done not held after run0: STATUS={st0}"
    r1 = await run_image(dut, c, imgs[1], mid_read_at=1000)
    show("run1", r1)
    cocotb.log.info(f"DIRECTED done widths {widths} golden {g0} {g1}")
    assert r0["finished"] and r1["finished"], "a run did not finish"
    assert r0["digit"] == g0 and r1["digit"] == g1, (r0["digit"], g0, r1["digit"], g1)
    assert r0["mid_result"] == 0, r0["mid_result"]
    assert r1["mid_result"] == g0, (r1["mid_result"], g0)
    assert widths == [4, 4], widths
    assert (r1["first_status"] & 1) == 0, f"start did not clear done: first STATUS={r1['first_status']}"


@cocotb.test()
async def test_directed_slow_poll(dut):
    c, imgs, labels = await setup(dut)
    g0 = golden_digit(imgs[0])
    r = await run_image(dut, c, imgs[0], poll_gap=16)
    show("slowpoll", r)
    assert r["finished"] and r["digit"] == g0, (r["finished"], r["digit"], g0)
    for _ in range(1000):
        await RisingEdge(dut.clk)
    st = await axi_read(dut, AXI_STATUS)
    cocotb.log.info(f"DIRECTED status 1,000 idle clocks after done = {st}")
    assert st == 1, f"done not held after 1,000 idle clocks: STATUS={st}"
    await axi_write(dut, AXI_CTRL, 1)
    st2 = await axi_read(dut, AXI_STATUS)
    cocotb.log.info(f"DIRECTED status right after START = {st2}")
    assert (st2 & 1) == 0, f"START did not clear done: STATUS={st2}"


@cocotb.test()
async def test_directed_reset_mid_run(dut):
    c, imgs, labels = await setup(dut)
    g1 = golden_digit(imgs[1])
    r = await run_image(dut, c, imgs[0], limit=50000)
    show("partial", r)
    assert r["finished"] is False, "run ended before the reset point"
    stop(r["task"])
    await reset_dut(dut)
    st = await axi_read(dut, AXI_STATUS)
    res = await axi_read(dut, AXI_RESULT)
    r2 = await run_image(dut, c, imgs[1])
    show("after_reset", r2)
    cocotb.log.info(f"DIRECTED after reset status={st} result={res}")
    assert st == 0 and res == 0, (st, res)
    assert r2["finished"] and r2["digit"] == g1, (r2["digit"], g1)


@cocotb.test()
async def test_directed_start_while_busy(dut):
    c, imgs, labels = await setup(dut)
    g1 = golden_digit(imgs[1])
    r = await run_image(dut, c, imgs[0], inject_at=400, limit=700000)
    show("start_while_busy", r)
    stop(r["task"])
    assert r.get("busy_after_inject") == 1, r.get("busy_after_inject")
    assert r["finished"] is False, f"run finished with digit {r['digit']} after a start while busy"
    assert r["done_reads"] == 0, r["done_reads"]
    await reset_dut(dut)
    r2 = await run_image(dut, c, imgs[1])
    show("recovered", r2)
    assert r2["finished"] and r2["digit"] == g1, (r2["digit"], g1)


@cocotb.test()
async def test_directed_ctrl_zero(dut):
    c, imgs, labels = await setup(dut)
    await axi_write(dut, AXI_CTRL, 0)
    for _ in range(200):
        await RisingEdge(dut.clk)
    st = await axi_read(dut, AXI_STATUS)
    state = int(dut.u_fsm.state.value)
    cocotb.log.info(f"DIRECTED ctrl_zero status={st} state={state}")
    assert st == 0 and state == 0, (st, state)
