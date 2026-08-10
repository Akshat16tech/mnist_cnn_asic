# test_top.py — Cocotb full system test for mnist_cnn_top
# SIM=verilator. Reports pass/fail per image. All 10 images must pass.
import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge, ClockCycles, ReadOnly
import os
import json

CLK_PERIOD = 30   # 33.33 MHz - matches signoff SDC (was 10 = 100 MHz, unfounded)
TIMEOUT_CYCLES = 600000   # inference is ~444,023 cycles; 300k timed out before completion

async def reset_dut(dut):
    dut.rst.value       = 1
    dut.s_awvalid.value = 0
    dut.s_wvalid.value  = 0
    dut.s_bready.value  = 0
    dut.s_arvalid.value = 0
    dut.s_rready.value  = 0
    dut.s_awaddr.value  = 0
    dut.s_wdata.value   = 0
    dut.s_araddr.value  = 0
    await ClockCycles(dut.clk, 5)
    dut.rst.value = 0
    await ClockCycles(dut.clk, 2)

async def axi_write(dut, addr, data):
    """AXI4-Lite write.

    Same defect class as axi_read had: the slave latches on
    (awvalid && awready && wvalid && wready), and the ready signals are
    short pulses. Sampling without ReadOnly() and dropping the valids
    during the ready pulse meant writes never committed - so no pixel
    ever reached image_buffer and every image produced the same
    prediction. One unified loop, ReadOnly() sampling, valids held
    until the handshake is confirmed."""
    dut.s_awaddr.value  = addr
    dut.s_awvalid.value = 1
    dut.s_wdata.value   = data
    dut.s_wvalid.value  = 1
    dut.s_bready.value  = 1

    aw_ok = False
    w_ok  = False
    for _ in range(60):
        await RisingEdge(dut.clk)
        await ReadOnly()
        if dut.s_awready.value == 1:
            aw_ok = True
        if dut.s_wready.value == 1:
            w_ok = True
        if aw_ok and w_ok:
            break

    await RisingEdge(dut.clk)
    await ReadOnly()
    # s_bvalid is a single-cycle pulse and is cleared immediately because
    # s_bready is pre-asserted. Check it on this edge too, not only in the
    # loop below - same defect that made axi_read miss s_rvalid.
    b_ok = (dut.s_bvalid.value == 1)
    await RisingEdge(dut.clk)
    dut.s_awvalid.value = 0
    dut.s_wvalid.value  = 0

    if not b_ok:
        for _ in range(60):
            await RisingEdge(dut.clk)
            await ReadOnly()
            if dut.s_bvalid.value == 1:
                b_ok = True
                break

    await RisingEdge(dut.clk)
    dut.s_bready.value = 0

    if not (aw_ok and w_ok and b_ok):
        cocotb.log.warning(
            f"axi_write(addr={addr:#x}, data={data:#x}) FAILED handshake: "
            f"aw_ok={aw_ok} w_ok={w_ok} b_ok={b_ok}")

async def axi_read(dut, addr):
    """AXI4-Lite read.

    The slave asserts s_arready as a 1-cycle pulse, latches on
    (s_arvalid && s_arready), then drives s_rvalid for a single cycle -
    and clears it immediately because s_rready is already high. Phasing
    two separate wait loops walks straight past that pulse. So: one loop,
    sample s_arready and s_rvalid on every edge, capture s_rdata the
    instant s_rvalid is seen."""
    dut.s_araddr.value  = addr
    dut.s_arvalid.value = 1
    dut.s_rready.value  = 1

    ar_ok = False
    r_ok  = False
    data  = 0

    for _ in range(60):
        await RisingEdge(dut.clk)
        await ReadOnly()
        if dut.s_arready.value == 1:
            ar_ok = True
        if dut.s_rvalid.value == 1:
            data = int(dut.s_rdata.value)
            r_ok = True
            break

    await RisingEdge(dut.clk)
    dut.s_arvalid.value = 0
    dut.s_rready.value  = 0
    await RisingEdge(dut.clk)

    if not ar_ok or not r_ok:
        cocotb.log.warning(
            f"axi_read(addr={addr:#x}) FAILED handshake: "
            f"ar_ok={ar_ok} r_ok={r_ok} data={data:#x}")
    return data

