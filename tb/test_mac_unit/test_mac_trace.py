# ============================================================
# test_mac_trace.py — raw internal-signal trace, no golden model.
# Prints s1/s2/s3/accumulator/valid_out every cycle so we can
# verify by eye instead of trusting a hand-derived shadow model.
# Uses only 2 taps to keep the arithmetic trivially checkable.
# ============================================================
import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge, ClockCycles


def s8(x):
    x &= 0xFF
    return x - 256 if x & 0x80 else x


def s16(x):
    x &= 0xFFFF
    return x - 65536 if x & 0x8000 else x


def s32(x):
    x &= 0xFFFFFFFF
    return x - (1 << 32) if x & 0x80000000 else x


def dump(dut, label):
    s1w = s8(int(dut.s1_weight.value))
    s1a = s8(int(dut.s1_act.value))
    s1v = int(dut.s1_valid.value)
    s1c = int(dut.s1_clear.value)
    s1b = s32(int(dut.s1_bias.value))
    s2p = s16(int(dut.s2_product.value))
    s2v = int(dut.s2_valid.value)
    s2c = int(dut.s2_clear.value)
    s2b = s32(int(dut.s2_bias.value))
    s3a = s32(int(dut.s3_acc.value))
    s3v = int(dut.s3_valid.value)
    acc = s32(int(dut.accumulator.value))
    vout = int(dut.valid_out.value)
    dut._log.info(
        f"{label:12s} | S1(w={s1w:4d} a={s1a:4d} v={s1v} c={s1c} b={s1b:6d}) "
        f"| S2(p={s2p:6d} v={s2v} c={s2c} b={s2b:6d}) "
        f"| S3(acc={s3a:8d} v={s3v}) | ACC={acc:8d} VOUT={vout}"
    )


async def reset_dut(dut):
    dut.rst.value = 1
    dut.en.value = 0
    dut.clear.value = 0
    dut.valid_in.value = 0
    dut.weight.value = 0
    dut.activation.value = 0
    dut.bias.value = 0
    await ClockCycles(dut.clk, 3)
    dut.rst.value = 0
    await ClockCycles(dut.clk, 1)


@cocotb.test()
async def test_mac_trace_2tap(dut):
    """Only 2 taps: bias=1000, tap0=(w=10,a=5), tap1=(w=2,a=3).
    Expected final settled result: 1000 + 50 + 6 = 1056.
    Small enough to verify every printed line by hand."""
    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())
    await reset_dut(dut)

    dut.en.value = 1
    dump(dut, "after_rst")

    # Clear + bias cycle
    dut.clear.value = 1
    dut.bias.value = 1000
    dut.valid_in.value = 0
    dut.weight.value = 0
    dut.activation.value = 0
    await RisingEdge(dut.clk)
    dump(dut, "edge1_clr")

    dut.clear.value = 0
    dut.bias.value = 0

    # tap0
    dut.weight.value = 10 & 0xFF
    dut.activation.value = 5 & 0xFF
    dut.valid_in.value = 1
    await RisingEdge(dut.clk)
    dump(dut, "edge2_t0")

    # tap1
    dut.weight.value = 2 & 0xFF
    dut.activation.value = 3 & 0xFF
    dut.valid_in.value = 1
    await RisingEdge(dut.clk)
    dump(dut, "edge3_t1")

    # drain
    dut.valid_in.value = 0
    dut.weight.value = 0
    dut.activation.value = 0
    for i in range(6):
        await RisingEdge(dut.clk)
        dump(dut, f"drain{i+1}")

    dut._log.info("Expected fully-settled accumulator = 1056 (1000 + 10*5 + 2*3)")
    acc = s32(int(dut.accumulator.value))
    assert acc == 1056, f"accumulator {acc}, expected 1056"
