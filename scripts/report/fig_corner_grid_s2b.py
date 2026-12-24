"""Worst setup and hold slack and TNS at the 9 signoff corners."""
from figlib import *
from matplotlib.colors import LinearSegmentedColormap
P = 'docs/evidence/sta_est_9corner_s2b_2026-10-30/README.md'
r = {x[0]: x for x in table(P, '| Corner |', 9)}
if 'Setup and hold TNS is 0 at all 9 corners' not in read(P): sys.exit('REFUSE: TNS sentence not found')
rc, pvt = ('max', 'nom', 'min'), ('ss_100C_1v60', 'tt_025C_1v80', 'ff_n40C_1v95')
cm = LinearSegmentedColormap.from_list('b', ['#cce3fd', '#6aabf1']); fig, axs = plt.subplots(1, 2, figsize=(9, 3.6)); fig.subplots_adjust(left=0.12, right=0.99, top=0.8, bottom=0.17, wspace=0.12)
for k, (ax, n) in enumerate(zip(axs, ('Setup', 'Hold')), 1):
    d = [[num(r[c + '_' + p][k]) for c in rc] for p in pvt]; ax.imshow(d, cmap=cm, aspect='auto'); ax.set_title(n + ', worst slack in ns, TNS below it')
    for i in range(3):
        for j in range(3): ax.text(j, i, '%+.4f\nTNS 0' % d[i][j], ha='center', va='center')
    ax.set_xticks(range(3), [c + ' RC' for c in rc]); ax.set_yticks(range(3), pvt if k == 1 else [''] * 3); ax.tick_params(length=0); ax.spines[:].set_visible(False)
    ax.set_xticks([0.5, 1.5], minor=True); ax.set_yticks([0.5, 1.5], minor=True); ax.grid(which='minor', color='white', lw=2); ax.tick_params(which='minor', length=0)
save(fig, 'fig_corner_grid_s2b.png', 'Worst slack at the 9 signoff corners, ' + LAY, P[14:] + '. SRAM at ss and ff: estimate libraries')
