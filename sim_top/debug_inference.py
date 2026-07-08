import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge, ClockCycles

CLK_PERIOD = 10

async def reset_dut(dut):
    dut.rst.value = 1
    dut.s_awvalid.value = 0; dut.s_wvalid.value = 0; dut.s_bready.value = 0
    dut.s_arvalid.value = 0; dut.s_rready.value = 0
    dut.s_awaddr.value = 0;  dut.s_wdata.value = 0;  dut.s_araddr.value = 0
    await ClockCycles(dut.clk, 10)
    dut.rst.value = 0
    await ClockCycles(dut.clk, 5)

async def axi_write(dut, addr, data):
    dut.s_awaddr.value = addr; dut.s_awvalid.value = 1
    dut.s_wdata.value = data;  dut.s_wvalid.value = 1; dut.s_bready.value = 1
    for _ in range(20):
        await RisingEdge(dut.clk)
        if int(dut.s_awready.value) == 1 and int(dut.s_wready.value) == 1:
            break
    await RisingEdge(dut.clk)
    dut.s_awvalid.value = 0; dut.s_wvalid.value = 0
    for _ in range(20):
        await RisingEdge(dut.clk)
        if int(dut.s_bvalid.value) == 1:
            break
    await RisingEdge(dut.clk)
    dut.s_bready.value = 0

@cocotb.test()
async def test_fsm_trace(dut):
    """Run all-zero image, print FSM state every 10000 cycles until done or 500K."""
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, units='ns').start())
    await reset_dut(dut)

    # Load all-zero image
    for i in range(784):
        await axi_write(dut, 0xC, i)
        await axi_write(dut, 0x8, 0)

    # Start inference
    await axi_write(dut, 0x0, 1)
    cocotb.log.info("START inference — tracing FSM state every 10000 cycles")

    prev_state = -1
    for chunk in range(50):   # 50 x 10000 = 500000 cycles max
        await ClockCycles(dut.clk, 10000)
        cyc = (chunk+1) * 10000
        try:
            state = int(dut.u_fsm.state.value)
            busy  = int(dut.u_fsm.busy.value)
            done  = int(dut.u_fsm.inference_done.value)
            sub   = int(dut.u_fsm.sub.value)
            pix   = int(dut.u_fsm.pixel_cnt.value)
            filt  = int(dut.u_fsm.filter_cnt.value)
            neur  = int(dut.u_fsm.neuron_cnt.value)
            cocotb.log.info(f"cyc={cyc:6d} state={state} sub={sub} pix={pix} filt={filt} neur={neur} busy={busy} done={done}")
            if done:
                cocotb.log.info(f"INFERENCE DONE at cycle {cyc}")
                break
            if state != prev_state:
                cocotb.log.info(f"  --> FSM state changed to {state}")
                prev_state = state
        except Exception as e:
            cocotb.log.warning(f"cyc={cyc}: signal read error: {e}")
