"""The worst hold path at max_ff: arrival against the required time, part by part."""
import re
from figlib import *
P = 'docs/evidence/timing_paths_annotated_s2b_2026-11-20/hold_path_max_ff.txt'; t = read(P); a, b = t.split('data arrival time', 1)
g = lambda s, x: float(re.search(r'^\s*(-?[\d.]+)\s+[\d.]+\s+' + s, x, re.M)[1]); e = lambda s: float(re.search(r'(-?[\d.]+)\s+' + s, t)[1])
cell = [(n, c.replace('sky130_fd_sc_hd__', ''), float(d)) for d, n, c in re.findall(r'^\s*([\d.]+)\s+[\d.]+ [v^] (\S+) \((\S+)\)$', a, re.M)]
L = [('launch clock to _29361_/CLK', g('clock network delay', a), '#a8a8a8'), ('_29361_, clock to Q', cell[1][2], AQUA)] + [('%s  %s' % (n[:-2], c), d, BLUE) for n, c, d in cell[2:-1]]; wire = cell[-1][2]
R = [('capture clock to _29364_/CLK', g('clock network delay', b), '#a8a8a8'), ('hold uncertainty', g('clock uncertainty', b), ORANGE), ('CRPR', g('clock reconvergence pessimism', b), SOFT), ('library hold time', g('library hold time', b), SOFT)]
arr, req, slack = e('data arrival time'), e('data required time'), e(r'slack \(MET\)')
if abs(sum(x[1] for x in L) + wire - arr) > 0.0002 or abs(sum(x[1] for x in R) - req) > 0.0002 or abs(arr - req - slack) > 0.0002 or cell[-1][0] != '_29364_/D': sys.exit('REFUSE: the parts do not add up')
fig, ax = plt.subplots(figsize=(9, 4.6)); fig.subplots_adjust(left=0.25, right=0.97, top=0.88, bottom=0.2); i = 0; ys = []; names = []
for part, end, word in ((L, arr, 'data arrival'), (R, req, 'data required')):
    s = 0
    for n, d, c in part: ax.barh(i, d, 0.62, left=s, color=c); s += d; ax.text(max(s, s - d) + 0.015, i, '%+.4f' % d if d < 0 or part is R and n[0] != 'c' else '%.4f' % d, va='center', fontsize=8); ys.append(i); names.append(n); i += 1
    ax.plot([end, end], [i - 1.45, i - 0.55], color=INK, lw=1, ls=':'); ax.text(1.87, i - 1, '%s %.4f' % (word, end), va='center', fontsize=8.5); i += 0.7
ax.set_yticks(ys, names); ax.invert_yaxis(); ax.set_xlim(0, 2.4); ax.set_xlabel('time after the clock edge, ns'); ax.grid(axis='x', color=GRID); ax.tick_params(length=0)
fig.text(0.01, 0.045, 'max_ff, -40 C, 1.95 V. Slack is arrival minus required. The last wire, %.4f ns, is in the arrival and has no bar.\nThe capture clock is %.4f ns later than the launch clock.' % (wire, R[0][1] - L[0][1]), fontsize=8)
save(fig, 'fig_hold_path_s2b.png', 'Worst hold path, _29361_ to _29364_, slack +%.4f ns, ' % slack + LAY, P[14:])
