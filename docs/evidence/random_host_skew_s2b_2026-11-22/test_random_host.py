"""Randomized host for mnist_cnn_top: random pixel write order, random gaps and
stalls in the weight stream, random polling intervals, and a random choice of
reset or no reset between images. Every digit is checked against the INT8 model.
RH_SEED and RH_IMAGES set the seed and the number of images."""
import os
import random
import sys
import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge
import numpy as np

sys.path.insert(0, os.environ.get("TB_TOP_DIR", os.path.dirname(os.path.abspath(__file__))))
from test_real_mnist import axi_write, axi_read, reset_dut, write_weights
from test_real_mnist import AXI_CTRL, AXI_STATUS, AXI_RESULT, AXI_ADDR
from common.mnist_input import quantize_pixel, load_mnist
import full_golden_model as golden


@cocotb.test()
async def test_random_host(dut):
    seed = int(os.environ.get("RH_SEED", "1"))
    n = int(os.environ.get("RH_IMAGES", "4"))
    rng = random.Random(seed)
    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())
    await reset_dut(dut)
    off = rng.randrange(0, 10000 - n)
    imgs, labels = load_mnist(n, offset=off)
    params = golden.load_params()
    bad = []
    for k in range(n):
        px = imgs[k]
        sp = [q - 256 if q > 127 else q for q in (quantize_pixel(int(b)) for b in px)]
        g, _ = golden.predict(np.array(sp, dtype=np.int64), params)
        order = list(range(784))
        rng.shuffle(order)
        for i in order:
            await axi_write(dut, AXI_ADDR, i)
            for _ in range(rng.choice([0, 0, 0, 1, 3])):
                await RisingEdge(dut.clk)
            await axi_write(dut, AXI_RESULT, quantize_pixel(int(px[i])))
        gap_set = [0, 0, 0, 1, 2, 5, 17]
        stalls = {rng.randrange(3586): rng.randrange(1, 200) for _ in range(6)}
        await axi_write(dut, AXI_CTRL, 1)
        task = cocotb.start_soon(write_weights(dut, gaps=lambda: rng.choice(gap_set), stalls=stalls))
        done = False
        for _ in range(200000):
            for _ in range(rng.randrange(0, 41)):
                await RisingEdge(dut.clk)
            if (await axi_read(dut, AXI_STATUS)) & 1:
                done = True
                break
        digit = (await axi_read(dut, AXI_RESULT)) & 0xF if done else None
        reset_next = rng.random() < 0.5
        cocotb.log.info(f"RANDHOST seed={seed} image={off + k} label={int(labels[k])} golden={int(g)} rtl={digit} stalls={len(stalls)} reset_next={reset_next}")
        if not (done and digit == int(g)):
            bad.append((off + k, int(g), digit))
        await task
        if reset_next:
            await reset_dut(dut)
    cocotb.log.info(f"RANDHOST seed={seed} images={n} mismatches={bad}")
    assert not bad, bad
