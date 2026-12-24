"""Average power per inference phase at three corners."""
from figlib import *
P = 'docs/evidence/activity_power_corners_s2b_2026-11-18/README.md'; r = {x[0]: x for x in table(P, '| Corner | load |', 3)}
ph = ('load', 'conv1', 'pool1', 'conv2', 'fc1'); fig, ax = plt.subplots(figsize=(9, 4)); fig.subplots_adjust(left=0.08, right=0.98, top=0.86, bottom=0.17)
for k, (c, n, col) in enumerate((('SS', 'ss 100 C 1.60 V', BLUE), ('TT', 'tt 25 C 1.80 V', ORANGE), ('FF', 'ff -40 C 1.95 V', AQUA))):
    v = [num(x) for x in r[c][1:6]] + [num(r[c][7])]; x = [i + (k - 1) * 0.27 for i in range(6)]; ax.bar(x, v, 0.25, color=col, label='%s, %s uJ per inference' % (n, r[c][6]))
    for a, b in zip(x, v): ax.text(a, b + 0.5, '%.3f' % b, ha='center', fontsize=6)
ax.axhline(26.862, color=INK, lw=1, ls=':'); ax.text(5.47, 26.862, '11 SRAMs,\n26.862 mW', ha='left', va='center', fontsize=8, bbox=dict(fc='white', ec='none', pad=1.5)); ax.set_xlim(-0.55, 6.2)
if 'Macro power is 26.862 mW at all three corners' not in read(P): sys.exit('REFUSE: macro power sentence not found')
ax.set_xticks(range(6), list(ph) + ['whole inference']); ax.set_ylim(0, 56); ax.set_ylabel('mW'); ax.tick_params(length=0); ax.legend(frameon=False, loc='upper left', ncols=3, fontsize=7.5)
save(fig, 'fig_power_corners_s2b.png', 'Power by phase and corner, image 0, ' + LAY, P[14:] + '. SRAM at the TT library at all three corners; image 0 activity')
