# N10 analytical cycles and N11 worst-case widths. Inputs are read from the repo; nothing is typed in.
import re, glob
def lines(f): return [l.strip() for l in open(f) if l.strip()]
def s32(x): return x - (1 << 32) if x >> 31 else x
W = {k: len(lines(f'weights/hex/{k}_weights.hex')) for k in ('conv1', 'conv2', 'fc1', 'fc2')}
B = {k: max(abs(s32(int(v, 16))) for v in lines(f'weights/hex/{k}_bias.hex')) for k in W}
fsm = open('rtl/control/fsm_controller.v').read()
M = {k: int(re.search(rf'MULT_{k.upper()}\s*=\s*18\'d(\d+)', fsm)[1]) for k in ('conv1', 'conv2', 'fc1')}
SH = int(re.search(r'product\s*>>>\s*(\d+)', fsm)[1])
# shapes from model/*.py (Conv2d(1,8,3), Conv2d(8,16,3), MaxPool 2, Linear(400,32), Linear(32,10)) on 28x28 input
L = {'conv1': dict(out=26*26*8, terms=9*1, par=4), 'conv2': dict(out=11*11*16, terms=9*8, par=4),
     'fc1': dict(out=32, terms=400, par=1), 'fc2': dict(out=10, terms=32, par=1)}
assert W['conv1'] == 8*9 and W['conv2'] == 16*8*9 and W['fc1'] == 400*32 and W['fc2'] == 32*10, W
print('N10 analytical cycles (MACs / parallel MACs), no overheads')
tot_mac = tot_cyc = 0
for k, v in L.items():
    mac = v['out'] * v['terms']; cyc = mac // v['par']; tot_mac += mac; tot_cyc += cyc
    print(f'  {k:6} outputs {v["out"]:6} terms {v["terms"]:4} MACs {mac:8,} parallel {v["par"]} ideal cycles {cyc:8,}')
meas = (68866 + 1) * 5
print(f'  total MACs {tot_mac:,}; ideal cycles {tot_mac and tot_cyc:,}; measured compute {meas:,} (docs/evidence/cycles_per_image_2026-09-27: (68866+1) polls x 5)')
print(f'  ideal / measured = {100*tot_cyc/meas:.1f}%  (overhead x{meas/tot_cyc:.2f}); per-state breakdown not measured (V17)')
print('\nN11 worst-case widths (int8 x int8, |product| <= 128*128)')
for k, v in L.items():
    acc = v['terms'] * 128 * 128 + B[k]
    line = f'  {k:6} terms {v["terms"]:4} worst |acc+bias| {acc:10,} needs {acc.bit_length()+1:2} bits signed (acc is 32)'
    if k in M:
        sc = acc * M[k] >> SH
        line += f'; requant 64-bit product x{M[k]} >>> {SH} = {sc:,} ({sc.bit_length()+1} bits, truncated to 32)'
    print(line)
print(f'  largest |bias| per layer: {B}')
print('Note for V5: RTL requant truncates (arithmetic shift); model/quantize.py uses np.round. Golden model must match the RTL.')
