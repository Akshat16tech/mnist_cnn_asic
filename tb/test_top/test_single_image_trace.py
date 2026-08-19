import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge
import numpy as np
import torch
import torchvision
import torchvision.transforms as transforms

AXI_CTRL    = 0x0
AXI_STATUS  = 0x4
AXI_RESULT  = 0x8
AXI_ADDR    = 0xC

MEAN, STD = 0.1307, 0.3081
FIXED_INPUT_SCALE = 0.02221643
import os as _os_env
IMG_INDEX = int(_os_env.environ.get("TEST_IMG_INDEX", "0"))

ST_CONV1, ST_POOL1, ST_CONV2, ST_POOL2, ST_FC1, ST_FC2 = 2,3,4,5,6,7
ST_ARGMAX = 8

def quantize_pixel(raw_norm_val):
    q = round(raw_norm_val / FIXED_INPUT_SCALE)
    q = max(-128, min(127, q))
    return q & 0xFF

def load_pinned_image():
    transform = transforms.Compose([
        transforms.ToTensor(),
        transforms.Normalize((MEAN,), (STD,))
    ])
    test_set = torchvision.datasets.MNIST(root='data', train=False, download=True, transform=transform)
    img_t, label = test_set[IMG_INDEX]
    img = img_t.numpy()[0]
    return int(label), img.flatten()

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
    dut.rst.value = 1
    dut.s_awaddr.value = 0; dut.s_awvalid.value = 0
    dut.s_wdata.value = 0; dut.s_wvalid.value = 0
    dut.s_bready.value = 0
    dut.s_araddr.value = 0; dut.s_arvalid.value = 0
    dut.s_rready.value = 0
    for _ in range(8):
        await RisingEdge(dut.clk)
    dut.rst.value = 0
    for _ in range(2):
        await RisingEdge(dut.clk)

