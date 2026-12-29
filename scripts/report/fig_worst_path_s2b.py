"""Stage by stage delay of the worst setup path at max_ss."""
import re
from figlib import *
P = 'docs/evidence/timing_paths_annotated_s2b_2026-11-20/setup_path_max_ss.txt'; t = read(P)
r = [(float(d), float(e), n, c) for d, e, n, c in re.findall(r'^\s*(-?[\d.]+)\s+([\d.]+) [v^] (\S+) \((\S+)\)\s*$', t.split('data arrival time')[0], re.M)]
g = lambda p: float(re.search(r'(-?[\d.]+)\s+' + p, t).group(1)); arr, req, slack = g('data arrival time'), g('data required time'), g(r'slack \(MET\)')
k = next(i for i, x in enumerate(r) if x[2].endswith('/CLK')); s = [('launch clock, %d buffers' % (k - 1), 0, r[k][1], '#a8a8a8')]
kind = lambda n: AQUA if n == r[k + 1][2] else ORANGE if re.match('fanout|max_cap|wire', n) else BLUE
s += [('%s  %s' % (n.split('/')[0], c.replace('sky130_fd_sc_hd__', '')), e - d, d, kind(n)) for d, e, n, c in r[k + 1:-1]]
tot = {c: sum(x[2] for x in s if x[3] == c) for c in (AQUA, BLUE, ORANGE)}; cnt = {c: sum(x[3] == c for x in s) for c in (BLUE, ORANGE)}; wire = r[-1][0]; tot[BLUE] += wire
if abs(tot[BLUE] - 8.3428) > 0.0001 or abs(sum(x[2] for x in s) + wire - arr) > 0.002 or abs(req - arr - slack) > 0.0002 or (cnt[BLUE], cnt[ORANGE]) != (24, 10): sys.exit('REFUSE: the stages do not add up: %s %s' % (tot, cnt))
fig, ax = plt.subplots(figsize=(9, 8.2)); fig.subplots_adjust(left=0.24, right=0.97, top=0.93, bottom=0.115)
names = {'#a8a8a8': 'launch clock, %.4f ns' % s[0][2], AQUA: 'clock to Q, %.4f ns' % tot[AQUA], BLUE: '%d logic cells, %.4f ns' % (cnt[BLUE], tot[BLUE]), ORANGE: '%d buffers, %.4f ns' % (cnt[ORANGE], tot[ORANGE])}
for i, (n, a, d, c) in enumerate(s): ax.barh(i, d, 0.7, left=a, color=c, label=names.pop(c, None)); ax.text(*((a + d + 0.12, i) if a + d < 16.3 else (a - 0.12, i)), '%.4f' % d, va='center', ha='left' if a + d < 16.3 else 'right', fontsize=7)
ax.axvline(req, color=INK, lw=1, ls=':'); ax.text(req + 0.12, 5, 'required\n%.4f\n\nslack\n+%.4f' % (req, slack), va='center', fontsize=8)
ax.set_yticks(range(len(s)), [x[0] for x in s], fontsize=7); ax.invert_yaxis(); ax.set_xlim(0, 19.6); ax.set_xlabel('time after the launch edge, ns'); ax.grid(axis='x', color=GRID); ax.tick_params(length=0); ax.legend(frameon=False, loc='lower left', fontsize=8)
fig.text(0.01, 0.04, '%s to %s, max_ss 100 C 1.60 V. Each delay runs to the cell output and includes the wire before it; the report does not give wire delay on its own.' % (r[k][2][:-4], r[-1][2][:-2]), fontsize=7.5)
save(fig, 'fig_worst_path_s2b.png', 'Worst setup path, stage by stage, ' + LAY, P[14:])
