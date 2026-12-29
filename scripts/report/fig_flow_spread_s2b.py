"""Setup and hold of nine flow runs with small changes of period or density."""
from figlib import *
P = 'docs/evidence/flow_spread_s2b_2026-12-21/spread.tsv'; L = [l.split('\t') for l in read(P).strip().split('\n')]; r = [dict(zip(L[0], x)) for x in L[1:]]
if len(r) != 9 or r[0]['run'] != 'p119_final_t1550': sys.exit('REFUSE: %d runs' % len(r))
n = ['%s ns, density %s' % (x['period_ns'], x['density_pct']) for x in r]; n[0] += ' (parent of s2b)'
fig, ax = plt.subplots(1, 2, figsize=(9, 3.9), sharey=True); fig.subplots_adjust(left=0.25, right=0.98, top=0.8, bottom=0.24, wspace=0.08)
for a, k, t in ((ax[0], 'setup_adj_15p5', 'Setup at max_ss, adjusted to 15.5 ns, ns'), (ax[1], 'hold_max_ff', 'Hold at max_ff, ns')):
    v = [num(x[k]) for x in r]; a.set_title(t); a.set_xlim(0, max(v) * 1.25); a.grid(axis='x', color=GRID); a.tick_params(length=0)
    a.scatter(v, range(9), s=44, color=[ORANGE if i == 0 else '#a8a8a8' if r[i]['run'] in ('p15.0', 'p14.5') else BLUE for i in range(9)])
    for i, x in enumerate(r): a.text(v[i] + max(v) * 0.03, i, '+' + x[k], va='center', fontsize=8)
ax[0].set_yticks(range(9), n); ax[0].invert_yaxis()
fig.text(0.01, 0.05, 'Density is PL_TARGET_DENSITY_PCT. One run per row, all before the post-route ECO. The adjustment adds 1.0 ns of slack per ns of period.\nThe 0.369 ns range on page 08 counts the seven runs from 15.48 to 15.52 ns. The two grey runs are not in it.', fontsize=8)
save(fig, 'fig_flow_spread_s2b.png', 'Spread of the flow around the s2b configuration', P[14:])