async def probe_image_buffer(dut, n=8):
    """Read image_buffer contents directly to prove writes landed."""
    try:
        vals = [int(dut.u_img_buf.mem[i].value) for i in range(n)]
        cocotb.log.info(f"PROBE image_buffer[0:{n}] = {vals}")
    except Exception as e:
        cocotb.log.info(f"PROBE failed: {e}")


async def load_image(dut, pixels):
    for i, px in enumerate(pixels):
        await axi_write(dut, 0xC, i)
        await axi_write(dut, 0x8, int(px) & 0xFF)
    cocotb.log.info(f"LOADED {len(pixels)} px, first 8 sent = {[int(p) & 0xFF for p in pixels[:8]]}")
    await probe_image_buffer(dut, 8)

async def conv1_raw_monitor(dut, out, n=8):
    """Capture the first n conv1 raw accumulator outputs."""
    seen = 0
    while seen < n:
        await RisingEdge(dut.clk)
        await ReadOnly()
        try:
            if int(dut.pool_wr_en_r.value) == 1 and seen < n:
                out.append([int(dut.conv_out_0_w.value.signed_integer),
                            int(dut.conv_out_1_w.value.signed_integer),
                            int(dut.conv_out_2_w.value.signed_integer),
                            int(dut.conv_out_3_w.value.signed_integer)])
                seen += 1
        except Exception:
            pass


async def pool_monitor(dut, store):
    """Record {pool_wr_addr: pool_out} keyed by the RTL's OWN write address.

    The previous monitor appended in arrival order and compared positionally
    against a channel-major golden file. The RTL writes pixel-major /
    channel-minor (addr = pixel*8 + ch), so those orderings are transposes of
    each other and the comparison mismatched on a fixed set of indices
    regardless of any RTL change - which is exactly what we observed
    (98 mismatches, unchanged across three separate RTL edits)."""
    while True:
        await RisingEdge(dut.clk)
        await ReadOnly()
        try:
            if int(dut.pool_wr_en_r.value) == 1:
                a = int(dut.pool_wr_addr_reg.value)
                v = int(dut.pool_out_0_w.value.signed_integer)
                store[a] = v
        except Exception:
            pass


async def conv1_monitor(dut, out):
    """Checksum conv1 outputs as they are written to the feature buffer."""
    while True:
        await RisingEdge(dut.clk)
        await ReadOnly()
        try:
            if int(dut.pool_wr_en_r.value) == 1:
                out.append(int(dut.pool_out_0_w.value.signed_integer))
        except Exception:
            pass


async def run_inference(dut):
    await axi_write(dut, 0x0, 1)
    last_state = None
    for cyc in range(TIMEOUT_CYCLES):
        await RisingEdge(dut.clk)
        try:
            csg = int(dut.conv_start_gated.value)
            cdw = int(dut.conv_done_w.value)
            bls = int(dut.bload_state.value)
        except Exception:
            csg = cdw = bls = -1
        if False:
            cocotb.log.info(f"cyc={cyc} conv_start_gated={csg} conv_done_w={cdw} bload_state={bls}")
        try:
            idone = int(dut.fsm_inference_done.value)
            dlatch = int(dut.u_axi.done_latch.value)
        except Exception:
            idone = dlatch = -1
        if idone == 1 or dlatch == 1:
            cocotb.log.info(f"cyc={cyc} inference_done={idone} done_latch={dlatch}")
        if cyc in (100, 500, 1000, 2000, 5000, 10000, 20000, 50000):
            try:
                bs  = int(dut.conv_bank_sel_w.value)
                ren = int(dut.conv_img_rd_en_w.value)
                rad = int(dut.conv_img_rd_addr_w.value)
                dat = int(dut.conv_img_rd_data_w.value)
                img = int(dut.img_rd_data_w.value)
                cocotb.log.info(f"BANK cyc={cyc} sel={bs} rd_en={ren} addr={rad} conv_sees={dat} img_buf={img}")
            except Exception as e:
                cocotb.log.info(f"BANK probe failed: {e}")
        try:
            idone = int(dut.fsm_inference_done.value)
            dlatch = int(dut.u_axi.done_latch.value)
        except Exception:
            idone = dlatch = -1
        if idone == 1 or dlatch == 1:
            cocotb.log.info(f"cyc={cyc} inference_done={idone} done_latch={dlatch}")
        if cyc < 20:
            cocotb.log.info(f"cyc={cyc} bload_state={bls} conv_start_gated={csg}")
        if cyc % 500 == 0:
            try:
                st = int(dut.u_fsm.state.value)
            except Exception:
                st = -1
            if st != last_state:
                cocotb.log.info(f"cyc={cyc} fsm_state={st}")
                last_state = st
        if 239000 <= cyc <= 240500:
            rst_val = int(dut.rst_synced.value) if dut.rst_synced.value.is_resolvable else -1
            cocotb.log.info(f"cyc={cyc} RAW_state={dut.u_fsm.state.value} rst_synced={rst_val}")
        if cyc % 50 == 0:
            status = await axi_read(dut, 0x4)
            if cyc % 5000 == 0 or (status & 0x1):
                cocotb.log.info(f"cyc={cyc} axi_read(0x4) status={status:#x} bit0={status & 0x1}")
            if status & 0x1:
                return cyc, True
    return TIMEOUT_CYCLES, False

