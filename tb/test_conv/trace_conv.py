import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge, FallingEdge, ClockCycles

@cocotb.test()
async def test_trace(dut):
    cocotb.start_soon(Clock(dut.clk, 10, unit="ns").start())
    dut.rst.value=1; dut.start.value=0; dut.act_in.value=0
    dut.rom_data.value=0; dut.filter_base_addr.value=0
    dut.bias_0.value=0; dut.bias_1.value=0
    dut.bias_2.value=0; dut.bias_3.value=0
    await ClockCycles(dut.clk, 4)
    dut.rst.value=0
    await RisingEdge(dut.clk)

    weights = [1,2,3,4,5,6,7,8,9]
    acts    = [1,1,1,1,1,1,1,1,1]

    async def rom_driver():
        mem = {i: weights[i] for i in range(9)}
        while True:
            await FallingEdge(dut.clk)
            addr = int(dut.rom_addr.value)
            dut.rom_data.value = mem.get(addr, 0) & 0xFF

    cocotb.start_soon(rom_driver())

    dut.filter_base_addr.value = 0
    dut.start.value = 1
    await RisingEdge(dut.clk)
    dut.start.value = 0

    for cyc in range(40):
        if cyc < 9:
            dut.act_in.value = 1
        else:
            dut.act_in.value = 0
        await RisingEdge(dut.clk)
        state = int(dut.state.value)
        addr  = int(dut.rom_addr.value)
        rdata = int(dut.rom_data.value)
        if rdata > 127: rdata -= 256
        mac_w = int(dut.mac_w.value)
        if mac_w > 127: mac_w -= 256
        mac_a = int(dut.mac_a.value)
        if mac_a > 127: mac_a -= 256
        mv    = int(dut.mac_valid.value)
        mc    = int(dut.mac_cnt.value)
        done  = int(dut.done.value)
        acc   = int(dut.out_acc_0.value)
        if acc >= 2**31: acc -= 2**32
        dut._log.info(f"cyc={cyc:2d} st={state} addr={addr:2d} rdata={rdata:3d} mac_w={mac_w:3d} mac_a={mac_a:2d} mv={mv} mc={mc:2d} done={done} acc={acc}")
        if done:
            break
