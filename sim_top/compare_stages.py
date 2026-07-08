import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge, ClockCycles
import os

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

def load_test_images():
    base = os.path.dirname(os.path.abspath(__file__))
    path = os.path.join(base, '..', 'tb', 'golden_outputs.txt')
    images = []
    with open(path) as f:
        for line in f:
            line = line.strip()
            if not line or line.startswith('#'):
                continue
            parts = line.split()
            if len(parts) >= 785:
                images.append((int(parts[0]), [int(p) for p in parts[1:785]]))
            if len(images) >= 2:
                break
    return images

async def load_image(dut, pixels):
    for i, p in enumerate(pixels):
        await axi_write(dut, 0xC, i)
        await axi_write(dut, 0x8, p & 0xFF)

def dump_bank(dut, bank_name, n):
    """Sum + first 10 values of a feature_buffer bank, as a cheap fingerprint."""
    handle = getattr(dut.u_feat_buf, bank_name)
    vals = [int(handle[i].value) for i in range(n)]
    signed_vals = [v - 256 if v > 127 else v for v in vals]
    return sum(signed_vals), signed_vals[:10]

def dump_fc2(dut):
    """Sum + all 10 values of fc2_buf (raw INT32 pre-argmax logits)."""
    vals = []
    for i in range(10):
        raw = int(dut.u_fsm.fc2_buf[i].value)
        if raw > 0x7FFFFFFF:
            raw -= 0x100000000
        vals.append(raw)
    return sum(vals), vals

async def run_and_snapshot(dut, pixels, label):
    await reset_dut(dut)
    await load_image(dut, pixels)
    await axi_write(dut, 0x0, 1)  # start

    snapshots = {}
    prev_state = -1
    for _ in range(400000):  # full inference is ~347000 cycles; give headroom
        await RisingEdge(dut.clk)
        state = int(dut.u_fsm.state.value)
        if state != prev_state:
            cocotb.log.info(f"[label={label}] FSM state -> {state}")
            # snapshot feature_buffer right as we LEAVE each conv/pool/fc stage
            if prev_state == 2:   # was CONV1, now POOL1: bank0 has conv1 output
                snapshots['post_conv1'] = dump_bank(dut, 'bank0', 200)
            if prev_state == 3:   # was POOL1, now CONV2: bank1 has pool1 output
                snapshots['post_pool1'] = dump_bank(dut, 'bank1', 200)
            if prev_state == 4:   # was CONV2, now POOL2: bank0 has conv2 output
                snapshots['post_conv2'] = dump_bank(dut, 'bank0', 200)
            if prev_state == 5:   # was POOL2, now FC1: bank1 has pool2 output
                snapshots['post_pool2'] = dump_bank(dut, 'bank1', 200)
            if prev_state == 6:   # was FC1, now FC2: bank0 has FC1 output (128 neurons)
                snapshots['post_fc1'] = dump_bank(dut, 'bank0', 128)
            if prev_state == 7:   # was FC2, now ARGMAX: fc2_buf has 10 raw logits
                snapshots['post_fc2'] = dump_fc2(dut)
            prev_state = state
        if int(dut.u_fsm.inference_done.value) == 1:
            result = int(dut.result_class_wire.value) if hasattr(dut, 'result_class_wire') else -1
            cocotb.log.info(f"[label={label}] DONE, predicted={result}")
            break
    return snapshots

@cocotb.test()
async def test_compare_two_images(dut):
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, unit='ns').start())
    images = load_test_images()
    assert len(images) >= 2, "need at least 2 images in golden_outputs.txt"

    (labelA, pixelsA), (labelB, pixelsB) = images[0], images[1]

    snapA = await run_and_snapshot(dut, pixelsA, f"A(true={labelA})")
    snapB = await run_and_snapshot(dut, pixelsB, f"B(true={labelB})")

    cocotb.log.info("=" * 70)
    cocotb.log.info("STAGE-BY-STAGE COMPARISON (checksum, first10 / all10 for fc2)")
    cocotb.log.info("=" * 70)
    for stage in ['post_conv1', 'post_pool1', 'post_conv2', 'post_pool2', 'post_fc1', 'post_fc2']:
        a = snapA.get(stage, ('MISSING', []))
        b = snapB.get(stage, ('MISSING', []))
        same = "SAME <-- bug is here or earlier" if a == b else "different (good, still distinguishing images)"
        cocotb.log.info(f"{stage}: A={a}  B={b}  => {same}")
