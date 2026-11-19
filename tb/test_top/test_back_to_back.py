"""Images run back to back with one reset at the start (B2B_IMAGES, default 0-9).

Per image: pixels, start, then STATUS polling. The first STATUS read after start
is logged; done set there is the previous image's done bit. A result is taken
only after busy has been seen, then compared with the golden model.
"""
import os

import numpy as np
import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge

import test_real_mnist as t


async def infer(dut, pixels):
    for i, px in enumerate(pixels):
        await t.axi_write(dut, t.AXI_ADDR, i)
        await t.axi_write(dut, t.AXI_RESULT, t.quantize_pixel(int(px)))
    await t.axi_write(dut, t.AXI_CTRL, 1)
    cocotb.start_soon(t.write_weights(dut))
    first = await t.axi_read(dut, t.AXI_STATUS)
    first_result = (await t.axi_read(dut, t.AXI_RESULT)) & 0xF if first & 1 else None
    seen_busy = bool(first & 2)
    for polls in range(500000):
        await RisingEdge(dut.clk)
        s = await t.axi_read(dut, t.AXI_STATUS)
        seen_busy = seen_busy or bool(s & 2)
        if seen_busy and (s & 1):
            digit = (await t.axi_read(dut, t.AXI_RESULT)) & 0xF
            return digit, first, first_result, polls
    assert False, "timeout: done never set after busy"


@cocotb.test()
async def test_back_to_back(dut):
    cocotb.start_soon(Clock(dut.clk, 10, unit="ns").start())
    await t.reset_dut(dut)
    ids = [int(x) for x in os.environ.get("B2B_IMAGES", "0,1,2,3,4,5,6,7,8,9").split(",")]
    imgs, labels = t.load_mnist(max(ids) + 1)
    params = t.golden.load_params()
    bad, stale = [], []
    for idx in ids:
        digit, first, first_result, polls = await infer(dut, imgs[idx])
        sp = [q - 256 if q > 127 else q for q in (t.quantize_pixel(int(b)) for b in imgs[idx])]
        py, _ = t.golden.predict(np.array(sp, dtype=np.int64), params)
        if first & 1:
            stale.append((idx, first_result))
        if digit != py:
            bad.append((idx, py, digit))
        cocotb.log.info(f"B2B image {idx}: label {int(labels[idx])} golden {py} rtl {digit} "
                        f"first_status {first} first_result {first_result} polls {polls}")
    cocotb.log.info(f"B2B done: {len(ids)} images, stale first read (idx, digit) {stale}, mismatches {bad}")
    assert not bad, f"back-to-back mismatch (idx, golden, rtl): {bad}"
