"""Setup budget outside the block: the SDC of record against the host model."""
import re
from figlib import *
A, B = 'syn/constraints_t1550.sdc', 'docs/evidence/io_budget_host_s2b_2026-11-17/README.md'; s = read(A); H = table(B, '| Liberty |', 3)
T, i, o = [float(re.search(p, s)[1]) for p in (r'(?m)^create_clock -name clk -period ([\d.]+)', r'(?m)^set_input_delay -max ([\d.]+) .*s_awaddr', r'(?m)^set_output_delay -max ([\d.]+)')]
if (T, i, o) != (15.5, 6.0, 6.0) or [h[0] for h in H] != ['ss_100C_1v60', 'tt_025C_1v80', 'ff_n40C_1v95']: sys.exit('REFUSE: not the values of the record')
if max(num(h[k]) for h in H for k in (1, 3)) >= 6: sys.exit('REFUSE: a host value is not under the budget')
fig, ax = plt.subplots(1, 2, figsize=(10, 3.9), sharey=True); fig.subplots_adjust(left=0.17, right=0.98, top=0.82, bottom=0.28, wspace=0.06)
for a, t, r, c in ((ax[0], 'Inputs', i, 1), (ax[1], 'Outputs', o, 3)):
    for k, (n, v) in enumerate([('SDC of record, all corners', r)] + [('host model, ' + h[0], num(h[c])) for h in H]):
        print(t, n, v); a.barh(k, v, 0.5, color='#8a8a8a' if k == 0 else BLUE); a.barh(k, T - v, 0.5, left=v, color=GRID); a.text(v + 0.2, k, '%s ns outside' % (('%.1f' if k == 0 else '%.4f') % v), va='center')
    a.set_title(t); a.set_xlim(0, T); a.set_xlabel('ns of the %.1f ns period' % T); a.tick_params(axis='y', length=0); a.spines['left'].set_visible(False)
ax[0].set_yticks(range(4), ['SDC of record, all corners'] + ['host model, ' + h[0] for h in H]); ax[0].set_ylim(3.6, -0.6)
fig.text(0.01, 0.05, 'Max delay outside the block. Clock insertion and uncertainty are not drawn. The host model is a flop on the same clock tree with 100 um of met2.\nThe SDC budget of %.1f ns is wider than the host model at every corner.' % i, fontsize=8)
save(fig, 'fig_io_budget_s2b.png', 'Setup time given to the host, ' + LAY, A + ', io_budget_host_s2b_2026-11-17/README.md')
