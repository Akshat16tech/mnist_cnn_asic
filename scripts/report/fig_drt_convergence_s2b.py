"""Detailed routing violations after each iteration, post-route ECO of s2b."""
import re
from figlib import *
P = 'docs/evidence/eco_chain_s2b_2026-11-17/eco.log'; a = [int(x) for x in re.findall(r'Number of violations = (\d+)', read(P))]; w = [[]]
for x in a:
    w[-1].append(x)
    if x == 0: w.append([])
v = w[0]
if len(w) != 4 or w[3] or len(v) != 7 or v[0] != 14618: sys.exit('REFUSE: unexpected violation counts %s' % w)
fig, ax = plt.subplots(figsize=(9, 3.6)); fig.subplots_adjust(left=0.09, right=0.98, top=0.86, bottom=0.27)
ax.bar(range(len(v)), v, 0.55, color=BLUE)
for i, x in enumerate(v): ax.text(i, x + max(v) * 0.015, format(x, ','), ha='center')
ax.set_xticks(range(len(v))); ax.tick_params(length=0); ax.set_xlabel('iteration'); ax.set_ylabel('violations')
fig.text(0.01, 0.065, 'Iteration 0 is the first pass. Two antenna repair passes follow; they start at %s and %s violations and also end at 0.' % (format(w[1][0], ','), w[2][0]), fontsize=8)
save(fig, 'fig_drt_convergence_s2b.png', 'Detailed routing violations of the post-route ECO, ' + LAY, P[14:])
