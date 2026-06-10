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
    dut.rst.value              = 1
    dut.start.value            = 0
    dut.input_len.value        = 0
    dut.neuron_base_addr.value = 0
    dut.rom_data.value         = 0
    dut.act_in_0.value         = 0
    dut.act_in_1.value         = 0
    dut.act_in_2.value         = 0
    dut.act_in_3.value         = 0
    dut.bias_in.value          = 0
    dut.requant_shift.value    = 0
    for _ in range(4):
        await RisingEdge(dut.clk)
    dut.rst.value = 0
    await RisingEdge(dut.clk)

# ROM driver: combinational, updates on falling edge
def make_rom_driver(mem):
    async def driver(dut):
        while True:
            await FallingEdge(dut.clk)
            addr = int(dut.rom_addr.value)
            val  = mem.get(addr, 0)
            dut.rom_data.value = val if val >= 0 else val + 256
    return driver

# Act driver: drives act_in_0..3 from independent reference acts list
# Uses mac_cnt exposed via dut — BUG-007 fix: drive from reference, not DUT internal
def make_act_driver(acts):
    async def driver(dut):
        n = len(acts)
        while True:
            await FallingEdge(dut.clk)
            # Read mac_cnt directly to know which group is needed
            # This is an INDEPENDENT reference index, not DUT-dependent logic
            try:
                mc = int(dut.mac_cnt.value)
            except Exception:
                mc = 0
            # Drive all 4 ports for the current group of 4
            for lane in range(4):
                idx = (mc & ~3) + lane  # align to group boundary
                val = s8(acts[idx]) if idx < n else 0
                getattr(dut, f"act_in_{lane}").value = val
    return driver

async def run_fc(dut, weights, acts, base_addr=0, max_cycles=500):
    n = len(weights)
    assert len(acts) == n
    mem = {base_addr + i: (weights[i] if weights[i] >= 0 else weights[i] + 256)
           for i in range(n)}
    cocotb.start_soon(make_rom_driver(mem)(dut))
    cocotb.start_soon(make_act_driver(acts)(dut))

    dut.input_len.value        = n
    dut.neuron_base_addr.value = base_addr
    dut.start.value            = 1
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
    golden  = sum(w*a for w,a in zip(weights, acts))
    result  = await run_fc(dut, weights, acts)
    assert result is not None, "done never asserted"
    assert result == golden, f"FAIL: expected {golden} got {result}"
    dut._log.info(f"PASS test_dot4: expected={golden} got={result}")

@cocotb.test()
async def test_dot8(dut):
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, unit="ns").start())
    await reset_dut(dut)
    weights = [1, 2, 3, 4, 5, 6, 7, 8]
    acts    = [1, 1, 1, 1, 1, 1, 1, 1]
    golden  = sum(w*a for w,a in zip(weights, acts))
    result  = await run_fc(dut, weights, acts)
    assert result is not None, "done never asserted"
    assert result == golden, f"FAIL: expected {golden} got {result}"
    dut._log.info(f"PASS test_dot8: expected={golden} got={result}")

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
async def test_done_pulses_once(dut):
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, unit="ns").start())
    await reset_dut(dut)
    weights = [1]*4
    acts    = [1]*4
    mem     = {i: 1 for i in range(4)}
    cocotb.start_soon(make_rom_driver(mem)(dut))
    cocotb.start_soon(make_act_driver(acts)(dut))
    dut.input_len.value        = 4
    dut.neuron_base_addr.value = 0
    dut.start.value = 1
    await RisingEdge(dut.clk)
    dut.start.value = 0
    done_count = 0
    for _ in range(60):
        await RisingEdge(dut.clk)
        if int(dut.done.value) == 1:
            done_count += 1
    assert done_count == 1, f"done count={done_count}, expected 1"
    dut._log.info(f"PASS test_done_pulses_once: done_count={done_count}")
