"""Random power-up state (Verilator --x-initial unique): the image loop of test_real_mnist after a
power-on reset. rst is driven low at 0 ns and high at 1 ns, so rst_sync sees a rising edge on
rst_async and sets rst_synced before the first clock edge at 5 ns. Limit: a seed whose random
initial clk is 1 can give a clock edge at t=0, before any signal is driven; the ADDR_SHADOW
checkers then fire on power-up state (docs/evidence/random_init_s2b_2026-11-23)."""
import os
import numpy as np
import cocotb
from cocotb.clock import Clock
from cocotb.triggers import Timer
from test_real_mnist import run_real_inference, reset_dut, load_mnist, quantize_pixel, golden

N_IMAGES = int(os.environ.get("N_IMAGES", 20))


async def power_on_reset(dut):
    dut.rst.value = 0
    await Timer(1, unit="ns")
    dut.rst.value = 1


@cocotb.test()
async def test_random_init_images(dut):
    cocotb.start_soon(Clock(dut.clk, 10, unit="ns").start(start_high=False))
    await power_on_reset(dut)
    await reset_dut(dut)
    imgs, labels = load_mnist(N_IMAGES)
    params = golden.load_params()
    diverged = []
    for idx in range(N_IMAGES):
        pixels = imgs[idx]
        rtl_digit = await run_real_inference(dut, pixels, idx)
        sp = [q - 256 if q > 127 else q for q in (quantize_pixel(int(b)) for b in pixels)]
        py_digit, _ = golden.predict(np.array(sp, dtype=np.int64), params)
        cocotb.log.info(f"RANDINIT image={idx} rtl={rtl_digit} py={py_digit} label={int(labels[idx])}")
        if not rtl_digit == py_digit:
            diverged.append((idx, py_digit, rtl_digit))
        await reset_dut(dut)
    cocotb.log.info(f"RANDINIT RESULT {N_IMAGES - len(diverged)}/{N_IMAGES} agree with the INT8 model")
    assert not diverged, diverged
