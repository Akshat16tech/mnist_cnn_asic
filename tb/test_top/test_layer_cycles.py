"""Clocks per controller state, start to done, for chosen images (env LC_IMAGES, default 0).

Counts every clock from the first non-IDLE controller state to the first DONE, split by
state; FC1/FC2 clocks spent in SUB_START (a neuron waiting for its last weight byte) and
LOAD clocks (CONV1 waiting for its weights) are the weight-stream waits. Writes LC_OUT (JSON).
"""
import json
import os

import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge

import test_real_mnist as t

NAMES = {0: 'IDLE', 1: 'LOAD', 2: 'CONV1', 3: 'POOL1', 4: 'CONV2', 5: 'POOL2',
         6: 'FC1', 7: 'FC2', 8: 'ARGMAX', 9: 'DONE'}


async def monitor(dut, rec):
    while rec['run']:
        await RisingEdge(dut.clk)
        s = int(dut.u_fsm.state.value)
        if rec['done_clk'] is not None:
            continue
        if not rec['started']:
            if s in (0, 9):
                continue
            rec['started'] = True
        rec['clk'] += 1
        n = NAMES.get(s, str(s))
        if n == 'DONE':
            rec['done_clk'] = rec['clk'] - 1
            continue
        rec['per'][n] = rec['per'].get(n, 0) + 1
        if s in (6, 7) and int(dut.u_fsm.sub.value) == 0:
            rec['fc_wait'][n] = rec['fc_wait'].get(n, 0) + 1
        if n != rec['last']:
            rec['trans'].append([rec['clk'] - 1, n])
            rec['last'] = n


@cocotb.test()
async def test_layer_cycles(dut):
    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())
    await t.reset_dut(dut)
    ids = [int(x) for x in os.environ.get("LC_IMAGES", "0").split(",")]
    imgs, labels = t.load_mnist(max(ids) + 1)
    out = []
    for idx in ids:
        rec = {'run': True, 'started': False, 'clk': 0, 'done_clk': None, 'per': {}, 'fc_wait': {}, 'trans': [], 'last': None}
        cocotb.start_soon(monitor(dut, rec))
        d = await t.run_real_inference(dut, imgs[idx], idx)
        rec['run'] = False
        assert rec['done_clk'] is not None, f"image {idx}: DONE never seen"
        assert sum(rec['per'].values()) == rec['done_clk'], (sum(rec['per'].values()), rec['done_clk'])
        out.append({'image': idx, 'label': int(labels[idx]), 'digit': d, 'start_to_done_clocks': rec['done_clk'],
                    'clocks_per_state': rec['per'], 'fc_sub_start_wait_clocks': rec['fc_wait'], 'transitions': rec['trans']})
        cocotb.log.info(f"LC image {idx}: digit {d} label {int(labels[idx])} start_to_done {rec['done_clk']} per_state {rec['per']} fc_wait {rec['fc_wait']}")
        await t.reset_dut(dut)
    with open(os.environ.get("LC_OUT", "layer_cycles.json"), "w") as f:
        json.dump(out, f, indent=1)
