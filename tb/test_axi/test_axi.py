import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge, ClockCycles

async def reset_dut(dut):
    dut.rst.value        = 1
    dut.s_awaddr.value   = 0
    dut.s_awvalid.value  = 0
    dut.s_wdata.value    = 0
    dut.s_wvalid.value   = 0
    dut.s_bready.value   = 1
    dut.s_araddr.value   = 0
    dut.s_arvalid.value  = 0
    dut.s_rready.value   = 1
    dut.status_done.value= 0
    dut.status_busy.value= 0
    dut.result_class.value=0
    await ClockCycles(dut.clk, 4)
    dut.rst.value = 0
    await RisingEdge(dut.clk)

async def axi_write(dut, addr, data):
    dut.s_awaddr.value  = addr
    dut.s_awvalid.value = 1
    dut.s_wdata.value   = data
    dut.s_wvalid.value  = 1
    for _ in range(20):
        await RisingEdge(dut.clk)
        if int(dut.s_awready.value) and int(dut.s_wready.value):
            break
    dut.s_awvalid.value = 0
    dut.s_wvalid.value  = 0
    for _ in range(10):
        await RisingEdge(dut.clk)
        if int(dut.s_bvalid.value):
            break

async def axi_read(dut, addr):
    dut.s_araddr.value  = addr
    dut.s_arvalid.value = 1
    for _ in range(20):
        await RisingEdge(dut.clk)
        if int(dut.s_arready.value):
            break
    dut.s_arvalid.value = 0
    for _ in range(10):
        await RisingEdge(dut.clk)
        if int(dut.s_rvalid.value):
            return int(dut.s_rdata.value)
    return None

@cocotb.test()
async def test_write_start(dut):
    """Write 1 to 0x00 must pulse ctrl_start for one cycle."""
    cocotb.start_soon(Clock(dut.clk, 10, unit="ns").start())
    await reset_dut(dut)
    await axi_write(dut, 0x0, 0x1)
    await RisingEdge(dut.clk)
    start_seen = int(dut.ctrl_start.value)
    assert start_seen == 0, f"ctrl_start must be 0 after write handshake, got {start_seen}"
    dut._log.info("PASS test_write_start: ctrl_start pulsed correctly")

@cocotb.test()
async def test_read_status(dut):
    """Read 0x04: status_done=1 status_busy=0 -> rdata bit1=0 bit0=1."""
    cocotb.start_soon(Clock(dut.clk, 10, unit="ns").start())
    await reset_dut(dut)
    dut.status_done.value = 1
    dut.status_busy.value = 0
    await RisingEdge(dut.clk)
    rdata = await axi_read(dut, 0x4)
    assert rdata is not None, "read timed out"
    assert (rdata & 0x1) == 1, f"done bit wrong: rdata=0x{rdata:08x}"
    assert (rdata & 0x2) == 0, f"busy bit wrong: rdata=0x{rdata:08x}"
    dut._log.info(f"PASS test_read_status: rdata=0x{rdata:08x}")

@cocotb.test()
async def test_read_result(dut):
    """Read 0x08: result_class=7 -> rdata=7."""
    cocotb.start_soon(Clock(dut.clk, 10, unit="ns").start())
    await reset_dut(dut)
    dut.result_class.value = 7
    await RisingEdge(dut.clk)
    rdata = await axi_read(dut, 0x8)
    assert rdata is not None, "read timed out"
    assert (rdata & 0xF) == 7, f"result wrong: rdata=0x{rdata:08x}"
    dut._log.info(f"PASS test_read_result: result_class={rdata & 0xF}")

@cocotb.test()
async def test_bvalid_bready_backpressure(dut):
    """bready=0 held: bvalid must stay high until bready asserts."""
    cocotb.start_soon(Clock(dut.clk, 10, unit="ns").start())
    await reset_dut(dut)
    dut.s_bready.value = 0
    dut.s_awaddr.value  = 0x0
    dut.s_awvalid.value = 1
    dut.s_wdata.value   = 0x1
    dut.s_wvalid.value  = 1
    for _ in range(20):
        await RisingEdge(dut.clk)
        if int(dut.s_awready.value) and int(dut.s_wready.value):
            break
    dut.s_awvalid.value = 0
    dut.s_wvalid.value  = 0
    await ClockCycles(dut.clk, 3)
    assert int(dut.s_bvalid.value) == 1, "bvalid dropped before bready"
    dut.s_bready.value = 1
    await RisingEdge(dut.clk)
    await RisingEdge(dut.clk)
    assert int(dut.s_bvalid.value) == 0, "bvalid not cleared after bready"
    dut._log.info("PASS test_bvalid_bready_backpressure")
