# 5.3 power run: one MNIST image on the gate-level netlist at the signoff clock; vcd_ctrl (second top) dumps the window.
# Env: IMG (index), CLK_NS (clock period in ns), RESULT (CSV line appended: idx,gls,label,golden,sim_ns,wall_s,clk_ns).
import os
import time
import numpy as np
import cocotb
from cocotb.clock import Clock
from cocotb.utils import get_sim_time
from test_real_mnist import run_real_inference, reset_dut, load_mnist, quantize_pixel, golden


@cocotb.test()
async def test_power(dut):
    idx = int(os.environ.get("IMG", "0"))
    clk = float(os.environ.get("CLK_NS", "19"))
    cocotb.start_soon(Clock(dut.clk, clk, units="ns").start())
    await reset_dut(dut)
    imgs, labels = load_mnist(idx + 1)
    params = golden.load_params()
    t0 = time.time()
    s0 = get_sim_time("ns")
    gls = await run_real_inference(dut, imgs[idx], idx)
    sp = [q - 256 if q > 127 else q for q in (quantize_pixel(int(b)) for b in imgs[idx])]
    py, _ = golden.predict(np.array(sp, dtype=np.int64), params)
    line = f"{idx},{gls},{int(labels[idx])},{py},{get_sim_time('ns') - s0:.0f},{time.time() - t0:.1f},{clk}"
    with open(os.environ["RESULT"], "a") as f:
        f.write(line + "\n")
    cocotb.log.info(f"POWER_RESULT {line}")
    assert gls == py, f"gate-level digit {gls} is not the golden-model digit {py}"
