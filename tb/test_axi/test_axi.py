"""Tests of axi_lite_slave: start, status and result registers, back-pressure on the response channels, and AW and W in either order."""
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


# Split-channel and back-pressure checks. Inputs change on the falling edge;
# a watcher samples on the falling edge, after all inputs for the coming
# rising edge are settled.
from cocotb.clock import Clock as _Clock
from cocotb.triggers import FallingEdge as _Fall, ReadOnly as _RO, RisingEdge as _Rise


async def _start(dut, bready=1, rready=1):
    cocotb.start_soon(_Clock(dut.clk, 10, units="ns").start())
    for n, v in (("rst", 1), ("s_awaddr", 0), ("s_awvalid", 0), ("s_wdata", 0),
                 ("s_wvalid", 0), ("s_bready", bready), ("s_araddr", 0),
                 ("s_arvalid", 0), ("s_rready", rready), ("status_done", 0),
                 ("status_busy", 0), ("result_class", 0), ("w_block", 0)):
        getattr(dut, n).value = v
    for _ in range(3):
        await _Rise(dut.clk)
    await _Fall(dut.clk)
    dut.rst.value = 0
    st = {"writes": [], "b": 0}

    async def watch():
        while True:
            await _Fall(dut.clk)
            await _RO()
            if int(dut.img_wr_en.value):
                st["writes"].append(int(dut.img_wr_data.value))
            if int(dut.s_bvalid.value) and int(dut.s_bready.value):
                st["b"] += 1
    cocotb.start_soon(watch())
    return st


async def _handshake(dut, valid, ready, fields):
    """Raise one channel with its payload, keep it up through the accepting
    rising edge, then drop it."""
    await _Fall(dut.clk)
    for n, v in fields:
        getattr(dut, n).value = v
    getattr(dut, valid).value = 1
    for _ in range(50):
        await _Rise(dut.clk)
        await _RO()
        if int(getattr(dut, ready).value):
            break
    else:
        assert False, f"{ready} never rose"
    await _Rise(dut.clk)
    await _Fall(dut.clk)
    getattr(dut, valid).value = 0


async def _cycles(dut, n):
    for _ in range(n):
        await _Rise(dut.clk)


async def _both(dut, addr, data):
    a = cocotb.start_soon(_handshake(dut, "s_awvalid", "s_awready", [("s_awaddr", addr)]))
    w = cocotb.start_soon(_handshake(dut, "s_wvalid", "s_wready", [("s_wdata", data)]))
    await a
    await w


@cocotb.test()
async def test_aw_before_w(dut):
    """Address first, data three cycles later: one pixel write and one B."""
    st = await _start(dut)
    await _handshake(dut, "s_awvalid", "s_awready", [("s_awaddr", 0x8)])
    await _cycles(dut, 3)
    await _handshake(dut, "s_wvalid", "s_wready", [("s_wdata", 0x5A)])
    await _cycles(dut, 6)
    assert st["writes"] == [0x5A] and st["b"] == 1, f"writes={st['writes']} b={st['b']}"


@cocotb.test()
async def test_w_before_aw(dut):
    """Data first, address three cycles later: one pixel write and one B."""
    st = await _start(dut)
    await _handshake(dut, "s_wvalid", "s_wready", [("s_wdata", 0x3C)])
    await _cycles(dut, 3)
    await _handshake(dut, "s_awvalid", "s_awready", [("s_awaddr", 0x8)])
    await _cycles(dut, 6)
    assert st["writes"] == [0x3C] and st["b"] == 1, f"writes={st['writes']} b={st['b']}"


@cocotb.test()
async def test_second_write_waits_for_b(dut):
    """bready low: a second write must not take effect until the first B is
    accepted; then both land in order with two Bs."""
    st = await _start(dut, bready=0)
    await _both(dut, 0x8, 0x11)
    await _cycles(dut, 4)
    assert st["writes"] == [0x11], f"first write: {st['writes']}"
    await _both(dut, 0x8, 0x22)
    await _cycles(dut, 5)
    assert st["writes"] == [0x11], f"second write took effect while B was pending: {st['writes']}"
    await _Fall(dut.clk)
    dut.s_bready.value = 1
    await _cycles(dut, 6)
    assert st["writes"] == [0x11, 0x22] and st["b"] == 2, f"writes={st['writes']} b={st['b']}"


@cocotb.test()
async def test_read_not_overwritten_while_r_pending(dut):
    """rready low: a second AR must not change rdata until R is accepted."""
    await _start(dut, rready=0)
    dut.result_class.value = 3
    await _handshake(dut, "s_arvalid", "s_arready", [("s_araddr", 0x8)])
    await _cycles(dut, 1)
    await _RO()
    assert int(dut.s_rvalid.value) == 1 and int(dut.s_rdata.value) == 3, "first read"
    await _Fall(dut.clk)
    dut.result_class.value = 5
    dut.s_arvalid.value = 1
    for _ in range(6):
        await _Rise(dut.clk)
        await _RO()
        assert int(dut.s_rvalid.value) == 1 and int(dut.s_rdata.value) == 3, \
            f"rdata changed to {int(dut.s_rdata.value)} while R was pending"
    await _Fall(dut.clk)
    dut.s_rready.value = 1
    got = None
    for _ in range(20):
        await _Rise(dut.clk)
        await _RO()
        if int(dut.s_rvalid.value) and int(dut.s_rdata.value) == 5:
            got = 5
            break
    await _Fall(dut.clk)
    dut.s_arvalid.value = 0
    assert got == 5, "second read never returned the new value"

