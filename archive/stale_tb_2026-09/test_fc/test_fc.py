import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge, FallingEdge

CLK_PERIOD = 10

def s8(v):
    v = max(-128, min(127, int(v)))
    return v if v >= 0 else v + 256

def s32(v):
    v = int(v)
    return v - 2**32 if v >= 2**31 else v

async def reset_dut(dut):
    dut.rst.value = 1
    dut.start.value = 0
    dut.input_len.value = 0
    dut.neuron_base_addr.value = 0
    dut.act_in.value = 0
    dut.rom_data.value = 0
    dut.bias_in.value = 0
    dut.requant_shift.value = 0
    for _ in range(4):
        await RisingEdge(dut.clk)
    dut.rst.value = 0
    await RisingEdge(dut.clk)

def make_rom_driver(mem):
    async def driver(dut):
        while True:
            await FallingEdge(dut.clk)
            addr = int(dut.rom_addr.value)
            val = mem.get(addr, 0)
            dut.rom_data.value = val if val >= 0 else val + 256
    return driver

def make_act_driver(acts_mem):
    async def driver(dut):
        while True:
            await FallingEdge(dut.clk)
            addr = int(dut.act_rd_addr.value)
            val = acts_mem.get(addr, 0)
            dut.act_in.value = val if val >= 0 else val + 256
    return driver

async def run_fc(dut, weights, acts, base_addr=0, max_cycles=500):
    n = len(weights)
    assert len(acts) == n
    w_mem = {base_addr + i: weights[i] for i in range(n)}
    a_mem = {i: acts[i] for i in range(n)}
    cocotb.start_soon(make_rom_driver(w_mem)(dut))
    cocotb.start_soon(make_act_driver(a_mem)(dut))

    dut.input_len.value = n
    dut.neuron_base_addr.value = base_addr
    dut.bias_in.value = 0
    dut.requant_shift.value = 0
    dut.start.value = 1
    await RisingEdge(dut.clk)
    dut.start.value = 0

    for _ in range(max_cycles):
        await RisingEdge(dut.clk)
        if int(dut.done.value) == 1:
            return s32(dut.out_acc.value)
    return None

@cocotb.test()
async def test_dot4(dut):
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, unit="ns").start())
    await reset_dut(dut)
    weights = [1, 2, 3, 4]
    acts    = [1, 1, 1, 1]
    golden  = sum(w*a for w, a in zip(weights, acts))
    result  = await run_fc(dut, weights, acts)
    assert result is not None, "done never asserted"
    assert result == golden, f"FAIL: expected {golden} got {result}"
    dut._log.info(f"PASS test_dot4: expected={golden} got={result}")

@cocotb.test()
async def test_dot32(dut):
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, unit="ns").start())
    await reset_dut(dut)
    weights = list(range(1, 33))
    acts    = [1]*32
    golden  = sum(weights)
    result  = await run_fc(dut, weights, acts)
    assert result is not None, "done never asserted"
    assert result == golden, f"FAIL: expected {golden} got {result}"
    dut._log.info(f"PASS test_dot32: expected={golden} got={result}")

@cocotb.test()
async def test_negative_weights(dut):
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, unit="ns").start())
    await reset_dut(dut)
    weights = [-1, -2, -3, -4]
    acts    = [1, 1, 1, 1]
    golden  = -10
    result  = await run_fc(dut, weights, acts)
    assert result is not None, "done never asserted"
    assert result == golden, f"FAIL: expected {golden} got {result}"
    dut._log.info(f"PASS test_negative_weights: expected={golden} got={result}")

@cocotb.test()
async def test_zero_weights(dut):
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, unit="ns").start())
    await reset_dut(dut)
    weights = [0]*4
    acts    = [100]*4
    golden  = 0
    result  = await run_fc(dut, weights, acts)
    assert result is not None, "done never asserted"
    assert result == golden, f"FAIL: expected {golden} got {result}"
    dut._log.info(f"PASS test_zero_weights: result={result}")

@cocotb.test()
async def test_dot2(dut):
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, unit="ns").start())
    await reset_dut(dut)
    weights = [1, 1]
    acts    = [1, 1]
    golden  = 2
    result  = await run_fc(dut, weights, acts)
    assert result is not None, "done never asserted"
    assert result == golden, f"FAIL: expected {golden} got {result}"
    dut._log.info(f"PASS test_dot2: expected={golden} got={result}")

@cocotb.test()
async def test_dot3(dut):
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, unit="ns").start())
    await reset_dut(dut)
    weights = [1, 1, 1]
    acts    = [1, 1, 1]
    golden  = 3
    result  = await run_fc(dut, weights, acts)
    assert result is not None, "done never asserted"
    assert result == golden, f"FAIL: expected {golden} got {result}"
    dut._log.info(f"PASS test_dot3: expected={golden} got={result}")