def load_test_images():
    """Parse golden_outputs.txt as a flat token stream.

    The file is 10 records of [label, 784 pixels] = 7850 numbers, but the
    records are WRAPPED across many physical lines. The previous parser
    assumed one image per line, so each 'image' was a ~36-value fragment
    of border pixels (all -19) - identical for every image, which is why
    the design predicted the same class 10/10 times.

    Pixels are signed and zero-point shifted: background -19, peak ~126.
    """
    base = os.path.dirname(os.path.abspath(__file__))
    golden_path = os.path.join(base, '..', 'tb', 'golden_outputs.txt')
    images = []
    if os.path.exists(golden_path):
        toks = []
        with open(golden_path) as f:
            for line in f:
                line = line.strip()
                if not line or line.startswith('#'):
                    continue
                toks.extend(int(t) for t in line.split())
        cocotb.log.info(f"golden_outputs.txt: {len(toks)} tokens "
                        f"({len(toks)/785.0:.2f} records of 785)")
        i = 0
        while i + 785 <= len(toks) and len(images) < 10:
            label  = toks[i]
            pixels = toks[i+1:i+785]
            images.append((label, pixels))
            i += 785
    if not images:
        cocotb.log.warning("golden_outputs.txt not usable - zero image fallback")
        for _ in range(10):
            images.append((0, [0]*784))
    return images

