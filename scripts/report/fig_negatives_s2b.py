"""Slack outside the claimed conditions, with the status of each case."""
from figlib import *
E = 'docs/evidence/'; A, B, C = 'cold_host_model_s2b_2026-11-20', 'sta_supply_1v40_s2b_2026-12-23', 'si_coupling_s2b_2026-11-19'
c = {r[0]: r for r in table(E + A + '/README.md', '| Result (ns) |', 5)}
v = {r[0]: r for r in table(E + B + '/README.md', '| Library |', 2)}['ss_100C_1v40']
s = [r for r in table(E + C + '/README.md', '| runs | corner |', 10) if r[:3] == ['si', 'max_ss', 'x2']][0]
w = [l for l in read('docs/WAIVERS.md').split('\n') if l.startswith('| W-BLOCKLIB |')][0]
if '0.4241 ns of input hold' not in w: sys.exit('REFUSE: W-BLOCKLIB has no 0.4241 ns')
d = {r[0]: r for r in table(E + 'derate_crpr_s2b_2026-11-18/README.md', '| Check |', 5)}['setup, max_ss']; x0 = [r for r in table(E + C + '/README.md', '| runs | corner |', 10) if r[:3] == ['si', 'max_ss', 'x0']][0][3]; z = {r[0]: r for r in table(E + 'period_sweep_s2b_2026-11-19/README.md', '| corner | limiting', 9)}['max_ss_100C_1v60'][2]
rows = [('derate 10 %, max_ss, setup', d[3], 'margin study'), ('1.40 V, ss 100 C, setup', v[1], 'not claimed, TNS %s ns' % v[2]), ('-40 C, 1.60 V, setup', c['Worst setup'][1], 'not claimed'),
        ('-40 C, 1.60 V, hold, host latency of the SDC', c['Worst hold'][1], 'not claimed'), ('-40 C, 1.60 V, hold, host on the cold tree', c['Worst hold'][2], 'not claimed'),
        ('coupling x2, max_ss, setup', s[3], 'bracket, not a crosstalk run'), ('coupling x2, max_ss, hold', s[4], 'bracket, not a crosstalk run')]
fig, ax = plt.subplots(figsize=(9, 4.6)); fig.subplots_adjust(left=0.34, right=0.97, top=0.89, bottom=0.27)
for i, (n, x, t) in enumerate(rows):
    x = num(x); ax.barh(i, x, 0.55, color=ORANGE if x < 0 else BLUE); ax.text(max(x, 0) + 0.08, i, '%+.4f ns, %s' % (x, t), va='center', fontsize=8)
ax.axvline(0, color='#c2c2c2', lw=1); ax.set_yticks(range(7), [r[0] for r in rows]); ax.invert_yaxis(); ax.set_xlim(-5.8, 5); ax.set_xlabel('worst slack, ns'); ax.tick_params(length=0)
fig.text(0.01, 0.055, 'Setup at max_ss: %s ns at the record (5 %% derate), %s ns with 0 %% derate, %s ns with the coupling at 0; it reaches 0 at a period of %s ns.\n' % (d[2], d[1], '%+.4f' % num(x0), z) + 'Not drawn as slack: the block Liberty shows up to 0.4241 ns more input hold slack than the layout, open for a parent chip (WAIVERS.md, W-BLOCKLIB).', fontsize=7.5)
save(fig, 'fig_negatives_s2b.png', 'Slack outside the claimed conditions, ' + LAY, ', '.join((A, B, C)) + ', derate_crpr_s2b_2026-11-18, period_sweep_s2b_2026-11-19')
