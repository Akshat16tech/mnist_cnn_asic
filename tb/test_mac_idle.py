"""
Step 12 — mac_unit idle behavior test.
Runs a partial MAC accumulation, forces en=0 for an extended idle period
mid-sequence, re-enables, completes the accumulation, and confirms the
final result matches a golden Python calculation -- proving no stale
pipeline values leak into computation after an idle period.
"""
import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge


async def reset_dut(dut):
    dut.rst.value = 1
    dut.en.value = 0
    dut.clear.value = 0
    dut.valid_in.value = 0
    dut.weight.value = 0
    dut.activation.value = 0
    dut.bias.value = 0
    for _ in range(3):
        await RisingEdge(dut.clk)
    dut.rst.value = 0
    await RisingEdge(dut.clk)


async def feed_mac(dut, weight, activation, bias, clear):
    """Drive one MAC input cycle while en=1."""
    dut.en.value = 1
    dut.weight.value = weight
    dut.activation.value = activation
    dut.bias.value = bias
    dut.clear.value = clear
    dut.valid_in.value = 1
    await RisingEdge(dut.clk)


async def idle_mac(dut, cycles):
    """Hold en=0 for `cycles` clock edges -- pipeline must freeze."""
    dut.en.value = 0
    dut.valid_in.value = 0
    for _ in range(cycles):
        await RisingEdge(dut.clk)


@cocotb.test()
async def test_mac_idle_reenable(dut):
    cocotb.start_soon(Clock(dut.clk, 10, unit="ns").start())
    await reset_dut(dut)

    # Golden model: same 4-tap sequence the RTL will run, computed in Python.
    weights = [10, -20, 30, -5]
    acts    = [3, 4, -2, 7]
    bias    = 100

    golden_acc = bias
    for w, a in zip(weights, acts):
        golden_acc += w * a

    # Feed tap 0 with clear=1 (loads bias into s3_acc on this cycle's
    # pipeline arrival), taps 1-3 with clear=0 (accumulate).
    await feed_mac(dut, weights[0], acts[0], bias, clear=1)
    await feed_mac(dut, weights[1], acts[1], bias, clear=0)

    # Extended idle period injected mid-sequence -- the real test.
    # Pipeline (s1/s2/s3 stage regs) must hold exactly, not drift or
    # partially advance, while en=0.
    pre_idle_acc = int(dut.accumulator.value.signed_integer)
    pre_idle_valid = int(dut.valid_out.value)
    await idle_mac(dut, 25)
    post_idle_acc = int(dut.accumulator.value.signed_integer)
    post_idle_valid = int(dut.valid_out.value)

    assert post_idle_acc == pre_idle_acc, (
        f"FAIL: accumulator changed during idle period! "
        f"before={pre_idle_acc} after={post_idle_acc}"
    )
    assert post_idle_valid == pre_idle_valid, (
        f"FAIL: valid_out changed during idle period! "
        f"before={pre_idle_valid} after={post_idle_valid}"
    )
    cocotb.log.info(
        f"Idle hold confirmed: accumulator stayed at {pre_idle_acc} "
        f"across 25 idle cycles"
    )

    # Re-enable and finish the accumulation sequence.
    await feed_mac(dut, weights[2], acts[2], bias, clear=0)
    await feed_mac(dut, weights[3], acts[3], bias, clear=0)

    # 3-stage pipeline: drain 3 more cycles (en=1, valid_in=0) so the
    # last tap's result reaches s3_acc/accumulator.
    dut.valid_in.value = 0
    for _ in range(3):
        await RisingEdge(dut.clk)

    final_acc = int(dut.accumulator.value.signed_integer)

    cocotb.log.info(f"Golden expected: {golden_acc}  RTL got: {final_acc}")
    assert final_acc == golden_acc, (
        f"FAIL: final accumulator mismatch after idle period. "
        f"golden={golden_acc} rtl={final_acc}"
    )
    cocotb.log.info("PASS: mac_unit idle/re-enable test -- no stale pipeline leakage")
