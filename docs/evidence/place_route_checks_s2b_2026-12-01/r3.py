"""R3: routed length versus half-perimeter of the pin positions for every routed net.
Pin positions: cell origin plus the centre of the LEF pin shapes, transformed by
the cell orientation; top-level pins at their DEF placement point.
usage: r3.py DEF OUTDIR LEF..."""
import sys, json, collections
import numpy as np
import defparse as dp
defp, out = sys.argv[1:3]; lefs = sys.argv[3:]
lef = dp.read_lef(lefs); d = dp.read_def(defp)
rows = []; skip = collections.Counter()
for n in d['nets']:
    pts = [dp.pin_xy(d, lef, a, b) for a, b in n['conns']]
    if any(p is None for p in pts):
        skip['pin not found'] += 1; continue
    if len(pts) < 2:
        skip['fewer than 2 pins'] += 1; continue
    hp = max(p[0] for p in pts) - min(p[0] for p in pts) + max(p[1] for p in pts) - min(p[1] for p in pts)
    rl = sum(dx + dy for _, dx, dy in n['segs'])
    if hp < 1.0:
        skip['half-perimeter under 1 um'] += 1; continue
    rows.append((rl / hp, n['name'], n['use'], len(pts), rl, hp))
rows.sort(reverse=True)
r = np.array([x[0] for x in rows])
edges = [0, 0.9, 1.0, 1.1, 1.25, 1.5, 2, 3, 5, 10, 1e9]
h = np.histogram(r, bins=edges)[0]
lines = ['R3 routed length over half-perimeter of the pins, final DEF of p119_final_t1550_s2b',
         'nets used %d; skipped %s' % (len(rows), dict(skip)),
         'ratio: median %.3f, mean %.3f, 90th percentile %.3f, 99th %.3f, max %.3f' % (np.median(r), r.mean(), np.percentile(r, 90), np.percentile(r, 99), r.max()),
         'total routed %.1f um, total half-perimeter %.1f um, ratio of totals %.3f' % (sum(x[4] for x in rows), sum(x[5] for x in rows), sum(x[4] for x in rows) / sum(x[5] for x in rows)),
         '', 'histogram of the ratio']
for a, b, c in zip(edges, edges[1:], h):
    lines.append('  %5.2f to %-6s %6d' % (a, '%.2f' % b if b < 1e8 else 'inf', c))
lines += ['', '20 worst ratios (rank, ratio, net, use, pins, routed um, half-perimeter um)']
for k, x in enumerate(rows[:20], 1):
    lines.append('%2d %7.2f  %-40s %-6s %4d %9.1f %9.1f' % (k, x[0], x[1], x[2], x[3], x[4], x[5]))
open(out + '/r3_detour.txt', 'w').write('\n'.join(lines) + '\n')
json.dump(rows, open(out + '/r3_rows.json', 'w'))
import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
fig, ax = plt.subplots(figsize=(8, 4.5), dpi=150)
ax.hist(np.clip(r, 0, 5), bins=100, color='#2a6fdb')
ax.set_yscale('log'); ax.set_xlabel('routed length / half-perimeter (values above 5 shown at 5)'); ax.set_ylabel('nets')
ax.set_title('%d routed nets of p119_final_t1550_s2b' % len(rows), fontsize=9)
fig.savefig(out + '/r3_hist.png', bbox_inches='tight'); print('\n'.join(lines))
