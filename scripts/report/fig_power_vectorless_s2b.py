"""Vectorless power by group and type, nom_tt."""
from figlib import *
P = 'pnr/openlane/runs/p119_final_t1550_s2b/11-openroad-stapostpnr/nom_tt_025C_1v80/power.rpt'
d = {w[0]: [float(x) * 1000 for x in w[1:5]] for w in (l.split() for l in read(P).split('\n')) if w and w[0] in ('Sequential', 'Combinational', 'Clock', 'Macro', 'Total')}
g = ('Macro', 'Sequential', 'Combinational', 'Clock')
if len(d) != 5 or abs(sum(d[k][3] for k in g) - d['Total'][3]) > 0.001: sys.exit('REFUSE: the groups do not add up')
fig, ax = plt.subplots(figsize=(9, 3.4)); fig.subplots_adjust(left=0.17, right=0.98, top=0.86, bottom=0.2); left = [0] * 4
for j, (n, c) in enumerate((('internal', BLUE), ('switching', ORANGE), ('leakage', AQUA))):
    v = [d[k][j] for k in g]; ax.barh(range(4), v, 0.55, left=left, color=c, label='%s, %.3f mW' % (n, d['Total'][j]), edgecolor='white', lw=1); left = [a + b for a, b in zip(left, v)]
for i, k in enumerate(g): ax.text(d[k][3] + 0.3, i, '%.3f' % d[k][3], va='center')
ax.set_yticks(range(4), ['11 SRAMs', 'flops', 'logic', 'clock tree']); ax.invert_yaxis(); ax.set_xlim(0, 31); ax.set_xlabel('mW'); ax.tick_params(length=0); ax.legend(frameon=False, loc='lower right')
save(fig, 'fig_power_vectorless_s2b.png', 'Vectorless power, %.3f mW in total, nom_tt 25 C 1.80 V, s2b at 15.5 ns' % d['Total'][3], P + ' (not in git). No simulated activity')
