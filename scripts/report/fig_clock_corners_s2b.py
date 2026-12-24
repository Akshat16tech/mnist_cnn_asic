"""Clock arrival range of flops and SRAM pins at the 9 corners."""
import re
from figlib import *
P = 'docs/evidence/clock_tree_s2b_2026-11-17/run/clock_dataset.txt'
r = re.findall(r'(\w{3}_\w\w_\w+)\s+flops 2753 ([\d.]+)/([\d.]+)/([\d.]+) sram 22 ([\d.]+)/([\d.]+) spread ([\d.]+)', read(P))
if len(r) != 9: sys.exit('REFUSE: %d corners' % len(r))
fig, ax = plt.subplots(figsize=(9, 4.4)); fig.subplots_adjust(left=0.17, right=0.98, top=0.88, bottom=0.17)
for i, (c, a, m, b, s, e, d) in enumerate(r):
    ax.plot([num(a), num(b)], [i - 0.14] * 2, color=BLUE, lw=5, solid_capstyle='butt', label='2,753 flops, tick at the median' if i == 0 else None); ax.plot([num(m)] * 2, [i - 0.3, i + 0.02], color=INK, lw=1.5)
    ax.plot([num(s), num(e)], [i + 0.18] * 2, color=ORANGE, lw=5, solid_capstyle='butt', label='22 SRAM clock pins' if i == 0 else None); ax.text(max(num(b), num(e)) + 0.04, i, 'spread ' + d, va='center', fontsize=8)
ax.set_yticks(range(9), [x[0] for x in r]); ax.invert_yaxis(); ax.set_xlim(0, 3.9); ax.grid(axis='x', color=GRID); ax.set_xlabel('latest clock arrival at the pin, ns after the clk port'); ax.tick_params(length=0); ax.legend(frameon=False, loc='upper left')
save(fig, 'fig_clock_corners_s2b.png', 'Clock arrival and spread over all sinks, ' + LAY, P[14:])
