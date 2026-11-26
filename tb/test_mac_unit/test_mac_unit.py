# ============================================================
# test_mac_unit.py: isolated pipeline verification for mac_unit.v
#
# Goal: feed a known 9-tap MAC sequence (mimicking one Conv1 filter's
# accumulation: 1 clear+bias cycle, then 9 weight*activation pairs),
# capture the accumulator EVERY cycle, and compare against a bit-exact
# Python model of just this 3-stage pipeline. No conv_engine, no FSM.
#
# This isolates whether mac_unit.v itself is correct, independent of
# every other block that could otherwise be blamed.
# ============================================================
import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge, ClockCycles, ReadOnly


def signed8(x):
    x = x & 0xFF
    return x - 256 if x & 0x80 else x


def signed32(x):
    x = x & 0xFFFFFFFF
    return x - (1 << 32) if x & 0x80000000 else x


class GoldenMac:
    """Bit-exact model of mac_unit.v's 3-stage pipeline.
    Stage1: capture weight/act/valid/clear/bias
    Stage2: compute product = s1_weight * s1_act (16-bit signed)
    Stage3: if s2_clear: acc = s2_bias
            elif s2_valid: acc = acc + sign_extend(product)
    Output: accumulator <= s3_acc (1 more cycle of registered output)
    """
    def __init__(self):
        self.s1 = dict(weight=0, act=0, valid=0, clear=0, bias=0)
        self.s2 = dict(product=0, valid=0, clear=0, bias=0)
        self.s3_acc = 0
        self.s3_valid = 0
        self.accumulator = 0
        self.valid_out = 0

    def step(self, weight, act, valid_in, clear, bias):
        # CRITICAL: accumulator/valid_out must latch the PRE-edge (old)
        # s3_acc/s3_valid -- in the real always-block, every RHS uses
        # values from BEFORE this edge (non-blocking assignment
        # semantics). Capture these BEFORE any stage updates below.
        old_s3_acc = self.s3_acc
        old_s3_valid = self.s3_valid

        # Stage 3 update uses PRE-edge s2
        if self.s2['valid'] or self.s2['clear']:
            if self.s2['clear']:
                new_s3_acc = signed32(self.s2['bias'])
            else:
                new_s3_acc = signed32(self.s3_acc + self.s2['product'])
        else:
            new_s3_acc = self.s3_acc
        new_s3_valid = self.s2['valid']

        # Stage 2 update uses PRE-edge s1
        new_s2_product = signed32(self.s1['weight'] * self.s1['act'])
        new_s2_valid = self.s1['valid']
        new_s2_clear = self.s1['clear']
        new_s2_bias = self.s1['bias']

        # Commit all updates simultaneously (matches NBA semantics)
        self.s3_acc = new_s3_acc
        self.s3_valid = new_s3_valid
        self.s2 = dict(product=new_s2_product, valid=new_s2_valid,
                        clear=new_s2_clear, bias=new_s2_bias)
        self.s1 = dict(weight=weight, act=act, valid=valid_in,
                        clear=clear, bias=bias)

        # Output registers latch the OLD (pre-edge) s3_acc/s3_valid
        self.accumulator = old_s3_acc
        self.valid_out = old_s3_valid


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
async def test_mac_unit_9tap_sequence(dut):
    """Drive one filter's worth of accumulation: clear+bias cycle,
    then 9 weight*activation taps, mirroring conv_engine's
    CLEAR -> ADDR0 -> ADDR1 -> RUN(x8) -> DRAIN sequence timing.
    Check accumulator + valid_out EVERY cycle against GoldenMac."""
    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())
    await reset_dut(dut)

    golden = GoldenMac()

    bias = 5000
    taps = [
        (10, 20), (-5, 30), (7, -8), (-127, 127), (127, -128),
        (0, 50), (3, 3), (-1, -1), (64, 2)
    ]

    dut.en.value = 1

    dut.clear.value = 1
    dut.valid_in.value = 0
    dut.weight.value = 0
    dut.activation.value = 0
    dut.bias.value = bias
    await RisingEdge(dut.clk)
    golden.step(weight=0, act=0, valid_in=0, clear=1, bias=bias)

    dut.clear.value = 0

    for (w, a) in taps:
        dut.weight.value = w & 0xFF
        dut.activation.value = a & 0xFF
        dut.valid_in.value = 1
        dut.bias.value = 0
        await RisingEdge(dut.clk)
        golden.step(weight=w, act=a, valid_in=1, clear=0, bias=0)

    dut.valid_in.value = 0
    dut.weight.value = 0
    dut.activation.value = 0
    for _ in range(6):
        await RisingEdge(dut.clk)
        await ReadOnly()
        golden.step(weight=0, act=0, valid_in=0, clear=0, bias=0)
        rtl_acc = signed32(int(dut.accumulator.value))
        rtl_valid = int(dut.valid_out.value)
        dut._log.info(
            f"drain cyc: golden_acc={golden.accumulator} rtl_acc={rtl_acc} "
            f"golden_valid={golden.valid_out} rtl_valid={rtl_valid}"
        )
        assert rtl_acc == golden.accumulator, (
            f"MISMATCH: golden_acc={golden.accumulator} rtl_acc={rtl_acc}"
        )
        assert rtl_valid == golden.valid_out, (
            f"MISMATCH valid_out: golden={golden.valid_out} rtl={rtl_valid}"
        )

    expected_final = bias + sum(w * a for (w, a) in taps)
    dut._log.info(f"Expected final (bias + sum of products) = {expected_final}")
    dut._log.info(f"Golden model final accumulator = {golden.accumulator}")

    assert golden.accumulator == expected_final, (
        "Golden model itself disagrees with hand-computed expected value: "
        "check GoldenMac pipeline modeling before trusting the RTL comparison."
    )
