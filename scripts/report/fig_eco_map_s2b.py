"""Where the post-route ECO of s2b resized or added cells."""
import collections
from matplotlib.patches import Rectangle
from figlib import *
T = 'docs/evidence/eco_map_s2b_2026-12-27/cells.tsv'
R = [l.split('\t') for l in read(T).split('\n')[1:] if l]; n = collections.Counter(r[0] for r in R); both = sum(r[0] == 'slewswap' and r[7] == '1' for r in R); clk = sum(r[0] == 'slewbuf' and 'clkbuf' in r[2] for r in R)
print(dict(n), 'slew swaps that are also in swaps.txt:', both, 'slew buffers on clock pins:', clk)
if [n[k] for k in ('die', 'sram', 'pinbuf', 'slewbuf', 'slewswap')] != [1, 11, 121, 73, 22] or n['resized'] + both != 193: sys.exit('REFUSE: the counts differ from the ECO log')
K = [('resized', 'address drivers, resized: %d' % n['resized'], BLUE, 'o', 15), ('slewswap', 'other drivers, resized for slew: 22' + (', %d of them also address drivers' % both if both else ''), '#6a4ce2', 'D', 22), ('pinbuf', 'buffers added at SRAM address pins: 121', ORANGE, 's', 15), ('slewbuf', 'buffers added for slew: 73, of them %d on SRAM clock pins' % clk, '#00806a', '^', 24)]
fig, ax = plt.subplots(figsize=(8, 8.9)); fig.subplots_adjust(left=0.085, right=0.985, top=0.95, bottom=0.145)
for r in R:
    if r[0] not in ('die', 'sram'): continue
    a, b, c, d = map(float, r[3:7]); s = r[0] == 'sram'; ax.add_patch(Rectangle((a, b), c - a, d - b, fc='#eeeeee' if s else 'none', ec='#a8a8a8' if s else INK, lw=0.8, zorder=1))
    if s: ax.text((a + c) / 2, (b + d) / 2, 'SRAM', ha='center', va='center', color=SOFT)
    else: ax.set_xlim(a - 15, c + 15); ax.set_ylim(b - 15, d + 15)
for k, name, c, m, s in K:
    p = [((float(r[3]) + float(r[5])) / 2, (float(r[4]) + float(r[6])) / 2) for r in R if r[0] == k]
    ax.scatter(*zip(*p), s=s, c=c, marker=m, linewidths=0.4, edgecolors='white', label=name, zorder=4 if k == 'slewswap' else 3)
ax.set_aspect('equal'); ax.set_xlabel('x, um'); ax.set_ylabel('y, um'); fig.legend(loc='lower center', bbox_to_anchor=(0.53, 0.035), ncol=2, frameon=False, fontsize=8.5, handletextpad=0.3)
save(fig, 'fig_eco_map_s2b.png', 'Cells the post-route ECO resized or added, p119_final_t1550_s2b, 15.5 ns', T[14:] + ', from the ECO database 57594d68 and eco_chain_s2b_2026-11-17/eco.log')
