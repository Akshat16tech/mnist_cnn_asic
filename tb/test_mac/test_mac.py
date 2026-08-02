# test_mac.py — cocotb testbench for mac_unit (FIXED)
# Root cause of 2x failures: clear cycle fed same weight/act as first
# MAC cycle. Fixed: clear with zero inputs, then feed data next cycle.

import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge, ClockCycles
import random

CLK_PERIOD = 10  # ns, 100MHz

async def reset_dut(dut):
    dut.rst.value        = 1
    dut.en.value         = 0
    dut.clear.value      = 0
    dut.valid_in.value   = 0
    dut.weight.value     = 0
    dut.activation.value = 0
    dut.bias.value       = 0
    await ClockCycles(dut.clk, 4)
    dut.rst.value = 0
    await RisingEdge(dut.clk)

def to_signed8(val):
    val = max(-128, min(127, int(val)))
    return val if val >= 0 else val + 256

def from_signed32(val):
    v = int(val)
    if v >= 2**31:
        v -= 2**32
    return v

async def single_mac(dut, w, a):
    """
    Perform one clean MAC:
      Cycle 0: clear=1, weight=0, act=0   (clear loads 0, no data)
      Cycle 1: clear=0, weight=w, act=a   (first real data)
      Cycle 2..4: weight=0, act=0         (drain pipeline)
      Read accumulator after cycle 5
    Returns signed int result.
    """
    dut.en.value         = 1
    dut.clear.value      = 1
    dut.valid_in.value   = 0
    dut.weight.value     = 0
    dut.activation.value = 0
    await RisingEdge(dut.clk)          # cycle 0: clear fires with zero

    dut.clear.value      = 0
    dut.valid_in.value   = 1
    dut.weight.value     = to_signed8(w)
    dut.activation.value = to_signed8(a)
    await RisingEdge(dut.clk)          # cycle 1: data enters stage 1

    dut.valid_in.value   = 0
    dut.weight.value     = 0
    dut.activation.value = 0
    await ClockCycles(dut.clk, 4)     # cycles 2-5: drain 4-stage pipeline

    return from_signed32(dut.accumulator.value)

# ------------------------------------------------------------------
# TEST 1: Pipeline latency
# ------------------------------------------------------------------
@cocotb.test()
async def test_pipeline_latency(dut):
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, unit="ns").start())
    await reset_dut(dut)

    dut.en.value         = 1
    dut.clear.value      = 1
    dut.weight.value     = 0
    dut.activation.value = 0
    await RisingEdge(dut.clk)   # clear cycle

    dut.clear.value      = 0
    dut.valid_in.value   = 1
    dut.weight.value     = to_signed8(3)
    dut.activation.value = to_signed8(4)

    valid_cycle = None
    for cycle in range(10):
        await RisingEdge(dut.clk)
        if int(dut.valid_out.value) == 1 and valid_cycle is None:
            valid_cycle = cycle

    assert valid_cycle is not None, "valid_out never asserted"
    dut._log.info(f"PASS test_pipeline_latency: valid_out at cycle {valid_cycle}")

# ------------------------------------------------------------------
# TEST 2: Single MAC — 3 * 4 = 12
# ------------------------------------------------------------------
@cocotb.test()
async def test_single_mac(dut):
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, unit="ns").start())
    await reset_dut(dut)
    result = await single_mac(dut, 3, 4)
    assert result == 12, f"3*4 FAIL: expected 12, got {result}"
    dut._log.info(f"PASS test_single_mac: 3*4={result}")