@cocotb.test()
async def test_single_image_trace(dut):
    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())
    await reset_dut(dut)

    label, img_norm = load_pinned_image()
    cocotb.log.info(f"Pinned image: raw MNIST test index {IMG_INDEX}, true label={label}")

    # Checksums per layer, bucketed by fsm_state at time of feature_buffer write
    checksums = {ST_CONV1:0, ST_POOL1:0, ST_CONV2:0, ST_POOL2:0, ST_FC1:0, ST_FC2:0}
    fc1_first20 = []
    pool2_writes = {}
    write_counts = {ST_CONV1:0, ST_POOL1:0, ST_CONV2:0, ST_POOL2:0, ST_FC1:0}

    cycle_count = [0]
    last_pool1_write_cycle = [None]
    first_conv2_read_cycle = [None]

    pool1_writes = {}
    conv2_reads = []
    conv2_bank_sel_samples = []
    raw_conv2_trace = []
    conv1_write_seq = []
    conv1_writes = {}
    fc1_writes = {}
    fc1_n0_tap_trace = []
    fc1_rtl_raw_acc = {}
    conv2_writes = {}
    conv1_raw_addr_trace = []
    img_rd_addr_trace = []
    preload_trace = []
    preload_trace_135 = []
    img_rd_addr_trace_135 = []
    preload_trace_136 = []
    img_rd_addr_trace_136 = []
    act_bank_135_final = [None]
    act_bank_136_final = [None]
    act_bank_187_final = [None]
    wbank_187_final = [None]
    prev_precnt_187 = [-1]
    prev_fcnt_187 = [None]
    wbank_187_snapshots = []
    wbank_187_precnt = [None]
    wbank_187_fcnt = [None]
    wbank_187_fcnt_track = [None]
    wbank_187_fcnt_prev = [None]
    wbank3_boundary_trace = []
    conv1_raw_log = []
    act_bank_dump = [False]
    fc2_dump = [False]
    prev_state_fc2 = [None]
    conv2_raw_log = []
    pool1_read_seq = []
    pool1_group_log = []
    pool1_raw_timing = []
    pixel_cnt_trace = []

    async def monitor():
        while True:
            await RisingEdge(dut.clk)
            cycle_count[0] += 1
            try:
                state = int(dut.fsm_state.value)
                if state == ST_FC1 and int(dut.u_fsm.neuron_cnt.value) == 0:
                    if int(dut.u_fc.mac_valid.value) == 1:
                        rc = int(dut.u_fc.req_cnt.value)
                        w_val = int(dut.u_fc.w_r.value.signed_integer)
                        a_val = int(dut.u_fc.a_r.value.signed_integer)
                        fc1_n0_tap_trace.append((rc, w_val, a_val, w_val * a_val))
                if state == ST_CONV1:
                    pc = int(dut.u_fsm.pixel_cnt.value)
                    if pc in (0, 134) and int(dut.conv_img_rd_en_w.value) == 1:
                        if len(img_rd_addr_trace) < 40:
                            img_rd_addr_trace.append((
                                cycle_count[0], pc,
                                int(dut.u_fsm.img_base_addr.value),
                                int(dut.conv_img_rd_addr_w.value),
                                int(dut.conv_img_rd_data_w.value.signed_integer),
                            ))
                    if pc == 135 and int(dut.conv_img_rd_en_w.value) == 1:
                        if len(img_rd_addr_trace_135) < 40:
                            img_rd_addr_trace_135.append((
                                cycle_count[0], pc,
                                int(dut.u_fsm.img_base_addr.value),
                                int(dut.conv_img_rd_addr_w.value),
                                int(dut.conv_img_rd_data_w.value.signed_integer),
                            ))
                    if pc == 136 and int(dut.conv_img_rd_en_w.value) == 1:
                        if len(img_rd_addr_trace_136) < 40:
                            img_rd_addr_trace_136.append((
                                cycle_count[0], pc,
                                int(dut.u_fsm.img_base_addr.value),
                                int(dut.conv_img_rd_addr_w.value),
                                int(dut.conv_img_rd_data_w.value.signed_integer),
                            ))
                    if pc == 134 and int(dut.u_conv.state.value) == 1:
                        if len(preload_trace) < 30:
                            preload_trace.append((
                                cycle_count[0],
                                int(dut.u_conv.act_cnt.value),
                                int(dut.u_conv.img_rd_en.value),
                                int(dut.u_conv.img_rd_addr.value),
                                int(dut.u_conv.img_rd_data.value.signed_integer),
                                int(dut.u_conv.act_bank[8].value.signed_integer),
                            ))
                    if pc == 135 and int(dut.u_conv.state.value) == 1:
                        if len(preload_trace_135) < 30:
                            preload_trace_135.append((
                                cycle_count[0],
                                int(dut.u_conv.act_cnt.value),
                                int(dut.u_conv.img_rd_en.value),
                                int(dut.u_conv.img_rd_addr.value),
                                int(dut.u_conv.img_rd_data.value.signed_integer),
                                int(dut.u_conv.act_bank[8].value.signed_integer),
                            ))
                        act_bank_135_final[0] = [
                            int(dut.u_conv.act_bank[k].value.signed_integer) for k in range(9)
                        ]
                    if pc == 136 and int(dut.u_conv.state.value) == 1:
                        if len(preload_trace_136) < 30:
                            preload_trace_136.append((
                                cycle_count[0],
                                int(dut.u_conv.act_cnt.value),
                                int(dut.u_conv.img_rd_en.value),
                                int(dut.u_conv.img_rd_addr.value),
                                int(dut.u_conv.img_rd_data.value.signed_integer),
                                int(dut.u_conv.act_bank[8].value.signed_integer),
                            ))
                        act_bank_136_final[0] = [
                            int(dut.u_conv.act_bank[k].value.signed_integer) for k in range(9)
                        ]
                    if pc == 187 and int(dut.u_conv.state.value) == 1:
                        act_bank_187_final[0] = [
                            int(dut.u_conv.act_bank[k].value.signed_integer) for k in range(9)
                        ]
                        if prev_precnt_187[0] == 37:
                            # capture ONE cycle after the pre_cnt==37 commit, avoiding the
                            # same-cycle read-before-write race that produced a false
                            # wbank mismatch earlier
                            snapshot = [
                                [int(dut.u_conv.wbank_0[k].value.signed_integer) for k in range(9)],
                                [int(dut.u_conv.wbank_1[k].value.signed_integer) for k in range(9)],
                                [int(dut.u_conv.wbank_2[k].value.signed_integer) for k in range(9)],
                                [int(dut.u_conv.wbank_3[k].value.signed_integer) for k in range(9)],
                            ]
                            wbank_187_snapshots.append((prev_fcnt_187[0], snapshot))
                        prev_precnt_187[0] = int(dut.u_conv.pre_cnt.value)
                        prev_fcnt_187[0] = int(dut.u_fsm.filter_cnt.value)
                        wbank_187_fcnt[0] = int(dut.u_fsm.filter_cnt.value)
                    if len(wbank3_boundary_trace) < 20 and 33 <= int(dut.u_conv.pre_cnt.value) <= 37:
                        wbank3_boundary_trace.append((
                            cycle_count[0],
                            int(dut.u_conv.pre_cnt.value),
                            int(dut.u_conv.rom_addr.value),
                            int(dut.u_conv.rom_data.value.signed_integer),
                            int(dut.u_conv.wbank_3[8].value.signed_integer),
                        ))
                if prev_state_fc2[0] == ST_ARGMAX and state == ST_ARGMAX and not fc2_dump[0]:
                    fc2_dump[0] = True
                    scores = [int(dut.u_fsm.fc2_buf[k].value.signed_integer) for k in range(10)]
                    cocotb.log.info(f"FC2 raw scores (pre-argmax, index=digit): {scores}")
                    cocotb.log.info(f"  argmax(scores) = {scores.index(max(scores))}  (true label for this run = {label})")
                prev_state_fc2[0] = state
                if state == ST_CONV1 and int(dut.u_fsm.conv_start.value) == 1:
                    pixel_cnt_trace.append((cycle_count[0], int(dut.u_fsm.pixel_cnt.value), int(dut.u_fsm.filter_cnt.value)))
                if state == ST_CONV1 and int(dut.u_fsm.sub.value) == 3 and len(conv1_raw_addr_trace) < 20:
                    conv1_raw_addr_trace.append((
                        cycle_count[0],
                        int(dut.u_fsm.sub.value),
                        int(dut.act_wr_en_w.value),
                        int(dut.u_fsm.act_wr_addr.value),
                        int(dut.u_fsm.wr4_cnt.value),
                    ))
                if int(dut.fb_wr_en.value) == 1:
                    data  = int(dut.fb_wr_data.value)
                    addr  = int(dut.fb_wr_addr.value)
                    bank  = int(dut.fb_wr_bank.value)
                    if state in checksums:
                        checksums[state] += data
                        write_counts[state] += 1
                        if state == ST_FC1:
                            fc1_first20.append((addr, data))
                            fc1_writes[addr] = data  # FIX: full capture, not just first 20
                            fc1_rtl_raw_acc[addr] = int(dut.fc_out_acc_w.value.signed_integer)  # DEBUG
                        if state == ST_POOL1:
                            last_pool1_write_cycle[0] = cycle_count[0]
                            pool1_writes[addr] = (data, bank)
                        if state == ST_POOL2:
                            pool2_writes[addr] = data
                        if state == ST_CONV1:
                            conv1_writes[addr] = data
                            if len(conv1_write_seq) < 100:
                                conv1_write_seq.append((addr, data))
                        if state == ST_CONV2:
                            conv2_writes[addr] = data
                        if state == ST_CONV1 and 1072 <= addr <= 1079 and not act_bank_dump[0]:
                            act_bank_dump[0] = True
                            taps = [int(dut.u_conv.act_bank[i].value.signed_integer) for i in range(9)]
                            cocotb.log.info(f"act_bank at addr=1072 write commit: {taps}")
                        if state == ST_CONV1 and (len(conv1_raw_log) < 8 or 1072 <= addr <= 1079 or 1496 <= addr <= 1503):
                            raws = (
                                int(dut.conv_out_0_w.value.signed_integer),
                                int(dut.conv_out_1_w.value.signed_integer),
                                int(dut.conv_out_2_w.value.signed_integer),
                                int(dut.conv_out_3_w.value.signed_integer),
                            )
                            conv1_raw_log.append((addr, data, raws))
                        if state == ST_CONV2 and len(conv2_raw_log) < 8:
                            raws2 = (
                                int(dut.conv_out_0_w.value.signed_integer),
                                int(dut.conv_out_1_w.value.signed_integer),
                                int(dut.conv_out_2_w.value.signed_integer),
                                int(dut.conv_out_3_w.value.signed_integer),
                            )
                            conv2_raw_log.append((addr, data, raws2))
                if state == ST_POOL1 and int(dut.act_rd_en_w.value) == 1:
                    if len(pool1_read_seq) < 100:
                        pool1_read_seq.append(int(dut.act_rd_addr_w.value))
                    if int(dut.pool_valid_in_w.value) == 1 and len(pool1_group_log) < 16:
                        addr = int(dut.act_rd_addr_w.value)
                        feed = int(dut.mp_feed_cnt.value)
                        pool1_group_log.append((feed, addr, addr % 8, addr // 8))
                if state == ST_POOL1 and 1 <= int(dut.u_fsm.pool_row_out.value) <= 3:
                    pool1_raw_timing.append((
                        cycle_count[0],
                        int(dut.act_rd_en_w.value),
                        int(dut.act_rd_addr_w.value),
                        int(dut.act_rd_data_w.value),
                        int(dut.pool_valid_in_w.value),
                    ))
                if state == ST_CONV2:
                    if first_conv2_read_cycle[0] is None and int(dut.conv_img_rd_en_w.value) == 1:
                        first_conv2_read_cycle[0] = cycle_count[0]
                    # FULL uncapped capture: every cycle's en/addr/data during CONV2
                    raw_conv2_trace.append((
                        cycle_count[0],
                        int(dut.conv_img_rd_en_w.value),
                        int(dut.conv_img_rd_addr_w.value),
                        int(dut.conv_img_rd_data_w.value),
                    ))
            except Exception:
                pass

    # === POOL1 LIVE SNAPSHOT ===
    # A post-simulation backdoor read of bank1 cannot see POOL1 output: by then
    # ST_POOL2 has overwritten bank1[0..399] with its own 5*5*16=400 values
    # (fsm_controller.v ST_POOL2/SUB_START sets act_wr_bank<=1). That produced a
    # spurious 308/1352 "mismatch" -- 400 overwritten addresses minus 92 that
    # coincidentally agreed -- while POOL1 hardware was in fact correct.
    #
    # This coroutine copies all 1352 values at the ST_POOL1 -> ST_CONV2 handoff,
    # after the last POOL1 write has committed and before ST_POOL2 runs. It is a
    # separate task rather than a branch inside monitor() on purpose: monitor()
    # wraps its whole body in `except Exception: pass`, so a failing hierarchy
    # access there would be silent. Here a failure leaves pool1_live short and
    # the length assert below fails loudly.
    pool1_live = {}

    async def pool1_snapshot():
        prev = None
        while True:
            await RisingEdge(dut.clk)
            try:
                st = int(dut.u_fsm.state.value)
            except Exception:
                prev = None
                continue
            if prev == ST_POOL1 and st == ST_CONV2:
                for _ch in range(8):
                    for _pr in range(13):
                        for _pc in range(13):
                            _a = _ch*169 + _pr*13 + _pc
                            pool1_live[(_ch, _pr, _pc)] = int(
                                dut.u_feat_buf.g_sram[6 + (_a >> 10)]
                                   .u_sram.mem[_a & 0x3FF].value.signed_integer)
                cocotb.log.info(
                    f"POOL1 LIVE SNAPSHOT: {len(pool1_live)}/1352 values captured "
                    f"at ST_POOL1->ST_CONV2")
                return
            prev = st

    snap = cocotb.start_soon(pool1_snapshot())

    mon = cocotb.start_soon(monitor())

    for i, px_norm in enumerate(img_norm):
        await axi_write(dut, AXI_ADDR, i)
        await axi_write(dut, AXI_RESULT, quantize_pixel(float(px_norm)))

    await axi_write(dut, AXI_CTRL, 1)

    result = None
    for cycle in range(500000):
        await RisingEdge(dut.clk)
        status = await axi_read(dut, AXI_STATUS)
        if status & 0x1:
            result = (await axi_read(dut, AXI_RESULT)) & 0xF
            break
    assert result is not None, "TIMEOUT — status_done never asserted"

    fc2_raw = []
    for i in range(10):
        v = int(dut.u_fsm.fc2_buf[i].value.signed_integer)
        fc2_raw.append(v)

    cocotb.log.info("=== RTL TRACE RESULTS ===")
    cocotb.log.info(f"CONV1 checksum : {checksums[ST_CONV1]}   (writes={write_counts[ST_CONV1]}, expect 5408)")
    cocotb.log.info(f"POOL1 checksum : {checksums[ST_POOL1]}   (writes={write_counts[ST_POOL1]}, expect 1352)")
    pass
    cocotb.log.info(f"CONV2 checksum : {checksums[ST_CONV2]}   (writes={write_counts[ST_CONV2]}, expect 1936)")
    cocotb.log.info(f"POOL2 checksum : {checksums[ST_POOL2]}   (writes={write_counts[ST_POOL2]}, expect 400)")
    cocotb.log.info(f"FC1   checksum : {checksums[ST_FC1]}   (writes={write_counts[ST_FC1]}, expect 128)")
    cocotb.log.info(f"FC1 first 20 (addr,data): {sorted(fc1_first20)}")
    cocotb.log.info(f"FC2 raw (10 values): {fc2_raw}")

    import json as _json_fc
    fc1_rtl_full = {addr: data for addr, data in fc1_first20}
    with open(f"fc1_rtl_full_img{IMG_INDEX}.json", "w") as _f:
        _json_fc.dump(fc1_rtl_full, _f)
    cocotb.log.info(f"Wrote fc1_rtl_full_img{IMG_INDEX}.json: {len(fc1_rtl_full)} entries")

    fc2_rtl_full = {i: v for i, v in enumerate(fc2_raw)}
    with open(f"fc2_rtl_full_img{IMG_INDEX}.json", "w") as _f:
        _json_fc.dump(fc2_rtl_full, _f)
    cocotb.log.info(f"Wrote fc2_rtl_full_img{IMG_INDEX}.json: {len(fc2_rtl_full)} entries")

    with open(f"pool2_rtl_full_img{IMG_INDEX}.json", "w") as _f:
        _json_fc.dump(pool2_writes, _f)
    cocotb.log.info(f"Wrote pool2_rtl_full_img{IMG_INDEX}.json: {len(pool2_writes)} entries")
    cocotb.log.info(f"RTL predicted class: {result}   true label: {label}")
    cocotb.log.info(f"Last POOL1 write cycle : {last_pool1_write_cycle[0]}")
    cocotb.log.info(f"First CONV2 read cycle : {first_conv2_read_cycle[0]}")
    if last_pool1_write_cycle[0] is not None and first_conv2_read_cycle[0] is not None:
        gap = first_conv2_read_cycle[0] - last_pool1_write_cycle[0]
        cocotb.log.info(f"Gap (read - write)     : {gap} cycles  ({'RACE/OVERLAP' if gap <= 1 else 'clean separation'})")
    # CYCLE-INDEXED pairing (not position-indexed): feature_buffer.v does
    # rd_data <= bank[rd_addr] on posedge clk when rd_en -- so addr at cycle T
    # (en=1) must produce data at cycle T+1, by ACTUAL cycle number, regardless
    # of whether addr repeats or changes on adjacent cycles.
    by_cycle = {row[0]: row for row in raw_conv2_trace}  # cycle -> (cycle,en,addr,data)

    pairs = []
    for cyc, en, addr, data in raw_conv2_trace:
        if en == 1:
            next_row = by_cycle.get(cyc + 1)
            if next_row is not None:
                pairs.append((addr, next_row[3]))

    seen_addrs = set()
    mismatches = []
    matched = 0
    for (a, d) in pairs:
        if a in seen_addrs:
            continue
        seen_addrs.add(a)
        expected = pool1_writes.get(a, (None,))[0]
        if expected == d:
            matched += 1
        else:
            mismatches.append((a, expected, d))

    cocotb.log.info(f"CYCLE-INDEXED pairing: {matched}/{len(seen_addrs)} unique addresses matched")
    cocotb.log.info(f"Total mismatches: {len(mismatches)}")
    if mismatches:
        cocotb.log.info(f"First 20 mismatches (addr, pool1_wrote, conv2_read): {mismatches[:20]}")
        addrs_mismatch = sorted(a for (a,e,d) in mismatches)
        cocotb.log.info(f"Mismatch address range: min={min(addrs_mismatch)} max={max(addrs_mismatch)}")
    else:
        cocotb.log.info("ALL ADDRESSES MATCH -- read/write path is correct")

    _conv2_addr_full = [row[2] for row in raw_conv2_trace]
    _conv2_data_full = [row[3] for row in raw_conv2_trace]
    _conv2_en_full   = [row[1] for row in raw_conv2_trace]
    cocotb.log.info(f"CONV2 raw ADDR full sequence ({len(_conv2_addr_full)} samples, en included): {_conv2_addr_full}")
    cocotb.log.info(f"CONV2 raw DATA full sequence ({len(_conv2_data_full)} samples, en included): {_conv2_data_full}")
    cocotb.log.info(f"CONV2 raw EN   full sequence ({len(_conv2_en_full)} samples): {_conv2_en_full}")
    cocotb.log.info(f"CONV2 unique ADDR count (all cycles): {len(set(_conv2_addr_full))}")
    cocotb.log.info(f"CONV2 unique DATA count (all cycles): {len(set(_conv2_data_full))}")
    _conv2_addr_read_only = [a for a,e in zip(_conv2_addr_full, _conv2_en_full) if e == 1]
    _conv2_data_read_only = [d for d,e in zip(_conv2_data_full, _conv2_en_full) if e == 1]
    cocotb.log.info(f"CONV2 ADDR sequence where en=1 only ({len(_conv2_addr_read_only)} samples): {_conv2_addr_read_only}")
    cocotb.log.info(f"CONV2 DATA sequence where en=1 only ({len(_conv2_data_read_only)} samples): {_conv2_data_read_only}")
    cocotb.log.info("CONV1 RAW addr trace (cycle, sub, act_wr_en, act_wr_addr):")
    for row in conv1_raw_addr_trace:
        cocotb.log.info(f"  {row}")
    cocotb.log.info("pixel_cnt_trace near pixel 134 (cycle, pixel_cnt, filter_cnt), pixel_cnt in [125,140]:")
    for row in pixel_cnt_trace:
        if 125 <= row[1] <= 140:
            cocotb.log.info(f"  {row}")
    import json as _json
    _pool1_dump = {str(k): v[0] for k, v in pool1_writes.items()}
    with open(f"pool1_rtl_full_img{IMG_INDEX}.json", "w") as _f:
        _json.dump(_pool1_dump, _f)
    cocotb.log.info(f"Wrote pool1_rtl_full_img{IMG_INDEX}.json: {len(_pool1_dump)} entries")
    import json as _json2
    with open(f"conv1_rtl_full_img{IMG_INDEX}.json", "w") as _f2:
        _json2.dump({str(k): v for k, v in conv1_writes.items()}, _f2)
    cocotb.log.info(f"Wrote conv1_rtl_full_img{IMG_INDEX}.json: {len(conv1_writes)} entries")
    cocotb.log.info("img_rd_addr trace at pixel 0 and pixel 134 (cycle, pixel_cnt, img_base_addr, img_rd_addr):")
    for row in img_rd_addr_trace:
        cocotb.log.info(f"  {row}")
    cocotb.log.info("PRELOAD trace pixel 134 (cycle, act_cnt, img_rd_en, img_rd_addr, img_rd_data, act_bank[8]):")
    for row in preload_trace:
        cocotb.log.info(f"  {row}")
    cocotb.log.info("img_rd_addr trace at pixel 135 (cycle, pixel_cnt, img_base_addr, img_rd_addr, img_rd_data):")
    for row in img_rd_addr_trace_135:
        cocotb.log.info(f"  {row}")
    cocotb.log.info("PRELOAD trace pixel 135 (cycle, act_cnt, img_rd_en, img_rd_addr, img_rd_data, act_bank[8]):")
    for row in preload_trace_135:
        cocotb.log.info(f"  {row}")
    cocotb.log.info("img_rd_addr trace at pixel 136 (cycle, pixel_cnt, img_base_addr, img_rd_addr, img_rd_data):")
    for row in img_rd_addr_trace_136:
        cocotb.log.info(f"  {row}")
    cocotb.log.info("PRELOAD trace pixel 136 (cycle, act_cnt, img_rd_en, img_rd_addr, img_rd_data, act_bank[8]):")
    for row in preload_trace_136:
        cocotb.log.info(f"  {row}")
    cocotb.log.info(f"CONV1 write sequence (addr) first 100: {[a for a,d in conv1_write_seq]}")
    cocotb.log.info("CONV1 raw+quantized log (addr, requant_out, [raw_acc x4 conv outputs]):")
    for row in conv1_raw_log:
        cocotb.log.info(f"  {row}")
    cocotb.log.info("POOL1 raw timing (cycle, act_rd_en, act_rd_addr, act_rd_data, pool_valid_in):")
    for row in pool1_raw_timing:
        cocotb.log.info(f"  {row}")
    check_addrs = [ch*169 for ch in range(8)]
    cocotb.log.info(f"POOL1 pix(0,0) all 8 channels (addr=ch*169): {[pool1_writes.get(a) for a in check_addrs]}")
    cocotb.log.info("CONV2 raw+quantized log (addr, requant_out, [raw_acc x4 conv outputs]):")
    for row in conv2_raw_log:
        cocotb.log.info(f"  {row}")
    cocotb.log.info(f"POOL1 read sequence (addr) first 100 : {pool1_read_seq}")
    cocotb.log.info("POOL1 group log (mp_feed_cnt, addr, channel=addr%8, pixel=addr//8):")
    for row in pool1_group_log:
        cocotb.log.info(f"  {row}")

    cocotb.log.info("=== TARGETED CHECK: CONV1 pixel 135 (row 5, col 5, channel 0) tap-by-tap ===")
    PLANE_W = 28
    base_addr = 5 * PLANE_W + 5  # = 145, matches observed img_base_addr trace
    tap_offsets = [0, 1, 2, PLANE_W, PLANE_W + 1, PLANE_W + 2, 2 * PLANE_W, 2 * PLANE_W + 1, 2 * PLANE_W + 2]
    golden_taps = [quantize_pixel(float(img_norm[base_addr + off])) for off in tap_offsets]
    # quantize_pixel returns an unsigned 0-255 field (& 0xFF); reinterpret as signed 8-bit
    # to match img_rd_data / act_bank, which are declared `signed [7:0]`.
    golden_taps_signed = [v - 256 if v >= 128 else v for v in golden_taps]
    rtl_taps = act_bank_135_final[0]
    cocotb.log.info(f"Golden addrs (base+offset): {[base_addr+off for off in tap_offsets]}")
    cocotb.log.info(f"Golden taps (signed8)     : {golden_taps_signed}")
    cocotb.log.info(f"RTL act_bank[0..8]        : {rtl_taps}")
    if rtl_taps is None:
        cocotb.log.info("RESULT: NO DATA -- act_bank_135_final was never captured (pixel 135 PRELOAD never observed)")
    else:
        for idx in range(9):
            g = golden_taps_signed[idx]
            r = rtl_taps[idx]
            status = "MATCH" if g == r else "MISMATCH"
            cocotb.log.info(f"  tap {idx} (addr={base_addr+tap_offsets[idx]}): golden={g} rtl={r} -> {status}")

    cocotb.log.info("=== TARGETED CHECK: CONV1 pixel 136 (row 5, col 6, channel 0) tap-by-tap ===")
    base_addr_136 = 5 * PLANE_W + 6  # = 146
    golden_taps_136 = [quantize_pixel(float(img_norm[base_addr_136 + off])) for off in tap_offsets]
    golden_taps_136_signed = [v - 256 if v >= 128 else v for v in golden_taps_136]
    rtl_taps_136 = act_bank_136_final[0]
    cocotb.log.info(f"Golden addrs (base+offset): {[base_addr_136+off for off in tap_offsets]}")
    cocotb.log.info(f"Golden taps (signed8)     : {golden_taps_136_signed}")
    cocotb.log.info(f"RTL act_bank[0..8]        : {rtl_taps_136}")
    if rtl_taps_136 is None:
        cocotb.log.info("RESULT: NO DATA -- act_bank_136_final was never captured")
    else:
        for idx in range(9):
            g = golden_taps_136_signed[idx]
            r = rtl_taps_136[idx]
            status = "MATCH" if g == r else "MISMATCH"
            cocotb.log.info(f"  tap {idx} (addr={base_addr_136+tap_offsets[idx]}): golden={g} rtl={r} -> {status}")

    cocotb.log.info("=== TARGETED CHECK: CONV1 pixel 187 (row 7, col 5, filter 2) tap-by-tap ===")
    base_addr_187 = 7 * PLANE_W + 5  # = 201
    golden_taps_187 = [quantize_pixel(float(img_norm[base_addr_187 + off])) for off in tap_offsets]
    golden_taps_187_signed = [v - 256 if v >= 128 else v for v in golden_taps_187]
    rtl_taps_187 = act_bank_187_final[0]
    cocotb.log.info(f"Golden addrs (base+offset): {[base_addr_187+off for off in tap_offsets]}")
    cocotb.log.info(f"Golden taps (signed8)     : {golden_taps_187_signed}")
    cocotb.log.info(f"RTL act_bank[0..8]        : {rtl_taps_187}")
    if rtl_taps_187 is None:
        cocotb.log.info("RESULT: NO DATA -- act_bank_187_final was never captured")
    else:
        for idx in range(9):
            g = golden_taps_187_signed[idx]
            r = rtl_taps_187[idx]
            status = "MATCH" if g == r else "MISMATCH"
            cocotb.log.info(f"  tap {idx} (addr={base_addr_187+tap_offsets[idx]}): golden={g} rtl={r} -> {status}")

    biases = [int(dut.u_bias_rom.mem[f].value.signed_integer) for f in range(8)]
    weights = [[int(dut.u_weight_rom.rom[f*9 + t].value.signed_integer) for t in range(9)] for f in range(8)]
    cocotb.log.info(f"pre_cnt at wbank_187 capture: {wbank_187_precnt[0]} (must be 37 for fully-loaded banks)")
    cocotb.log.info(f"filter_cnt at wbank_187 capture: {wbank_187_fcnt[0]} (0=filters0-3, 4=filters4-7)")
    cocotb.log.info("wbank_3 boundary trace (cycle, pre_cnt, rom_addr, rom_data, wbank_3[8]):")
    for row in wbank3_boundary_trace:
        cocotb.log.info(f"  {row}")
    cocotb.log.info(f"wbank_187_snapshots captured: {len(wbank_187_snapshots)}")
    for fbase, snap in wbank_187_snapshots:
        cocotb.log.info(f"  --- snapshot for filter_cnt={fbase} (filters {fbase}-{fbase+3}) ---")
        for bank_idx in range(4):
            rtl_w = snap[bank_idx]
            gold_w = weights[fbase + bank_idx]
            status = "MATCH" if rtl_w == gold_w else "MISMATCH"
            cocotb.log.info(f"    wbank_{bank_idx} (filter {fbase+bank_idx}): golden={gold_w} rtl={rtl_w} -> {status}")

    cocotb.log.info("=== MAC ARITHMETIC CHECK: filter 2, pixels 0 (known-good) and 187 (mismatch) ===")
    for check_pix, check_row, check_col in [(0, 0, 0), (187, 7, 5)]:
        wb = check_row * PLANE_W + check_col
        tg = [quantize_pixel(float(img_norm[wb + off])) for off in tap_offsets]
        tgs = [v - 256 if v >= 128 else v for v in tg]
        dotp = sum(weights[2][t] * tgs[t] for t in range(9))
        addr_chk = check_pix * 8 + 2
        rtl_val = conv1_writes.get(addr_chk)
        cocotb.log.info(f"  pixel={check_pix} addr={addr_chk}: dot_product(no bias)={dotp} bias[2]={biases[2]} "
                         f"implied_raw_acc={dotp+biases[2]} rtl_requant_out={rtl_val}")

    cocotb.log.info("=== FULL CONV1-vs-GOLDEN SWEEP: all 676 output pixels x 8 filters (5408 addrs) ===")
    OUT_W = 26  # 28 - 3 + 1, valid 3x3 conv
    biases = [int(dut.u_bias_rom.mem[f].value.signed_integer) for f in range(8)]
    weights = [[int(dut.u_weight_rom.rom[f*9 + t].value.signed_integer) for t in range(9)] for f in range(8)]
    MULT_CONV1 = 27743
    def golden_requant(raw_acc):
        scaled = (raw_acc * MULT_CONV1) >> 23  # arithmetic (floor) shift, matches Verilog >>>
        if scaled <= 0:
            return 0
        elif scaled > 127:
            return 127
        return scaled

    full_mismatches = []
    golden_conv1_full = {}
    checked = 0
    for out_row in range(OUT_W):
        for out_col in range(OUT_W):
            pix = out_row * OUT_W + out_col
            win_base = out_row * PLANE_W + out_col
            taps_g = [quantize_pixel(float(img_norm[win_base + off])) for off in tap_offsets]
            taps_g_signed = [v - 256 if v >= 128 else v for v in taps_g]
            for f in range(8):
                raw_acc = biases[f] + sum(weights[f][t] * taps_g_signed[t] for t in range(9))
                golden_val = golden_requant(raw_acc)
                golden_conv1_full[(out_row, out_col, f)] = golden_val
                addr = pix * 8 + f
                rtl_val = conv1_writes.get(addr)
                checked += 1
                if rtl_val != golden_val:
                    full_mismatches.append((addr, pix, out_row, out_col, f, golden_val, rtl_val))

    cocotb.log.info(f"FULL SWEEP RESULT: {len(full_mismatches)}/{checked} mismatches")
    if full_mismatches:
        cocotb.log.info(f"First 20 mismatches (addr, pixel, row, col, filter, golden, rtl): {full_mismatches[:20]}")
        first = full_mismatches[0]
        cocotb.log.info(f"FIRST mismatch: addr={first[0]} pixel={first[1]} (row={first[2]},col={first[3]}) filter={first[4]} golden={first[5]} rtl={first[6]}")
    # 0B: this sweep must be able to FAIL, not just log. The count guard matters
    # as much as the mismatch guard -- if the monitor captured nothing, `checked`
    # is 0 and `full_mismatches` is empty, so asserting on mismatches alone would
    # pass vacuously.
    assert checked == 26 * 26 * 8, (
        f"CONV1 sweep checked {checked} addresses, expected {26*26*8}")
    assert not full_mismatches, (
        f"CONV1: {len(full_mismatches)}/{checked} addresses mismatch golden. "
        f"First: {full_mismatches[0]}")

    # === FULL CONV2-vs-GOLDEN SWEEP: 121 output pixels x 16 filters (1936 addrs) ===
    cocotb.log.info("=== FULL CONV2-vs-GOLDEN SWEEP: all 121 output pixels x 16 filters (1936 addrs) ===")

    # Golden POOL1: 2x2 max-pool per channel over the already-verified golden
    # CONV1 output (golden_conv1_full, captured in the CONV1 sweep loop above).
    # RTL POOL1 address layout is ch*169 + prow*13 + pcol (confirmed by the
    # "POOL1 pix(0,0) all 8 channels (addr=ch*169)" trace).
    POOL1_W = 13
    golden_pool1 = {}
    for ch in range(8):
        for prow in range(POOL1_W):
            for pcol in range(POOL1_W):
                block = [
                    golden_conv1_full[(2*prow,   2*pcol,   ch)],
                    golden_conv1_full[(2*prow,   2*pcol+1, ch)],
                    golden_conv1_full[(2*prow+1, 2*pcol,   ch)],
                    golden_conv1_full[(2*prow+1, 2*pcol+1, ch)],
                ]
                golden_pool1[(ch, prow, pcol)] = max(block)

    # === DEFINITIVE: hardware POOL1 vs golden POOL1 (from the live snapshot) ===
    assert len(pool1_live) == 1352, (
        f"POOL1 live snapshot holds {len(pool1_live)}/1352 values -- the "
        f"ST_POOL1->ST_CONV2 transition was never observed, or the bank1 "
        f"hierarchy read failed partway. Comparison below would be vacuous.")
    pool1_mismatches = []
    for ch in range(8):
        for prow in range(13):
            for pcol in range(13):
                a = ch*169 + prow*13 + pcol
                hw = pool1_live[(ch, prow, pcol)]
                gd = golden_pool1[(ch, prow, pcol)]
                if hw != gd:
                    pool1_mismatches.append((a, ch, prow, pcol, gd, hw))
    cocotb.log.info(f"POOL1 HW-vs-GOLDEN (live): {len(pool1_mismatches)}/1352 mismatches")
    if pool1_mismatches:
        cocotb.log.info(f"POOL1 first 20: {pool1_mismatches[:20]}")
    assert not pool1_mismatches, (
        f"POOL1: {len(pool1_mismatches)}/1352 addresses mismatch golden. "
        f"First: {pool1_mismatches[0]}")

    # CONV2 weights/bias, per fsm_controller.v: filter f base = 72 + f*72
    # (72 = 8 conv1 filters * 9 taps), 72 entries per filter (8 channels * 9
    # taps, channel-major: chan*9 + tap). Bias ROM offset = 8 + f.
    biases2  = [int(dut.u_bias_rom.mem[8 + f].value.signed_integer) for f in range(16)]
    weights2 = [[int(dut.u_weight_rom.rom[72 + f*72 + t].value.signed_integer) for t in range(72)] for f in range(16)]

    MULT_CONV2 = 25890
    def golden_requant2(raw_acc):
        scaled = (raw_acc * MULT_CONV2) >> 23  # arithmetic (floor) shift, matches Verilog >>>
        if scaled <= 0:
            return 0
        elif scaled > 127:
            return 127
        return scaled

    OUT_W2 = 11
    conv2_mismatches = []
    checked2 = 0
    golden_conv2_full = {}
    for out_row in range(OUT_W2):
        for out_col in range(OUT_W2):
            pix = out_row * OUT_W2 + out_col
            for f in range(16):
                raw_acc = biases2[f]
                for ch in range(8):
                    for tr in range(3):
                        for tc in range(3):
                            act = golden_pool1[(ch, out_row + tr, out_col + tc)]
                            w   = weights2[f][ch*9 + tr*3 + tc]
                            raw_acc += w * act
                if pix == 0 and f == 3:
                    cocotb.log.info(f"GOLDEN_RAW pix=0 f=3 raw_acc={raw_acc}")
                golden_val = golden_requant2(raw_acc)
                golden_conv2_full[(out_row, out_col, f)] = golden_val
                addr = pix * 16 + f
                rtl_val = conv2_writes.get(addr)
                checked2 += 1
                if rtl_val != golden_val:
                    conv2_mismatches.append((addr, pix, out_row, out_col, f, golden_val, rtl_val))

    cocotb.log.info(f"CONV2 FULL SWEEP RESULT: {len(conv2_mismatches)}/{checked2} mismatches")
    if conv2_mismatches:
        cocotb.log.info(f"CONV2 First 20 mismatches (addr, pixel, row, col, filter, golden, rtl): {conv2_mismatches}")
        first2 = conv2_mismatches[0]
        cocotb.log.info(f"CONV2 FIRST mismatch: addr={first2[0]} pixel={first2[1]} (row={first2[2]},col={first2[3]}) filter={first2[4]} golden={first2[5]} rtl={first2[6]}")
    else:
        cocotb.log.info("ALL 1936 CONV2 ADDRESSES MATCH GOLDEN")

    # 0B: assert, don't just log. See the CONV1 note on why the count is checked.
    assert checked2 == 11 * 11 * 16, (
        f"CONV2 sweep checked {checked2} addresses, expected {11*11*16}")
    assert not conv2_mismatches, (
        f"CONV2: {len(conv2_mismatches)}/{checked2} addresses mismatch golden. "
        f"First: {conv2_mismatches[0]}")

    # ==========================================================
    # FC1 FULL SWEEP: 32 neurons x 400 inputs each
    # bias_addr = 24 + neuron_cnt (confirmed fsm_controller.v ST_FC1)
    # Uses fc1_writes (full capture) not fc1_first20 (partial, 20/32 only)
    # ==========================================================
    cocotb.log.info("=== FC1 FULL SWEEP: 32 neurons x 400 inputs ===")

    POOL2_W = 5
    golden_pool2 = {}
    for ch in range(16):
        for prow in range(POOL2_W):
            for pcol in range(POOL2_W):
                block = [
                    golden_conv2_full[(2*prow,   2*pcol,   ch)],
                    golden_conv2_full[(2*prow,   2*pcol+1, ch)],
                    golden_conv2_full[(2*prow+1, 2*pcol,   ch)],
                    golden_conv2_full[(2*prow+1, 2*pcol+1, ch)],
                ]
                golden_pool2[(ch, prow, pcol)] = max(block)

    # FIX: pool_out_cnt increments col fastest, then row, then channel
    # (confirmed from fsm_controller.v ST_POOL2 increment order + top-level
    # pool_wr_addr_reg <= pool_out_cnt, a plain contiguous counter) --
    # channel-major, NOT channel-interleaved like conv2_writes' addressing.
    fc1_input_flat = [0] * 400
    for ch in range(16):
        for prow in range(POOL2_W):
            for pcol in range(POOL2_W):
                addr = ch * (POOL2_W * POOL2_W) + prow * POOL2_W + pcol
                fc1_input_flat[addr] = golden_pool2[(ch, prow, pcol)]

    # DEBUG: diff golden fc1_input_flat against real RTL pool2_writes directly
    pool2_input_mismatches = []
    for addr in range(400):
        golden_v = fc1_input_flat[addr]
        rtl_v = pool2_writes.get(addr)
        if rtl_v != golden_v:
            pool2_input_mismatches.append((addr, golden_v, rtl_v))
    cocotb.log.info(f"POOL2->FC1 INPUT DIFF: {len(pool2_input_mismatches)}/400 addresses mismatch")
    if pool2_input_mismatches:
        cocotb.log.info(f"First 20 pool2 input mismatches (addr, golden, rtl): {pool2_input_mismatches[:20]}")

    # 0B: assert. A missing address reads back as None from pool2_writes.get()
    # and is already counted as a mismatch, so this guard has teeth on its own.
    assert not pool2_input_mismatches, (
        f"POOL2->FC1: {len(pool2_input_mismatches)}/400 addresses mismatch golden. "
        f"First: {pool2_input_mismatches[0]}")

    biases_fc1  = [int(dut.u_bias_rom.mem[24 + n].value.signed_integer) for n in range(32)]
    weights_fc1 = [[int(dut.u_weight_rom.rom[1224 + n*400 + i].value.signed_integer) for i in range(400)] for n in range(32)]
    MULT_FC1 = 11882
    def golden_requant_fc1(raw_acc):
        scaled = (raw_acc * MULT_FC1) >> 23
        if scaled <= 0:
            return 0
        elif scaled > 127:
            return 127
        return scaled

    golden_fc1_full = {}
    fc1_mismatches = []
    fc1_missing = []
    fc1_raw_acc_debug = {}
    for n in range(32):
        raw_acc = biases_fc1[n]
        for i in range(400):
            raw_acc += weights_fc1[n][i] * fc1_input_flat[i]
        golden_val = golden_requant_fc1(raw_acc)
        golden_fc1_full[n] = golden_val
        fc1_raw_acc_debug[n] = raw_acc  # DEBUG: isolate accumulation vs requant
        rtl_val = fc1_writes.get(n)
        if rtl_val is None:
            fc1_missing.append(n)
        elif rtl_val != golden_val:
            fc1_mismatches.append((n, golden_val, rtl_val))

    for n_dbg, g_dbg, r_dbg in fc1_mismatches:
        rtl_raw = fc1_rtl_raw_acc.get(n_dbg)
        gold_raw = fc1_raw_acc_debug.get(n_dbg)
        cocotb.log.info(f"FC1 DEBUG neuron={n_dbg}: golden_raw_acc={gold_raw} rtl_raw_acc={rtl_raw} golden_requant={g_dbg} rtl_requant={r_dbg}")

    # DEEP TRACE: neuron 0 specifically, tap-by-tap comparison of what
    # fc_layer.v actually multiplied vs what golden expects, to find the
    # exact wrong/skipped/duplicated tap causing the raw_acc discrepancy.
    if 0 in [m[0] for m in fc1_mismatches]:
        cocotb.log.info("=== FC1 NEURON 0 DEEP TRACE: reconstructing golden tap-by-tap product sum ===")
        n0_products = [weights_fc1[0][i] * fc1_input_flat[i] for i in range(400)]
        n0_running_sum = biases_fc1[0]
        n0_cumulative = []
        for i in range(400):
            n0_running_sum += n0_products[i]
            n0_cumulative.append(n0_running_sum)
        cocotb.log.info(f"Neuron 0 golden final raw_acc (recomputed): {n0_running_sum} (should match {fc1_raw_acc_debug.get(0)})")
        diff = fc1_raw_acc_debug.get(0) - fc1_rtl_raw_acc.get(0)
        cocotb.log.info(f"Neuron 0 golden-vs-RTL raw_acc diff: {diff}")
        # Check if diff exactly matches any single tap's product (dropped tap)
        # or double-counting of any single tap (duplicated tap)
        matches_dropped = [i for i in range(400) if n0_products[i] == diff]
        matches_duplicated = [i for i in range(400) if n0_products[i] == -diff]
        cocotb.log.info(f"Taps whose product exactly equals the diff (candidate DROPPED tap): {matches_dropped}")
        cocotb.log.info(f"Taps whose NEGATIVE product exactly equals the diff (candidate DUPLICATED tap): {matches_duplicated}")
        # Check for a swapped-index pair: if tap i's weight got paired with
        # tap j's activation (or vice versa) instead of its own, the sum
        # changes by (w[i]*a[j] + w[j]*a[i]) - (w[i]*a[i] + w[j]*a[j])
        swap_candidates = []
        w0 = weights_fc1[0]
        a0 = fc1_input_flat
        for i in range(400):
            for j in range(i+1, min(i+5, 400)):  # only check nearby swaps, cheap
                delta = (w0[i]*a0[j] + w0[j]*a0[i]) - (w0[i]*a0[i] + w0[j]*a0[j])
                if delta == diff:
                    swap_candidates.append((i, j))
        cocotb.log.info(f"Candidate nearby index-swap pairs (i,j) matching diff exactly: {swap_candidates}")
        cocotb.log.info(f"=== Neuron 0 captured {len(fc1_n0_tap_trace)} real MAC taps (expect 400) ===")

        # PHASE-CORRECTED comparison. fc_layer.v's RUN state captures on
        # `req_cnt >= 1` while its own comment says index (req_cnt-2), i.e. it
        # begins capturing one cycle early. Trace entry 0 is therefore a STALE
        # bus sample, not tap 0, and trace entry k holds golden tap k-1. Compare
        # on that alignment; the unshifted compare reports ~all 400 as wrong and
        # says nothing.
        stale_rc, stale_w, stale_a, stale_prod = fc1_n0_tap_trace[0]
        cocotb.log.info(f"SPURIOUS TAP 0 (stale bus, not a real tap): req_cnt={stale_rc} "
                        f"w={stale_w} a={stale_a} product={stale_prod}")
        shifted_mismatches = []
        for idx, (rc, w_val, a_val, prod) in enumerate(fc1_n0_tap_trace):
            if idx == 0:
                continue
            g = idx - 1
            if g >= 400:
                break
            if w_val != w0[g] or a_val != a0[g]:
                shifted_mismatches.append((g, rc, w0[g], w_val, a0[g], a_val))
        cocotb.log.info(f"PHASE-CORRECTED tap mismatches (gold_idx, req_cnt, gold_w, rtl_w, gold_a, rtl_a): {shifted_mismatches[:20]}")
        cocotb.log.info(f"PHASE-CORRECTED total tap mismatches: {len(shifted_mismatches)}")

        # Highest golden index the RTL actually captured, and the tap(s) it never did.
        captured_gold_idx = len(fc1_n0_tap_trace) - 1
        dropped = list(range(captured_gold_idx, 400))
        cocotb.log.info(f"Highest golden tap index captured: {captured_gold_idx - 1}; "
                        f"NEVER captured: {dropped}")
        dropped_sum = sum(n0_products[i] for i in dropped)
        for i in dropped:
            cocotb.log.info(f"DROPPED TAP {i}: w={w0[i]} a={a0[i]} product={n0_products[i]}")

        # The whole discrepancy should be: one spurious stale product added,
        # and the dropped tail products never added.
        predicted_rtl = fc1_raw_acc_debug.get(0) + stale_prod - dropped_sum
        cocotb.log.info(f"LOCALISATION: golden={fc1_raw_acc_debug.get(0)} "
                        f"+ stale({stale_prod}) - dropped({dropped_sum}) "
                        f"= predicted_rtl {predicted_rtl}  actual_rtl {fc1_rtl_raw_acc.get(0)}  "
                        f"{'EXACT MATCH' if predicted_rtl == fc1_rtl_raw_acc.get(0) else 'RESIDUAL ' + str(predicted_rtl - fc1_rtl_raw_acc.get(0))}")
    cocotb.log.info(f"FC1 FULL SWEEP RESULT: {len(fc1_mismatches)}/32 mismatches, {len(fc1_missing)}/32 never captured")
    if fc1_missing:
        cocotb.log.info(f"FC1 neurons never captured by RTL write monitor: {fc1_missing}")
    if fc1_mismatches:
        cocotb.log.info(f"FC1 mismatches (neuron, golden, rtl): {fc1_mismatches}")
    if not fc1_mismatches and not fc1_missing:
        cocotb.log.info("ALL 32 FC1 NEURONS MATCH GOLDEN")

    # 0B: assert on BOTH lists. fc1_missing holds neurons the RTL write monitor
    # never captured; those are absent from fc1_mismatches by construction, so
    # asserting on mismatches alone would let a silently-dropped neuron pass.
    assert not fc1_missing, (
        f"FC1: {len(fc1_missing)}/32 neurons never captured by the RTL write "
        f"monitor: {fc1_missing}")
    assert not fc1_mismatches, (
        f"FC1: {len(fc1_mismatches)}/32 neurons mismatch golden: {fc1_mismatches}")

    # ==========================================================
    # FC2 FULL SWEEP: 10 neurons x 32 inputs, NO requant (raw -> argmax)
    # bias_addr = 56 + neuron_cnt (confirmed fsm_controller.v ST_FC2)
    # ==========================================================
    cocotb.log.info("=== FC2 FULL SWEEP: 10 neurons x 32 inputs (raw, no requant) ===")

    biases_fc2  = [int(dut.u_bias_rom.mem[56 + n].value.signed_integer) for n in range(10)]
    weights_fc2 = [[int(dut.u_weight_rom.rom[14024 + n*32 + i].value.signed_integer) for i in range(32)] for n in range(10)]

    fc2_mismatches = []
    for n in range(10):
        raw_acc = biases_fc2[n]
        for i in range(32):
            raw_acc += weights_fc2[n][i] * golden_fc1_full[i]
        rtl_val = fc2_raw[n] if n < len(fc2_raw) else None
        if rtl_val is not None and rtl_val != raw_acc:
            fc2_mismatches.append((n, raw_acc, rtl_val))

    cocotb.log.info(f"FC2 FULL SWEEP RESULT: {len(fc2_mismatches)}/10 mismatches")
    if fc2_mismatches:
        cocotb.log.info(f"FC2 mismatches (neuron, golden, rtl): {fc2_mismatches}")
    else:
        cocotb.log.info("ALL 10 FC2 NEURONS MATCH GOLDEN")

    # 0B: assert -- and the length guard is load-bearing here, not decoration.
    # The sweep above reads `fc2_raw[n] if n < len(fc2_raw) else None` and only
    # records a mismatch when rtl_val is not None. So if the monitor captured
    # fewer than 10 neurons, every uncaptured one is SILENTLY SKIPPED and
    # fc2_mismatches stays empty. Asserting on mismatches alone would pass even
    # if the RTL produced nothing at all.
    assert len(fc2_raw) == 10, (
        f"FC2: monitor captured {len(fc2_raw)}/10 raw accumulator values; "
        f"neurons {list(range(len(fc2_raw), 10))} were never checked")
    assert not fc2_mismatches, (
        f"FC2: {len(fc2_mismatches)}/10 neurons mismatch golden: {fc2_mismatches}")

    mon.kill()
