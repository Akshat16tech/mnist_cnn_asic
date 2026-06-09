import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge, ClockCycles

CLK_PERIOD = 10

def to_s32(v):
    v = int(v)
    return v - 2**32 if v >= 2**31 else v

async def reset_dut(dut):
    dut.rst.value      = 1
    dut.start.value    = 0
    dut.valid_in.value = 0
    dut.acc_in_0.value = 0
    dut.acc_in_1.value = 0
    dut.acc_in_2.value = 0
    dut.acc_in_3.value = 0
    await ClockCycles(dut.clk, 4)
    dut.rst.value = 0
    await RisingEdge(dut.clk)

def s32(v):
    return v if v >= 0 else v + 2**32

@cocotb.test()
async def test_relu_clip(dut):
    """ReLU: negative input must output 0, >127 must clip to 127."""
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, unit="ns").start())
    await reset_dut(dut)
    dut.start.value = 1
    await RisingEdge(dut.clk)
    dut.start.value = 0

    # Feed 4 values: neg, zero, mid, overflow — collect_cnt goes 0,1,2,3
    inputs = [-10, 0, 50, 200]
    for v in inputs:
        dut.acc_in_0.value = s32(v)
        dut.acc_in_1.value = s32(v)
        dut.acc_in_2.value = s32(v)
        dut.acc_in_3.value = s32(v)
        dut.valid_in.value = 1
        await RisingEdge(dut.clk)

    dut.valid_in.value = 0
    await RisingEdge(dut.clk)

    # max of relu_clip(-10,0,50,200) = max(0,0,50,127) = 127
    out = int(dut.pool_out_0.value)
    if out >= 128: out -= 256
    assert out == 127, f"relu_clip FAIL: expected 127 got {out}"
    dut._log.info(f"PASS test_relu_clip: pool_out_0={out}")

@cocotb.test()
async def test_max_pool_basic(dut):
    """2x2 max pool: 4 inputs [3,7,2,5] -> max=7."""
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, unit="ns").start())
    await reset_dut(dut)
    dut.start.value = 1
    await RisingEdge(dut.clk)
    dut.start.value = 0

    inputs = [3, 7, 2, 5]
    for v in inputs:
        dut.acc_in_0.value = s32(v)
        dut.acc_in_1.value = s32(v)
        dut.acc_in_2.value = s32(v)
        dut.acc_in_3.value = s32(v)
        dut.valid_in.value = 1
        await RisingEdge(dut.clk)

    dut.valid_in.value = 0
    await RisingEdge(dut.clk)

    out = int(dut.pool_out_0.value)
    if out >= 128: out -= 256
    assert out == 7, f"max_pool FAIL: expected 7 got {out}"
    dut._log.info(f"PASS test_max_pool_basic: pool_out_0={out}")

@cocotb.test()
async def test_done_asserts(dut):
    """done must assert after TOTAL_OUTPUTS (169) groups of 4."""
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, unit="ns").start())
    await reset_dut(dut)
    dut.start.value = 1
    await RisingEdge(dut.clk)
    dut.start.value = 0

    for group in range(169):
        for _ in range(4):
            dut.acc_in_0.value = 10
            dut.acc_in_1.value = 10
            dut.acc_in_2.value = 10
            dut.acc_in_3.value = 10
            dut.valid_in.value = 1
            await RisingEdge(dut.clk)

    dut.valid_in.value = 0
    await RisingEdge(dut.clk)
    done_val = int(dut.done.value)
    assert done_val == 1, f"done never asserted after 169 outputs, got {done_val}"
    dut._log.info("PASS test_done_asserts: done=1 after 169 groups")
