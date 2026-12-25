"""The buffer tree of rst_synced by level, walked through the final netlist."""
import re
from figlib import *
N = 'pnr/openlane/runs/p119_final_t1550_s2b/final/nl/mnist_cnn_top.nl.v'; S = 'docs/evidence/reset_timing_10corners_s2b_2026-12-25/summary.txt'; t, s = read(N), read(S)
if not hashlib.sha256(t.encode()).hexdigest().startswith('23871c2910780f15'): sys.exit('REFUSE: the netlist is not the one of record')
BUF = re.compile(r'__(buf|clkbuf|bufinv|inv|clkinv|clkinvlp|dlygate4sd[123]|dlymetal6s[246]s|clkdlybuf4s[0-9]+)_[0-9]+$'); OUT = {'X', 'Y', 'Q', 'Q_N', 'HI', 'LO', 'COUT', 'SUM', 'COUT_N', 'GCLK'}; sink, cell = {}, {}
for ref, name, body in re.findall(r'(?m)^\s*(sky130_\w+)\s+(\\\S+|\w+)\s*\((.*?)\);', t, re.S):
    pin = {p: n.strip() for p, n in re.findall(r'\.(\w+)\s*\(([^()]*)\)', body)}; cell[name] = (ref, pin)
    if '__diode_' not in ref:
        for p, n in pin.items():
            if p not in OUT: sink.setdefault(n, []).append((name, p))
lev, nets, ends, most = [cell['_29162_'][1]['Q']], [], [], 0
while lev:
    nx, e = [], 0
    for n in lev:
        q = sink.get(n, []); most = max(most, len(q))
        for c, p in q:
            ref, pin = cell[c]
            if BUF.search(ref): nx.append(pin.get('X') or pin.get('Y'))
            else: e += 1
    nets.append(len(lev)); ends.append(e); lev = nx
print('nets %d logic_inputs %d max_loads %d levels %d' % (sum(nets), sum(ends), most, len(nets)), nets, ends)
for c in ('max_ss_100C_1v60', 'max_ff_n40C_1v95', 'max_ss_n40C_1v60'):
    if 'TREE %s nets %d logic_inputs %d max_loads %d levels %d\n' % (c, sum(nets), sum(ends), most, len(nets)) not in s: sys.exit('REFUSE: the walk does not give the tree in summary.txt')
w = dict(re.findall(r'(?m)^SLEW (\w+) worst ([\d.]+) ns', s))
fig, ax = plt.subplots(1, 2, figsize=(10, 4.8), sharey=True); fig.subplots_adjust(left=0.07, right=0.98, top=0.83, bottom=0.2, wspace=0.06); L = range(len(nets))
for a, v, c, h in ((ax[0], nets, BLUE, 'Nets per level, %d in all' % sum(nets)), (ax[1], ends, AQUA, 'Logic inputs per level, %s in all' % format(sum(ends), ','))):
    a.barh(L, v, color=c, height=0.68); a.set_title(h); a.set_xlim(0, max(v) * 1.12); a.grid(axis='x', color=GRID); a.tick_params(length=0); a.spines['left'].set_visible(False)
    for i, x in enumerate(v): a.text(x + max(v) * 0.012, i, format(x, ','), va='center', fontsize=8)
ax[0].set_yticks(L, [str(i) for i in L]); ax[0].invert_yaxis(); ax[0].set_ylabel('buffer levels after _29162_/Q')
fig.text(0.01, 0.055, 'Level 0 is the net rst_synced. A net drives at most %d gate loads; antenna diodes are left out. The counts equal those of the OpenSTA walk (summary.txt).\nWorst slew at a logic input: %s ns at max_ff, %s ns at max_ss and %s ns at the cold corner, which has no signoff limit.' % (most, w['max_ff_n40C_1v95'], w['max_ss_100C_1v60'], w['max_ss_n40C_1v60']), fontsize=8)
save(fig, 'fig_rst_tree_s2b.png', 'Buffer tree of rst_synced, ' + LAY, N[18:] + ' (23871c2910780f15, not in git); ' + S[14:])
