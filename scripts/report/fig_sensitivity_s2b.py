"""Slack against derate, coupling and clock period."""
from figlib import *
E = 'docs/evidence/'; A, B, C = 'derate_crpr_s2b_2026-11-18', 'si_coupling_s2b_2026-11-19', 'period_sweep_s2b_2026-11-19'
d = {r[0]: [num(x) for x in r[1:4]] for r in table(E + A + '/README.md', '| Check |', 5)}
s = {(r[0], r[1], r[2]): r for r in table(E + B + '/README.md', '| runs | corner |', 10)}
z = num({r[0]: r for r in table(E + C + '/README.md', '| corner | limiting', 9)}['max_ss_100C_1v60'][2])
fig, ax = plt.subplots(1, 3, figsize=(10, 3.9), sharey=True); fig.subplots_adjust(left=0.07, right=0.99, top=0.78, bottom=0.2, wspace=0.08)
def line(a, x, y, col, n, dy=(7, 7, 7)):
    a.plot(x, y, '-o', color=col, lw=2, ms=6, label=n)
    for u, v, w in zip(x, y, dy): a.annotate('%+.4f' % v, (u, v), (0 if w != 8 else 26, w), textcoords='offset points', ha='center', fontsize=7)
line(ax[0], [0, 5, 10], d['setup, max_ss'], BLUE, 'setup, max_ss', (7, 8, -15)); line(ax[0], [0, 5, 10], d['hold, max_ff'], ORANGE, 'hold, max_ff')
cp = lambda c, i: [num(s[k][i]) for k in (('si', c, 'x0'), ('record', c, 'x1'), ('si', c, 'x2'))]
line(ax[1], [0, 1, 2], cp('max_ss', 3), BLUE, '', (7, 8, -15)); line(ax[1], [0, 1, 2], cp('max_ff', 4), ORANGE, '')
h = num(s[('si', 'max_ss', 'x2')][4]); ax[1].plot([2], [h], 'D', color=AQUA, ms=7, zorder=4, label='hold, max_ss, coupling x2'); ax[1].annotate('%+.4f' % h, (2, h), (9, -1), textcoords='offset points', ha='left', va='center', fontsize=7); ax[1].legend(frameon=False, loc='lower left')
w = num(s[('record', 'max_ss', 'x1')][3]); ax[2].plot([z, 15.5], [0, w], '--', color=BLUE, lw=2); ax[2].plot([15.5], [w], 'o', color=BLUE, ms=6); ax[2].plot([z], [0], 'o', mfc='white', mec=BLUE, mew=1.6, ms=7, zorder=4)
ax[2].annotate('%+.4f' % w, (15.5, w), (0, 7), textcoords='offset points', ha='center', fontsize=7); ax[2].axvline(z, color=BLUE, lw=1, ls='--', zorder=0); ax[2].annotate('calculated:\nzero slack at\n%.4f ns' % z, (z, 0), (8, -26), textcoords='offset points', ha='left', va='center', fontsize=7)
for a, t, x, m in zip(ax, ('Early and late derate, %', 'All coupling capacitance, times', 'Clock period, ns (hold unchanged)'), (5, 1, 15.5), (1.5, 0.3, 0.12)):
    a.axhline(0, color='#c2c2c2', lw=1); a.axvline(x, color=GRID, lw=6, zorder=0); a.set_title(t); a.margins(x=0.2)
ax[0].set_xticks([0, 5, 10]); ax[1].set_xticks([0, 1, 2]); ax[2].set_xticks([z, 15.5], ['%.4f' % z, '15.5']); ax[0].set_ylabel('worst slack, ns'); ax[0].set_ylim(-1.3, 1.95); ax[0].legend(frameon=False, loc='lower left')
fig.text(0.01, 0.055, 'Grey band: the value used at signoff. A negative point is a study case and is not claimed. Open marker and dashed line: calculated from the slack at 15.5 ns, not a run.', fontsize=8)
save(fig, 'fig_sensitivity_s2b.png', 'What the margin depends on, ' + LAY, ', '.join((A, B, C)) + ' (README.md of each)')
