"""Scoreboard on the RTL of record: every layer tensor (conv1, pool1, conv2, pool2), the FC1
accumulators and requantized outputs, the FC2 logits, the result digit and the weight-stream
count, each compared with the golden model for the images in SB_IMAGES (default 0)."""
import collections
import json
import os
import sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
sys.path.insert(0, ROOT)
sys.path.insert(0, os.path.join(ROOT, 'tb', 'test_pool'))
from common.mnist_input import quantize_pixel, load_mnist
from model.full_golden_model import load_params, predict, fc_layer, conv2d_multi_in, requant_relu_clip, MULT_CONV2
import test_pool as tp
import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge, ReadOnly
import numpy as np

NAME = {2: 'conv1', 3: 'pool1', 4: 'conv2', 5: 'pool2', 6: 'fc1', 7: 'fc2'}


def fc_handle(dut):
    for n in ('u_fc', 'u_fc_layer', 'u_fc1'):
        try:
            return getattr(dut, n)
        except AttributeError:
            pass
    return None


async def monitor(dut, cap):
    fc = fc_handle(dut)
    trail, last_conv, since, since_fc1 = 16, None, 17, 17
    while not cap['stop']:
        await RisingEdge(dut.clk)
        await ReadOnly()
        try:
            s = int(dut.fsm_state.value)
            try:
                b = cap['bins']; b[f'state:{s}'] += 1
                if not cap['prev'] == s:
                    b[f'trans:{cap["prev"]}->{s}'] += 1; cap['prev'] = s
                if int(dut.w_block_w.value) == 1: b['stall:w_block'] += 1
                if int(dut.s_awvalid.value) == 1 and int(dut.s_awready.value) == 1: b[f'axi_w:{int(dut.s_awaddr.value):#x}'] += 1
                if int(dut.s_arvalid.value) == 1 and int(dut.s_arready.value) == 1: b[f'axi_r:{int(dut.s_araddr.value):#x}'] += 1
            except Exception:
                cap['bins']['bin_error'] += 1
            if s in (2, 4):
                last_conv, since = NAME[s], 0
            else:
                since += 1
            since_fc1 = 0 if s == 6 else since_fc1 + 1
            if fc is not None and s in (6, 7) and int(fc.out_valid.value) == 1:
                cap[NAME[s] + '_acc'].append(fc.out_acc.value.signed_integer)
            if int(dut.fb_wr_en.value) == 1:
                a, d = int(dut.fb_wr_addr.value), int(dut.fb_wr_data.value)
                if d == 127: cap['bins'][f'sat127:{NAME.get(s, "other")}'] += 1
                if int(dut.pool_wr_en_r.value) == 1:
                    cap['pool'].append((a, d))
                elif last_conv and since <= trail:
                    cap[last_conv][a] = d
                elif s == 6 or since_fc1 <= trail:
                    cap['fc1_wr'][a] = d
        except Exception:
            pass


def s8(q):
    return q - 256 if q > 127 else q


def compare(got, exp):
    bad = [k for k in exp if not got.get(k) == exp[k]]
    return {'expected': len(exp), 'got': len(got), 'mismatch': len(bad), 'first': [(k, got.get(k), exp[k]) for k in bad[:3]]}


