import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge
import numpy as np
import os
import sys
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..', '..'))
from common.mnist_input import quantize_pixel, load_mnist
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..', '..', 'model'))
import full_golden_model as golden  # bit-exact INT8 reference

AXI_CTRL    = 0x0
AXI_STATUS  = 0x4
AXI_RESULT  = 0x8
AXI_ADDR    = 0xC

N_IMAGES = int(os.environ.get("N_IMAGES", 50))  # env-overridable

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

WEIGHT_HEX = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "weights", "hex", "weights_all.hex")


async def write_weights(dut):
    """Host weight stream: all 14,344 weight bytes as 3,586 little-endian words
    at AXI 0x4. Each write is held until the slave accepts it (the loader stalls
    wready while its 2 KB window is full)."""
    with open(WEIGHT_HEX) as f:
        b = [int(l, 16) for l in f if l.strip()]
    assert len(b) == 14344, len(b)
    for i in range(0, len(b), 4):
        w = b[i] | (b[i + 1] << 8) | (b[i + 2] << 16) | (b[i + 3] << 24)
        await RisingEdge(dut.clk)
        dut.s_awaddr.value = 0x4
        dut.s_awvalid.value = 1
        dut.s_wdata.value = w
        dut.s_wvalid.value = 1
        dut.s_bready.value = 1
        for _ in range(2000000):
            await RisingEdge(dut.clk)
            if dut.s_awready.value == 1 and dut.s_wready.value == 1:
                break
        else:
            assert False, f"weight word {i // 4} never accepted"
        await RisingEdge(dut.clk)
        dut.s_awvalid.value = 0
        dut.s_wvalid.value = 0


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

# quantizer and loader: common/mnist_input.py

async def run_real_inference(dut, pixels, image_id):
    # Correct protocol: for each pixel, set address (0xC) then write data (0x8)
    for i, px in enumerate(pixels):
        await axi_write(dut, AXI_ADDR, i)
        await axi_write(dut, AXI_RESULT, quantize_pixel(int(px)))

    await axi_write(dut, AXI_CTRL, 1); cocotb.start_soon(write_weights(dut))  # assert start

    for cycle in range(500000):
        await RisingEdge(dut.clk)
        status = await axi_read(dut, AXI_STATUS)
        done = status & 0x1
        if done:
            result = await axi_read(dut, AXI_RESULT)
            digit = result & 0xF
            cocotb.log.info(f"Image {image_id}: RTL_output={digit} at cycle={cycle}")
            return digit
    assert False, f"Image {image_id}: TIMEOUT — status_done never asserted"

@cocotb.test()
async def test_real_mnist_images(dut):
    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())
    await reset_dut(dut)

    imgs, labels = load_mnist(N_IMAGES)
    correct = 0
    mismatches = []
    diverged = []
    params = golden.load_params()

    for idx in range(N_IMAGES):
        pixels = imgs[idx]
        true_label = int(labels[idx])
        rtl_digit = await run_real_inference(dut, pixels, idx)
        sp = [q - 256 if q > 127 else q for q in (quantize_pixel(int(b)) for b in pixels)]
        py_digit, _ = golden.predict(np.array(sp, dtype=np.int64), params)
        if rtl_digit != py_digit:
            diverged.append((idx, true_label, py_digit, rtl_digit))
            cocotb.log.error(f"Image {idx}: RTL {rtl_digit} != Python INT8 {py_digit}")

        if rtl_digit == true_label:
            correct += 1
            cocotb.log.info(f"Image {idx}: MATCH  true={true_label} rtl={rtl_digit}")
        else:
            mismatches.append((idx, true_label, rtl_digit))
            cocotb.log.error(f"Image {idx}: MISMATCH  true={true_label} rtl={rtl_digit}")

        await reset_dut(dut)

    cocotb.log.info(f"RESULT: {correct}/{N_IMAGES} correct")
    if mismatches:
        cocotb.log.error(f"Mismatches: {mismatches}")

    cocotb.log.info(f"RTL vs Python INT8: {N_IMAGES - len(diverged)}/{N_IMAGES} agree; accuracy vs labels {correct}/{N_IMAGES}")
    assert not diverged, f"RTL disagrees with the Python INT8 model on {len(diverged)} image(s) (idx, label, py, rtl): {diverged}"

@cocotb.test()
async def test_distinct_patterns(dut):
    """Diagnostic: does output change AT ALL between very different inputs?"""
    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())
    await reset_dut(dut)

    patterns = {
        "all_zero": [0]*784,
        "all_255":  [255]*784,
        "half_zero_half_255": [0]*392 + [255]*392,
    }

    outputs = {}
    for name, pix in patterns.items():
        digit = await run_real_inference(dut, pix, name)
        outputs[name] = digit
        await reset_dut(dut)

    cocotb.log.info(f"DIAGNOSTIC OUTPUTS: {outputs}")
    assert len(set(outputs.values())) > 1, f"FAIL: output is CONSTANT regardless of input data: {outputs}"

@cocotb.test()
async def test_check_buffer_contents(dut):
    """Diagnostic: after writing pixels, does image_buffer actually contain them?"""
    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())
    await reset_dut(dut)

    test_pixels = [200, 150, 100, 50, 25] + [0]*779  # distinct values at addr 0-4

    for i, px in enumerate(test_pixels):
        await axi_write(dut, AXI_ADDR, i)
        await axi_write(dut, AXI_RESULT, int(px) & 0xFF)

    await RisingEdge(dut.clk)

    readback = []
    for addr in range(5):
        val = int(dut.u_img_buf.u_sram.mem[addr].value)
        readback.append(val)

    cocotb.log.info(f"Wrote: {test_pixels[:5]}")
    cocotb.log.info(f"Read back from mem[]: {readback}")
    assert readback == test_pixels[:5], f"FAIL: buffer contents don't match what was written. Wrote {test_pixels[:5]}, got {readback}"

@cocotb.test()
async def test_trace_conv1_timing(dut):
    """Diagnostic: dump conv_engine's internal signals cycle-by-cycle to derive real timing"""
    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())
    await reset_dut(dut)

    test_pixels = list(range(1, 785))  # distinct value per address: pixel[i] = i+1

    for i, px in enumerate(test_pixels):
        await axi_write(dut, AXI_ADDR, i)
        await axi_write(dut, AXI_RESULT, int(px) & 0xFF)

    await axi_write(dut, AXI_CTRL, 1); cocotb.start_soon(write_weights(dut))

    for cycle in range(60):
        await RisingEdge(dut.clk)
        state = int(dut.u_conv.state.value)
        w0 = int(dut.u_conv.w0.value.signed_integer)
        a_r = int(dut.u_conv.a_r.value.signed_integer)
        mac_cnt = int(dut.u_conv.mac_cnt.value)
        mac_valid = int(dut.u_conv.mac_valid.value)
        img_addr = int(dut.img_wr_addr_w.value)
        img_data = int(dut.img_rd_data_w.value.signed_integer)
        cocotb.log.info(f"cyc={cycle} state={state} img_addr={img_addr} img_data={img_data} w0={w0} a_r={a_r} mac_cnt={mac_cnt} mac_valid={mac_valid}")
