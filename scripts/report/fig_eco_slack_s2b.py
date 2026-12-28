"""Change of the worst setup and hold slack by the post-route ECO, 9 corners."""
from figlib import *
P = 'docs/evidence/closure_tables_s2b_2026-12-27/eco_by_corner.tsv'; h, *r = [l.split('\t') for l in read(P).strip().split('\n')]
if len(r) != 9 or h[1:] != ['setup_before', 'setup_after', 'setup_change', 'hold_before', 'hold_after', 'hold_change']: sys.exit('REFUSE: not the table of 9 corners')
for x in r:
    for k in (1, 4):
        if abs(num(x[k + 1]) - num(x[k]) - num(x[k + 2])) > 0.00015: sys.exit('REFUSE: %s, the change is not after minus before' % x[0])
fig, ax = plt.subplots(1, 2, figsize=(10, 4.6), sharey=True); fig.subplots_adjust(left=0.15, right=0.98, top=0.83, bottom=0.2, wspace=0.06)
for a, k, t in ((ax[0], 1, 'Setup'), (ax[1], 4, 'Hold')):
    for i, x in enumerate(r):
        d = num(x[k + 2]); a.barh(i, d, 0.5, color=ORANGE if d < 0 else BLUE)
        a.text(d + (0.004 if d > 0 else -0.004), i, '%+.4f' % d, ha='left' if d > 0 else 'right', va='center', fontsize=8); a.text(0.217, i, '%.4f to %.4f' % (num(x[k]), num(x[k + 1])), ha='right', va='center', fontsize=8, color=SOFT)
    n = sum(num(x[k + 2]) < 0 for x in r); print(t, 'falls at', n, 'corners, lowest after', min(num(x[k + 1]) for x in r))
    a.axvline(0, color='#c2c2c2', lw=1); a.set_xlim(-0.155, 0.22); a.set_xticks([-0.1, -0.05, 0, 0.05, 0.1]); a.set_xlabel('change of the worst slack, ns'); a.spines['left'].set_visible(False); a.tick_params(length=0)
    a.set_title('%s: falls at %d of 9 corners' % (t, n)); a.text(0.217, -0.85, 'before to after, ns', ha='right', va='center', fontsize=8, color=SOFT)
ax[0].set_yticks(range(9), [x[0] for x in r]); ax[0].set_ylim(8.6, -1.2)
fig.text(0.01, 0.05, 'Before: the parent run p119_final_t1550. After: the layout of record. No slack is negative in either.', fontsize=8)
save(fig, 'fig_eco_slack_s2b.png', 'What the post-route ECO did to the worst slack, ' + LAY, P[14:])
