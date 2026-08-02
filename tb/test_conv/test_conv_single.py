import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge, FallingEdge

CLK_PERIOD = 10

def s8(v):
    v = max(-128, min(127, int(v)))
    return v if v >= 0 else v + 256

def s32(v):
    v = int(v)
    return v - 2**32 if v >= 2**31 else v

async def reset_dut(dut):
    dut.rst.value = 1
    dut.start.value = 0
    dut.img_base_addr.value = 0
    dut.chan_stride.value = 0
    dut.num_channels.value = 0
    dut.plane_width.value = 28
    dut.bank_sel.value = 0
    dut.img_rd_data.value = 0
    dut.rom_data.value = 0
    dut.filter_base_0.value = 0
    dut.filter_base_1.value = 0
    dut.filter_base_2.value = 0
    dut.filter_base_3.value = 0
    dut.bias_0.value = 0
    dut.bias_1.value = 0
    dut.bias_2.value = 0
    dut.bias_3.value = 0
    for _ in range(6):
        await RisingEdge(dut.clk)
    dut.rst.value = 0
    await RisingEdge(dut.clk)

def make_mem_driver(addr_sig, data_sig, mem):
    async def driver(dut):
        addr_d1 = 0
        while True:
            await FallingEdge(dut.clk)
            val = mem.get(addr_d1, 0)
            data_sig.value = val if val >= 0 else val + 256
            addr_d1 = int(addr_sig.value)
    return driver

@cocotb.test()
async def test_single_filter_conv(dut):
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, unit="ns").start())
    await reset_dut(dut)

    # Weight ROM: filter0 taps at addr 0-8, filters 1-3 zero at 9-35
    w_mem = {i: (i + 1) for i in range(9)}  # 1..9

    # Image memory: 3x3 window at plane_width=28 -> addrs 0,1,2,28,29,30,56,57,58
    img_addrs = [0, 1, 2, 28, 29, 30, 56, 57, 58]
    img_mem = {a: 1 for a in img_addrs}

    cocotb.start_soon(make_mem_driver(dut.rom_addr, dut.rom_data, w_mem)(dut))
    cocotb.start_soon(make_mem_driver(dut.img_rd_addr, dut.img_rd_data, img_mem)(dut))

    dut.filter_base_0.value = 0
    dut.filter_base_1.value = 9
    dut.filter_base_2.value = 18
    dut.filter_base_3.value = 27
    dut.img_base_addr.value = 0
    dut.chan_stride.value = 0
    dut.num_channels.value = 1
    dut.plane_width.value = 28
    dut.bank_sel.value = 0
    dut.bias_0.value = 0
    dut.bias_1.value = 0
    dut.bias_2.value = 0
    dut.bias_3.value = 0

    dut.start.value = 1
    await RisingEdge(dut.clk)
    dut.start.value = 0

    for _ in range(300):
        await RisingEdge(dut.clk)
        if int(dut.done.value) == 1:
            acc0 = s32(dut.out_acc_0.value)
            acc1 = s32(dut.out_acc_1.value)
            acc2 = s32(dut.out_acc_2.value)
            acc3 = s32(dut.out_acc_3.value)
            golden0 = sum(range(1, 10))  # 45
            assert acc0 == golden0, f"FAIL acc0: expected {golden0} got {acc0}"
            assert acc1 == 0, f"FAIL acc1: expected 0 got {acc1}"
            assert acc2 == 0, f"FAIL acc2: expected 0 got {acc2}"
            assert acc3 == 0, f"FAIL acc3: expected 0 got {acc3}"
            dut._log.info(f"PASS test_single_filter_conv: acc0={acc0} acc1={acc1} acc2={acc2} acc3={acc3}")
            return
    assert False, "done never asserted"

@cocotb.test()
async def test_two_channel_accumulate(dut):
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, unit="ns").start())
    await reset_dut(dut)

    # Channel 0: taps 0-8 weights 1..9, Channel 1: taps 9-17 weights 1..9 again
    w_mem = {}
    for c in range(2):
        for t in range(9):
            w_mem[c*9 + t] = t + 1  # filter0 weights only

    # Both channel planes use same 3x3 window pattern, offset by chan_stride
    img_addrs_ch0 = [0, 1, 2, 28, 29, 30, 56, 57, 58]
    img_addrs_ch1 = [784 + a for a in img_addrs_ch0]  # chan_stride = 784 (28*28)
    img_mem = {a: 1 for a in img_addrs_ch0 + img_addrs_ch1}

    cocotb.start_soon(make_mem_driver(dut.rom_addr, dut.rom_data, w_mem)(dut))
    cocotb.start_soon(make_mem_driver(dut.img_rd_addr, dut.img_rd_data, img_mem)(dut))

    dut.filter_base_0.value = 0
    dut.filter_base_1.value = 9   # dummy, unused by filter1 in this test
    dut.filter_base_2.value = 18
    dut.filter_base_3.value = 27
    dut.img_base_addr.value = 0
    dut.chan_stride.value = 784
    dut.num_channels.value = 2
    dut.plane_width.value = 28
    dut.bank_sel.value = 0
    dut.bias_0.value = 0
    dut.bias_1.value = 0
    dut.bias_2.value = 0
    dut.bias_3.value = 0

    dut.start.value = 1
    await RisingEdge(dut.clk)
    dut.start.value = 0

    for _ in range(600):
        await RisingEdge(dut.clk)
        if int(dut.done.value) == 1:
            acc0 = s32(dut.out_acc_0.value)
            golden0 = 2 * sum(range(1, 10))  # 45 per channel, 2 channels = 90
            assert acc0 == golden0, f"FAIL acc0: expected {golden0} got {acc0}"
            dut._log.info(f"PASS test_two_channel_accumulate: acc0={acc0} (expected {golden0})")
            return
    assert False, "done never asserted"