@cocotb.test()
async def test_full_inference(dut):
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, units='ns').start())
    await reset_dut(dut)

    images = load_test_images()
    pool1_vals = []
    cocotb.start_soon(conv1_monitor(dut, pool1_vals))
    pool_map = {}
    cocotb.start_soon(pool_monitor(dut, pool_map))
    raw_vals = []
    cocotb.start_soon(conv1_raw_monitor(dut, raw_vals))
    passed = 0
    failed = 0
    results = []

    for idx, (label, pixels) in enumerate(images):
        pool1_vals.clear()
        pool_map.clear()
        await reset_dut(dut)
        await load_image(dut, pixels)
        cyc, done = await run_inference(dut)

        if not done:
            cocotb.log.error(f"Image {idx}: TIMEOUT after {cyc} cycles")
            failed += 1
            results.append({'image': idx, 'label': label, 'predicted': -1,
                           'pass': False, 'cycles': cyc})
            continue

        result_reg = await axi_read(dut, 0x8)
        predicted = result_reg & 0xF
        ok = (predicted == label)
        status = "PASS" if ok else "FAIL"
        cocotb.log.info(f"Image {idx}: label={label} predicted={predicted} cycles={cyc} {status}")
        if idx in (0, 6):
            try:
                gp = os.path.join(os.path.dirname(os.path.abspath(__file__)),
                                  '..', f'pool1_golden_full_img{idx}.json')
                gold = json.load(open(gp))
                if isinstance(gold, dict):
                    gold = list(gold.values())
                gold = [int(v) for v in gold]
                got  = pool1_vals[:len(gold)]
                cocotb.log.info(f"POOL1 rtl_count={len(pool1_vals)} golden_count={len(gold)}")
                cocotb.log.info(f"POOL1 rtl[0:16]    = {got[:16]}")
                cocotb.log.info(f"POOL1 golden[0:16] = {gold[:16]}")
                cocotb.log.info(f"POOL1 rtl_sum={sum(got)} golden_sum={sum(gold)}")
                mism = [(i,a,b) for i,(a,b) in enumerate(zip(got,gold)) if a!=b]
                cocotb.log.info(f"POOL1 mismatches={len(mism)} first5={mism[:5]}")
                pos = [(i//169, (i%169)//13, (i%169)%13) for i,_,_ in mism]
                cols = {}
                rows = {}
                for c,r,cc in pos:
                    cols[cc]=cols.get(cc,0)+1
                    rows[r]=rows.get(r,0)+1
                cocotb.log.info(f"POOL1 fails by COL: {dict(sorted(cols.items()))}")
                cocotb.log.info(f"POOL1 fails by ROW: {dict(sorted(rows.items()))}")
                cocotb.log.info("POOL1 --- ADDRESS-MAPPED COMPARISON ---")
                bad = []
                miss = 0
                for gi, gv in enumerate(gold):
                    ch = gi // 169
                    pix = gi % 169
                    addr = pix * 8 + ch
                    if addr not in pool_map:
                        miss += 1
                        continue
                    if pool_map[addr] != gv:
                        bad.append((gi, addr, pool_map[addr], gv))
                cocotb.log.info(f"POOL1 ADDR-MAPPED: checked={len(gold)-miss} "
                                f"missing={miss} mismatches={len(bad)}")
                cocotb.log.info(f"POOL1 ADDR-MAPPED first5 (gidx,addr,rtl,gold)={bad[:5]}")
                cocotb.log.info(f"POOL1 pool_map size={len(pool_map)} "
                                f"addr range={min(pool_map) if pool_map else None}"
                                f"..{max(pool_map) if pool_map else None}")
                cocotb.log.info(f"POOL1 SORTED equal? {sorted(got)==sorted(gold)}  "
                                f"rtl_multiset_diff={len(set(got)^set(gold))}")
                from collections import Counter
                cg, cd = Counter(got), Counter(gold)
                cocotb.log.info(f"POOL1 only_in_rtl={sorted(set(got)-set(gold))} "
                                f"only_in_gold={sorted(set(gold)-set(got))}")
                diffs = {v:(cg.get(v,0)-cd.get(v,0)) for v in set(cg)|set(cd)
                         if cg.get(v,0)!=cd.get(v,0)}
                cocotb.log.info(f"POOL1 count_deltas={dict(sorted(diffs.items()))}")
                best=(None,10**9)
                for off in range(0,40):
                    g2=gold; r2=pool1_vals[off:off+len(gold)]
                    if len(r2)<len(gold): break
                    n=sum(1 for a,b in zip(r2,g2) if a!=b)
                    if n<best[1]: best=(off,n)
                cocotb.log.info(f"POOL1 BEST OFFSET={best[0]} mismatches={best[1]} (was {len(mism)} at offset 0)")
                cocotb.log.info(f"CONV1_RAW rtl first 4 writes = {raw_vals[:4]}")
                cocotb.log.info(f"CONV1_RAW golden pix(0,0)   = [3317, -2034, 5250, -1806]")
            except Exception as e:
                cocotb.log.info(f"POOL1 compare failed: {e}")

        if ok:
            passed += 1
        else:
            failed += 1

        results.append({'image': idx, 'label': label, 'predicted': predicted,
                       'pass': ok, 'cycles': cyc})

    base = os.path.dirname(os.path.abspath(__file__))
    out_path = os.path.join(base, '..', 'sim', 'top_results.json')
    os.makedirs(os.path.dirname(out_path), exist_ok=True)
    with open(out_path, 'w') as f:
        json.dump({'passed': passed, 'failed': failed,
                  'pass_rate': f"{passed}/10", 'results': results}, f, indent=2)

    cocotb.log.info(f"SUMMARY: {passed}/10 images passed")
    assert passed == 10, f"FAIL: only {passed}/10 images passed"

@cocotb.test()
async def test_mid_inference_reset(dut):
    """Negative: reset mid-inference — FSM must return to IDLE"""
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, units='ns').start())
    await reset_dut(dut)
    await load_image(dut, [128]*784)
    await axi_write(dut, 0x0, 1)
    await ClockCycles(dut.clk, 100)
    await reset_dut(dut)
    status = await axi_read(dut, 0x4)
    assert (status & 0x2) == 0, f"FAIL mid-reset: busy still set status=0x{status:08x}"
    cocotb.log.info("PASS test_mid_inference_reset: FSM returned to IDLE")

