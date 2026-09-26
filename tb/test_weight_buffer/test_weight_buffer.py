"""weight_buffer same-cycle write and read of one SRAM word. The OpenRAM model
prints 'Writing and reading ... simultaneously' when port 0 writes and port 1
reads the same address in one cycle; the shell counts those lines in run.log."""
import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge


def start_clock(dut):
    try:
        clk = Clock(dut.clk, 10, unit="ns")
    except TypeError:
        clk = Clock(dut.clk, 10, units="ns")
    cocotb.start_soon(clk.start())


def sval(sig):
    v = sig.value
    try:
        return v.to_signed()
    except AttributeError:
        return v.signed_integer


async def setup(dut):
    start_clock(dut)
    dut.wr_en.value = 0; dut.wr_addr.value = 0; dut.wr_data.value = 0; dut.rd_addr.value = 0
    for _ in range(5):
        await RisingEdge(dut.clk)


async def write(dut, addr, val):
    dut.wr_en.value = 1; dut.wr_addr.value = addr % 2048; dut.wr_data.value = val & 0xFF
    await RisingEdge(dut.clk)
    dut.wr_en.value = 0


async def read(dut, addr):
    dut.rd_addr.value = addr
    for _ in range(3):
        await RisingEdge(dut.clk)
    return sval(dut.rd_data)


@cocotb.test()
async def test_idle_read_parked_on_written_word(dut):
    """Read port parked at 0 (as after reset) while the loader writes bytes 0..3."""
    await setup(dut)
    vals = [17, -34, 51, -68]
    for i, v in enumerate(vals):
        await write(dut, i, v)
    for i, v in enumerate(vals):
        got = await read(dut, i)
        assert got == v, f"addr {i}: got {got}, expected {v}"


@cocotb.test()
async def test_live_read_other_bank_same_offset(dut):
    """Live read of address 5 (bank 0) in the same cycle as a write of 1029 (bank 1, offset 5)."""
    await setup(dut)
    await write(dut, 5, 85)
    dut.rd_addr.value = 5
    await RisingEdge(dut.clk)
    await write(dut, 1029, 102)
    await RisingEdge(dut.clk)
    await RisingEdge(dut.clk)
    got = sval(dut.rd_data)
    assert got == 85, f"live read of 5 during the bank-1 write: got {got}, expected 85"
    got = await read(dut, 1029)
    assert got == 102, f"addr 1029: got {got}, expected 102"