@cocotb.test()
async def test_scoreboard(dut):
    images = [int(x) for x in os.environ.get('SB_IMAGES', '0').split(',')]
    p = load_params()
    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())
    report, failures = {}, 0
    total = collections.Counter()
    for idx in images:
        cap = {'stop': False, 'bins': collections.Counter(), 'prev': -1, 'conv1': {}, 'conv2': {}, 'pool': [], 'fc1_wr': {}, 'fc1_acc': [], 'fc2_acc': []}
        await tp.reset_dut(dut)
        cocotb.start_soon(monitor(dut, cap))
        q = [quantize_pixel(int(v)) for v in tp.load_image(idx)]
        for i, v in enumerate(q):
            await tp.axi_write(dut, tp.AXI_ADDR, i)
            await tp.axi_write(dut, tp.AXI_RESULT, v)
        await tp.axi_write(dut, tp.AXI_CTRL, 1)
        cocotb.start_soon(tp.write_weights(dut))
        for _ in range(600000):
            await RisingEdge(dut.clk)
            if (await tp.axi_read(dut, tp.AXI_STATUS)) & 0x1:
                break
        else:
            assert False, f"image {idx}: done never set"
        digit_rtl = (await tp.axi_read(dut, tp.AXI_RESULT)) & 0xF
        w_loaded = int(dut.w_loaded.value)
        cap['stop'] = True
        digit, L = predict([s8(v) for v in q], p)
        c1 = L['conv1']; p1 = L['pool1']; p2 = L['pool2']
        c2 = requant_relu_clip(conv2d_multi_in(p1, p['conv2_w'], p['conv2_b'], in_ch=8, out_ch=16, out_h=11, out_w=11), MULT_CONV2)
        exp = {
            'conv1': {(y * 26 + x) * 8 + c: int(c1[c][y][x]) for c in range(8) for y in range(26) for x in range(26)},
            'conv2': {(y * 11 + x) * 16 + c: int(c2[c][y][x]) for c in range(16) for y in range(11) for x in range(11)},
            'pool1': {c * 169 + r * 13 + k: int(p1[c][r][k]) for c in range(8) for r in range(13) for k in range(13)},
            'pool2': {c * 25 + r * 5 + k: int(p2[c][r][k]) for c in range(16) for r in range(5) for k in range(5)},
        }
        if os.environ.get('SB_CANARY') == '1':
            exp['conv1'][0] = exp['conv1'][0] + 1
        got = {'conv1': cap['conv1'], 'conv2': cap['conv2'],
               'pool1': dict(cap['pool'][:1352]), 'pool2': dict(cap['pool'][1352:1752])}
        r = {k: compare(got[k], exp[k]) for k in exp}
        fc1_raw = [int(v) for v in fc_layer(p2.flatten().astype(np.int64), p['fc1_w'], p['fc1_b'], out_n=32, in_n=400)]
        fc2 = [int(v) for v in L['fc2']]
        r['fc1_acc'] = {'got': cap['fc1_acc'][:40], 'match': cap['fc1_acc'] == fc1_raw}
        r['fc1_q_written'] = {'n': len(cap['fc1_wr']), 'values_match': sorted(cap['fc1_wr'].values()) == sorted(int(v) for v in L['fc1'])}
        r['fc2_acc'] = {'got': cap['fc2_acc'], 'exp': fc2, 'match': cap['fc2_acc'] == fc2}
        r['digit'] = {'rtl': digit_rtl, 'golden': digit}
        r['w_loaded'] = w_loaded
        ok = all(r[k]['mismatch'] == 0 and r[k]['got'] == r[k]['expected'] for k in exp) and r['fc1_acc']['match'] and r['fc1_q_written']['n'] == 32 and r['fc1_q_written']['values_match'] \
            and r['fc2_acc']['match'] and digit_rtl == digit and w_loaded == 14344
        failures += 0 if ok else 1
        total.update(cap['bins']); total[f'digit:{digit_rtl}'] += 1
        report[idx] = r
        cocotb.log.info(f"SB image {idx} ok={ok} digit {digit_rtl}/{digit} w_loaded {w_loaded} " +
                        " ".join(f"{k}:{r[k]['mismatch']}/{r[k]['expected']}" for k in exp) +
                        f" fc1_acc {r['fc1_acc']['match']} fc1_q {r['fc1_q_written']} fc2 {r['fc2_acc']['match']}")
    want = [f'state:{i}' for i in range(10)] + ['sat127:conv1', 'sat127:conv2', 'sat127:fc1', 'stall:w_block'] \
        + [f'axi_w:{a:#x}' for a in (0, 4, 8, 12)] + [f'axi_r:{a:#x}' for a in (4, 8)] + [f'digit:{d}' for d in range(10)]
    report['bins'] = dict(total); report['bins_zero'] = [k for k in want if total[k] == 0]
    cocotb.log.info(f"BINS {len(total)} bins hit; zero-hit of {len(want)} named: {report['bins_zero']}; bin_error {total['bin_error']}")
    with open(os.environ.get('SB_OUT', 'scoreboard.json'), 'w') as f:
        json.dump(report, f, indent=1)
    assert failures == 0, f"{failures} of {len(images)} images failed the scoreboard"
