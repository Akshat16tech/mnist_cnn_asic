import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge, Timer
import random

AXI_CTRL   = 0x0
AXI_STATUS = 0x4
AXI_RESULT = 0x8

async def axi_write(dut, addr, data):
    await RisingEdge(dut.clk)
    dut.s_awaddr.value  = addr
    dut.s_awvalid.value = 1
    dut.s_wdata.value   = data
    dut.s_wvalid.value  = 1
    dut.s_bready.value  = 1
    for _ in range(20):
        await RisingEdge(dut.clk)
        if dut.s_awready.value == 1 and dut.s_wready.value == 1:
            break
    await RisingEdge(dut.clk)
    dut.s_awvalid.value = 0
    dut.s_wvalid.value  = 0

async def axi_read(dut, addr):
    await RisingEdge(dut.clk)
    dut.s_araddr.value  = addr
    dut.s_arvalid.value = 1
    dut.s_rready.value  = 1
    for _ in range(20):
        await RisingEdge(dut.clk)
        if dut.s_arready.value == 1:
            break
    await RisingEdge(dut.clk)
    val = int(dut.s_rdata.value)
    dut.s_arvalid.value = 0
    return val

async def reset_dut(dut):
    dut.rst.value       = 1
    dut.s_awaddr.value  = 0
    dut.s_awvalid.value = 0
    dut.s_wdata.value   = 0
    dut.s_wvalid.value  = 0
    dut.s_bready.value  = 0
    dut.s_araddr.value  = 0
    dut.s_arvalid.value = 0
    dut.s_rready.value  = 0
    for _ in range(8):
        await RisingEdge(dut.clk)
    dut.rst.value = 0
    for _ in range(2):
        await RisingEdge(dut.clk)

async def run_inference(dut, image_pixels, image_id):
    # Write image pixels via AXI
    for i, px in enumerate(image_pixels):
        await axi_write(dut, AXI_STATUS, i)        # set addr
        await axi_write(dut, AXI_RESULT, px & 0xFF) # write pixel

    # Assert START
    await axi_write(dut, AXI_CTRL, 1)

    # Poll for done — max 500000 cycles
    for cycle in range(500000):
        await RisingEdge(dut.clk)
        if dut.u_fsm.inference_done.value == 1:
            result = await axi_read(dut, AXI_RESULT)
            digit = result & 0xF
            assert digit <= 9, f"Image {image_id}: digit {digit} out of range"
            cocotb.log.info(f"Image {image_id}: PASS digit={digit} at cycle={cycle}")
            return digit
    assert False, f"Image {image_id}: TIMEOUT — inference_done never asserted"

@cocotb.test()
async def test_full_inference(dut):
    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())
    await reset_dut(dut)

    passed = 0
    for img_id in range(10):
        # Use deterministic pixel pattern per image
        random.seed(img_id * 42)
        pixels = [random.randint(0, 255) for _ in range(784)]
        digit = await run_inference(dut, pixels, img_id)
        passed += 1
        # Reset between inferences
        await reset_dut(dut)

    cocotb.log.info(f"ALL PASS: {passed}/10 images completed inference successfully")
    assert passed == 10, f"Only {passed}/10 passed"

@cocotb.test()
async def test_mid_inference_reset(dut):
    """Negative: reset mid-inference, FSM must return to IDLE"""
    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())
    await reset_dut(dut)
    random.seed(99)
    pixels = [random.randint(0, 255) for _ in range(784)]
    for i, px in enumerate(pixels):
        dut.s_awvalid.value = 1
        dut.s_awaddr.value  = 0x4 + i
        dut.s_wvalid.value  = 1
        dut.s_wdata.value   = px
        await RisingEdge(dut.clk)
    dut.s_awvalid.value = 0
    dut.s_wvalid.value  = 0
    # Start inference
    dut.s_awvalid.value = 1; dut.s_awaddr.value = 0x0
    dut.s_wvalid.value  = 1; dut.s_wdata.value  = 0x1
    await RisingEdge(dut.clk)
    dut.s_awvalid.value = 0; dut.s_wvalid.value = 0
    # Wait a few cycles then reset mid-inference
    for _ in range(20):
        await RisingEdge(dut.clk)
    await reset_dut(dut)
    await RisingEdge(dut.clk)
    assert dut.busy.value == 0, "FAIL: busy still high after mid-inference reset"
    assert dut.inference_done.value == 0, "FAIL: inference_done high after reset"

@cocotb.test()
async def test_double_start(dut):
    """Negative: second start during inference must be ignored"""
    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())
    await reset_dut(dut)
    # Start inference
    dut.s_awvalid.value = 1; dut.s_awaddr.value = 0x0
    dut.s_wvalid.value  = 1; dut.s_wdata.value  = 0x1
    await RisingEdge(dut.clk)
    dut.s_awvalid.value = 0; dut.s_wvalid.value = 0
    await RisingEdge(dut.clk)
    busy_first = dut.busy.value
    # Second start pulse
    dut.s_awvalid.value = 1; dut.s_awaddr.value = 0x0
    dut.s_wvalid.value  = 1; dut.s_wdata.value  = 0x1
    await RisingEdge(dut.clk)
    dut.s_awvalid.value = 0; dut.s_wvalid.value = 0
    await RisingEdge(dut.clk)
    assert dut.busy.value == 1, "FAIL: busy dropped on double-start"

@cocotb.test()
async def test_all_zero_image(dut):
    """Negative: all-zero image must complete inference without hang"""
    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())
    await reset_dut(dut)
    pixels = [0] * 784
    digit = await run_inference(dut, pixels, image_id=100)
    assert 0 <= digit <= 9, f"FAIL: invalid class {digit} for zero image"

@cocotb.test()
async def test_all_255_image(dut):
    """Negative: all-255 image must complete inference without hang"""
    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())
    await reset_dut(dut)
    pixels = [255] * 784
    digit = await run_inference(dut, pixels, image_id=101)
    assert 0 <= digit <= 9, f"FAIL: invalid class {digit} for saturated image"
