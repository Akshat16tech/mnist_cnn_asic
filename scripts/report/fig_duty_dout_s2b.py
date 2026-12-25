"""Setup slack of the SRAM read at 45 and 55 % clock duty, 9 corners."""
import re
from figlib import *
P = 'docs/evidence/sta_host_duty_s2b_2026-11-19/results.txt'; v = {(c, int(d)): float(s) for c, d, s in re.findall(r'(?m)^(\w+)_d(45|55) .*?dout_setup (-?[\d.]+)', read(P))}
C = sorted({c for c, _ in v}, key=lambda c: v[c, 55])
if len(v) != 18 or len(C) != 9: sys.exit('REFUSE: %d values, 18 expected' % len(v))
drop = {round(v[c, 45] - v[c, 55], 4) for c in C}; print('45 minus 55 %:', drop, 'worst', C[0], v[C[0], 55])
if drop != {1.55}: sys.exit('REFUSE: the step is not 1.55 ns at every corner')
fig, a = plt.subplots(figsize=(10, 4.6)); fig.subplots_adjust(left=0.17, right=0.97, top=0.86, bottom=0.25)
for i, c in enumerate(C):
    a.plot([v[c, 55], v[c, 45]], [i, i], color='#c2c2c2', lw=2, zorder=1); a.plot(v[c, 55], i, 'o', color=ORANGE, ms=7); a.plot(v[c, 45], i, 'o', color=BLUE, ms=7)
    a.text(v[c, 55] - 0.12, i, '%.4f' % v[c, 55], ha='right', va='center', fontsize=8); a.text(v[c, 45] + 0.12, i, '%.4f' % v[c, 45], va='center', fontsize=8)
a.set_yticks(range(9), C); a.invert_yaxis(); a.set_xlim(0, 7.2); a.grid(axis='x', color=GRID); a.spines['left'].set_visible(False); a.tick_params(length=0); a.set_xlabel('setup slack from the SRAM outputs to the capture flops, ns')
fig.text(0.01, 0.055, 'Orange: clock high for 55 %% of the period. Blue: 45 %%. The data leaves the SRAM after the falling edge, so 10 %% more high time takes 1.55 ns from every corner.\nThe worst case is %.4f ns at %s with 55 %%. SRAM timing: estimate libraries at SS and FF, the PDK library at TT.' % (v[C[0], 55], C[0]), fontsize=8)
save(fig, 'fig_duty_dout_s2b.png', 'SRAM read against clock duty, ' + LAY, P[14:])
