"""Hold cells by capturing block and by the flow step that added them."""
import re
from figlib import *
P = 'docs/evidence/hold_cells_s2b_2026-11-18/README.md'; t = read(P); g = lambda p: re.search(p, t).group(1)
b = [('u_conv', g(r'u_conv ([\d,]+), u_fsm')), ('u_fsm', g(r'u_fsm (\d+)')), ('nets with no RTL name', g(r'unnamed nets (\d+)')), ('u_axi', g(r'u_axi (\d+)')), ('u_fc', g(r'u_fc (\d+)')), ('SRAM buffers', g(r'SRAM buffers (\d+)'))]
s = [('after CTS, step 36', g(r'([\d,]+) were inserted at flow step 36')), ('after global route, step 43', g(r'and (\d+) at step 43'))]; tot = g(r'has ([\d,]+) hold cells')
if not sum(num(x[1]) for x in b) == sum(num(x[1]) for x in s) == num(tot): sys.exit('REFUSE: the groups do not add up to ' + tot)
fig, ax = plt.subplots(2, 1, figsize=(9, 4.3), sharex=True, height_ratios=(6, 2)); fig.subplots_adjust(left=0.22, right=0.96, top=0.84, bottom=0.09, hspace=0.35)
for a, d, n, c in ((ax[0], b, 'Block of the capturing flop', BLUE), (ax[1], s, 'Flow step that added the cell', AQUA)):
    a.barh([x[0] for x in d], [num(x[1]) for x in d], 0.55, color=c); a.invert_yaxis(); a.set_title(n); a.set_xticks([]); a.spines['bottom'].set_visible(False); a.tick_params(length=0)
    for i, x in enumerate(d): a.text(num(x[1]) + 20, i, x[1], va='center')
save(fig, 'fig_hold_groups_s2b.png', 'The %s hold cells, max_ff, ' % tot + LAY, P[14:])
