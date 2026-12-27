"""Two host questions on the RTL, image 0, digit 7 expected.
1. Clocks from start to done, and clocks FC1 waits for weights, with the weight writer of
   test_real_mnist (control) and with a writer that offers the next word at once.
2. A weight word offered after a finished image and before the next start.
Results go to LANE_OUT (JSON)."""
import json
import os
import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge
import test_real_mnist as t
import test_layer_cycles as lc

OUT = os.environ['LANE_OUT']
RES = {}


def words():
    b = [int(x, 16) for x in open(t.WEIGHT_HEX) if x.strip()]
    return [b[i] | b[i + 1] << 8 | b[i + 2] << 16 | b[i + 3] << 24 for i in range(0, len(b), 4)]


async def channel(dut, valid, ready, data, seq, rec):
    """Offers every item of seq; valid stays up until ready takes it, then the next item follows in the same clock."""
    for x in seq:
        data.value = x
        valid.value = 1
        await RisingEdge(dut.clk)
        while ready.value != 1:
            await RisingEdge(dut.clk)
        rec['n'] += 1
    valid.value = 0


async def fast_weights(dut, gaps=None, stalls=None):
    w = words()
    dut.s_bready.value = 1
    await RisingEdge(dut.clk)
    RES['fast_aw'], RES['fast_w'] = {'n': 0}, {'n': 0}
    cocotb.start_soon(channel(dut, dut.s_awvalid, dut.s_awready, dut.s_awaddr, [4] * len(w), RES['fast_aw']))
    await channel(dut, dut.s_wvalid, dut.s_wready, dut.s_wdata, w, RES['fast_w'])


async def one(dut, px):
    rec = {'run': True, 'started': False, 'clk': 0, 'done_clk': None, 'per': {}, 'fc_wait': {}, 'trans': [], 'last': None}
    cocotb.start_soon(lc.monitor(dut, rec))
    d = await t.run_real_inference(dut, px, 0)
    rec['run'] = False
    return {'digit': d, 'clocks': rec['done_clk'], 'per_state': rec['per'], 'fc_wait': rec['fc_wait']}


def save():
    with open(OUT, 'w') as f:
        json.dump(RES, f, indent=1)


@cocotb.test()
async def test_host_speed(dut):
    cocotb.start_soon(Clock(dut.clk, 10, units='ns').start())
    px = t.load_mnist(1)[0][0]
    slow = t.write_weights
    for name, writer in (('control', slow), ('fast', fast_weights)):
        await t.reset_dut(dut)
        t.write_weights = writer
        RES[name] = await one(dut, px)
        cocotb.log.info(f'LANE {name} {RES[name]}')
        save()
    t.write_weights = slow
    assert RES['control']['digit'] == RES['fast']['digit'] == 7
    assert RES['fast_aw']['n'] == RES['fast_w']['n'] == 3586


@cocotb.test()
async def test_word_after_image(dut):
    cocotb.start_soon(Clock(dut.clk, 10, units='ns').start())
    px = t.load_mnist(1)[0][0]
    await t.reset_dut(dut)
    r = RES['after'] = {'digit_1': await t.run_real_inference(dut, px, 0)}
    for _ in range(100):
        await RisingEdge(dut.clk)
    r['w_loaded'] = int(dut.w_loaded.value)
    r['aw_ready'] = r['w_ready'] = 0
    dut.s_awaddr.value, dut.s_awvalid.value = 4, 1
    dut.s_wdata.value, dut.s_wvalid.value = 0x01020304, 1
    for _ in range(10000):
        await RisingEdge(dut.clk)
        r['aw_ready'] += int(dut.s_awready.value)
        r['w_ready'] += int(dut.s_wready.value)
    r['clocks_offered'], r['busy'] = 10000, int(dut.status_busy.value)
    await t.reset_dut(dut)
    r['digit_after_reset'] = await t.run_real_inference(dut, px, 0)
    cocotb.log.info(f'LANE after {r}')
    save()
    assert r['digit_1'] == r['digit_after_reset'] == 7
