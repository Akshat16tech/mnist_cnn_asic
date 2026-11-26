import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge, FallingEdge, ReadOnly
from test_mac_unit import GoldenMac, signed32, reset_dut

TAPS = [(10, 20), (-5, 30), (7, -8), (-127, 127), (127, -128), (0, 50), (3, 3), (-1, -1), (64, 2)]

async def trace(dut, ro):
    cocotb.start_soon(Clock(dut.clk, 10, unit="ns").start())
    await reset_dut(dut)
    g = GoldenMac(); dut.en.value = 1
    seq = [(0, 0, 0, 1, 5000)] + [(w, a, 1, 0, 0) for w, a in TAPS] + [(0, 0, 0, 0, 0)] * 6
    for i, (w, a, v, c, b) in enumerate(seq):
        dut.weight.value = w & 0xFF; dut.activation.value = a & 0xFF; dut.valid_in.value = v; dut.clear.value = c; dut.bias.value = b
        await RisingEdge(dut.clk)
        if ro: await ReadOnly()
        g.step(weight=w, act=a, valid_in=v, clear=c, bias=b)
        dut._log.info(f"TRACE ro={int(ro)} cyc={i:2d} in=({w},{a},v{v},c{c}) golden={g.accumulator}/{g.valid_out} rtl={signed32(int(dut.accumulator.value))}/{int(dut.valid_out.value)}")
        if ro: await FallingEdge(dut.clk)

@cocotb.test()
async def trace_read_after_edge(dut):
    await trace(dut, False)

@cocotb.test()
async def trace_read_at_readonly(dut):
    await trace(dut, True)