@cocotb.test()
async def test_double_start(dut):
    """Negative: double start pulse — must not corrupt FSM"""
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, units='ns').start())
    await reset_dut(dut)
    await load_image(dut, [64]*784)
    await axi_write(dut, 0x0, 1)
    await ClockCycles(dut.clk, 5)
    await axi_write(dut, 0x0, 1)
    for _ in range(TIMEOUT_CYCLES):
        await RisingEdge(dut.clk)
        status = await axi_read(dut, 0x4)
        if status & 0x1:
            break
    else:
        assert False, "FAIL double_start: inference never completed"
    cocotb.log.info("PASS test_double_start: inference completed despite double start")

@cocotb.test()
async def test_all_zero_image(dut):
    """Negative: all-zero input — must complete, result in 0-9"""
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, units='ns').start())
    await reset_dut(dut)
    await load_image(dut, [0]*784)
    cyc, done = await run_inference(dut)
    assert done, f"FAIL all_zero: timeout after {cyc} cycles"
    result = await axi_read(dut, 0x8)
    predicted = result & 0xF
    assert 0 <= predicted <= 9, f"FAIL all_zero: invalid class {predicted}"
    cocotb.log.info(f"PASS test_all_zero_image: predicted={predicted} in {cyc} cycles")

@cocotb.test()
async def test_all_255_image(dut):
    """Negative: all-255 input — must complete without overflow hang"""
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, units='ns').start())
    await reset_dut(dut)
    await load_image(dut, [255]*784)
    cyc, done = await run_inference(dut)
    assert done, f"FAIL all_255: timeout after {cyc} cycles"
    result = await axi_read(dut, 0x8)
    predicted = result & 0xF
    assert 0 <= predicted <= 9, f"FAIL all_255: invalid class {predicted}"
    cocotb.log.info(f"PASS test_all_255_image: predicted={predicted} in {cyc} cycles")


@cocotb.test()
async def test_inference_throughput(dut):
    """Measure inference latency and throughput at 100MHz"""
    cocotb.start_soon(Clock(dut.clk, CLK_PERIOD, units='ns').start())
    await reset_dut(dut)

    images = load_test_images()
    label, pixels = images[0]
    await load_image(dut, pixels)

    cycle_start = 0
    cycle_end = 0
    counter = 0

    async def count_cycles():
        nonlocal counter
        while True:
            await RisingEdge(dut.clk)
            counter += 1

    cocotb.start_soon(count_cycles())
    cycle_start = counter
    cyc, done = await run_inference(dut)
    cycle_end = counter

    inference_cycles = cycle_end - cycle_start
    clk_mhz = 1000.0 / CLK_PERIOD
    inference_us = inference_cycles / clk_mhz
    throughput = 1e6 / inference_us

    cocotb.log.info(f"=== THROUGHPUT MEASUREMENT ===")
    cocotb.log.info(f"Inference cycles: {inference_cycles}")
    cocotb.log.info(f"Clock frequency: {clk_mhz:.1f} MHz")
    cocotb.log.info(f"Inference latency: {inference_us:.1f} us")
    cocotb.log.info(f"Throughput: {throughput:.1f} images/second")

    assert done, f"Inference did not complete"