# ------------------------------------------------------------------
# TEST 3: Accumulation — 9 inputs, golden reference
# ------------------------------------------------------------------
@cocotb.test()
async def test_accumulation(dut):
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, unit="ns").start())
    await reset_dut(dut)

    weights     = [3, -2, 7, 1, -5, 4, -1, 6, 2]
    activations = [10, 20, 5, 15, 8, 3, 12, 7, 9]
    golden      = sum(w * a for w, a in zip(weights, activations))

    # Clear with zeros first
    dut.en.value         = 1
    dut.clear.value      = 1
    dut.weight.value     = 0
    dut.activation.value = 0
    await RisingEdge(dut.clk)
    dut.clear.value = 0

    # Feed all 9 inputs
    dut.valid_in.value = 1
    for i in range(9):
        dut.weight.value     = to_signed8(weights[i])
        dut.activation.value = to_signed8(activations[i])
        await RisingEdge(dut.clk)

    # Drain pipeline
    dut.valid_in.value   = 0
    dut.weight.value     = 0
    dut.activation.value = 0
    await ClockCycles(dut.clk, 4)

    result = from_signed32(dut.accumulator.value)
    assert result == golden, f"Accumulation FAIL: expected {golden}, got {result}"
    dut._log.info(f"PASS test_accumulation: golden={golden} result={result}")

# ------------------------------------------------------------------
# TEST 4: Clear resets to zero — no stale product
# en must stay HIGH throughout -- this MAC pipeline has no gated-clock stage,
# so en directly controls whether the pipeline registers advance each cycle.
# Keep en=1 always. Fill pipeline, let it fully drain (8 cycles),
# then clear with zeros and drain again. Result must be 0.
# ------------------------------------------------------------------
@cocotb.test()
async def test_clear_no_stale(dut):
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, unit="ns").start())
    await reset_dut(dut)

    # Keep en=1 for entire test — gated clock must keep running
    dut.en.value = 1

    # Clear then fill pipeline with large values (5 MACs of 127*127)
    dut.clear.value      = 1
    dut.weight.value     = 0
    dut.activation.value = 0
    await RisingEdge(dut.clk)
    dut.clear.value = 0

    for _ in range(5):
        dut.weight.value     = to_signed8(127)
        dut.activation.value = to_signed8(127)
        await RisingEdge(dut.clk)

    # Feed zeros and wait 8 cycles — fully drain all pipeline stages
    dut.weight.value     = 0
    dut.activation.value = 0
    await ClockCycles(dut.clk, 8)

    # Clear again with zeros — accumulator must reset to 0
    dut.clear.value      = 1
    dut.weight.value     = 0
    dut.activation.value = 0
    await RisingEdge(dut.clk)
    dut.clear.value      = 0
    dut.weight.value     = 0
    dut.activation.value = 0

    # Drain pipeline after clear — 8 cycles to be safe
    await ClockCycles(dut.clk, 8)

    result = from_signed32(dut.accumulator.value)
    assert result == 0, f"Stale bug: expected 0, got {result}"
    dut._log.info(f"PASS test_clear_no_stale: accumulator=0 after clear")

# ------------------------------------------------------------------
# TEST 5: Negative weight x positive activation
# ------------------------------------------------------------------
@cocotb.test()
async def test_negative_weight(dut):
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, unit="ns").start())
    await reset_dut(dut)
    result = await single_mac(dut, -5, 10)
    assert result == -50, f"Neg weight FAIL: expected -50, got {result}"
    dut._log.info(f"PASS test_negative_weight: -5*10={result}")

# ------------------------------------------------------------------
# TEST 6: Negative x negative = positive
# ------------------------------------------------------------------
@cocotb.test()
async def test_neg_x_neg(dut):
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, unit="ns").start())
    await reset_dut(dut)
    result = await single_mac(dut, -7, -9)
    assert result == 63, f"Neg x Neg FAIL: expected 63, got {result}"
    dut._log.info(f"PASS test_neg_x_neg: -7*-9={result}")

# ------------------------------------------------------------------
# TEST 7: Random stress — 50 random single MACs
# ------------------------------------------------------------------
@cocotb.test()
async def test_random_stress(dut):
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, unit="ns").start())
    await reset_dut(dut)

    random.seed(42)
    failures = 0

    for i in range(50):
        w = random.randint(-128, 127)
        a = random.randint(-128, 127)
        golden = w * a
        result = await single_mac(dut, w, a)
        if result != golden:
            dut._log.error(f"FAIL [{i}]: w={w} a={a} expected={golden} got={result}")
            failures += 1

    assert failures == 0, f"Random stress: {failures}/50 failures"
    dut._log.info("PASS test_random_stress: 50/50 correct")
