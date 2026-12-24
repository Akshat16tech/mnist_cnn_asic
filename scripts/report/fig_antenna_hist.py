"""Antenna ratio over its limit, before and after diode insertion and after detailed routing."""
import re
from figlib import *
import matplotlib.ticker
R = 'pnr/openlane/runs/'; F = [('p119_final_t1550/39-openroad-checkantennas', 'After global routing, before diode insertion'), ('p119_final_t1550/42-openroad-repairantennas/2-openroad-checkantennas', 'After diode insertion'),
     ('p119_final_t1550/47-openroad-checkantennas-1', 'After detailed routing'), ('p119_final_t1550_s2b/02-openroad-checkantennas-1', 'Layout of record, after the ECO')]
d = []
for p, t in F:
    s = read(R + p + '/reports/antenna_summary.rpt'); r = [[c.strip() for c in l.strip('│ ').split('│')] for l in s.split('\n') if re.match(r'│ *[\d.]+ +│', l)]
    bad = [x for x in r if len(x) != 6 or abs(float(x[1]) / float(x[2]) - float(x[0])) > 0.02 or float(x[0]) < 1]; n = len({x[3] for x in r}); print(t, ':', len(r), 'rows,', n, 'nets, bad', bad[:2])
    if bad or 'P / R' not in s: sys.exit('REFUSE: rows not understood in ' + p)
    d.append((t, [float(x[0]) for x in r], n))
if not len(d[0][1]) > len(d[1][1]) > 0 or d[2][2] != 32 or d[3][1]: sys.exit('REFUSE: expected fewer rows after insertion, 32 nets after routing and 0 rows in the layout of record')
fig, ax = plt.subplots(3, 1, figsize=(9, 5.4), sharex=True); fig.subplots_adjust(left=0.08, right=0.98, top=0.87, bottom=0.17, hspace=0.42); hi = max(d[0][1] + d[2][1])
for a, (t, v, n), c in zip(ax, d, (ORANGE, BLUE, BLUE)):
    b = [1 + i * 0.1 for i in range(int((hi - 1) / 0.1) + 2)]; a.hist(v, b, color=c, edgecolor='white', lw=1); a.set_title('%s: %d rows on %d nets, worst %.2f' % (t, len(v), n, max(v))); a.set_ylabel('rows'); a.tick_params(length=0); a.yaxis.set_major_locator(matplotlib.ticker.MaxNLocator(3, integer=True)); a.grid(axis='y', color=GRID)
ax[2].set_xlabel('partial antenna ratio divided by its limit'); ax[2].set_xlim(1, b[-1])
fig.text(0.01, 0.045, 'Only pins over the limit are in these reports, one row per pin and layer. The first two panels use the global-route estimate. The parent run ends with 32 nets\nover the limit; after the post-route ECO the layout of record, p119_final_t1550_s2b, has none.', fontsize=7.5)
save(fig, 'fig_antenna_hist.png', 'Antenna ratios over the limit, p119_final_t1550 (parent of s2b)', 'antenna_summary.rpt of steps 39, 42 and 47, and of step 02 of p119_final_t1550_s2b (not in git)')
