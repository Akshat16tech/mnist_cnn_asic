"""Clocks in each controller state over one inference."""
from figlib import *
P = 'docs/evidence/fsm_phase_clocks_s2b_2026-11-21/README.md'; r = [x for x in table(P, '| State |', 10) if x[2]][:8]
fig, ax = plt.subplots(figsize=(9, 3.9)); fig.subplots_adjust(left=0.1, right=0.98, top=0.87, bottom=0.2)
for i, (n, a, c) in enumerate(r): ax.barh(i, num(c), 0.55, left=num(a), color=BLUE); ax.text(min(num(a) + num(c), 347627) + 3500, i, c + ' clocks', va='center')
ax.set_yticks(range(8), [x[0] for x in r]); ax.invert_yaxis(); ax.set_xlim(0, 400000); ax.set_xticks([num(x[1]) for x in r if num(x[2]) > 20000] + [347628], [x[1] for x in r if num(x[2]) > 20000] + ['      347,628'], fontsize=7.5); ax.grid(axis='x', color=GRID); ax.tick_params(length=0); ax.set_xlabel('clock after the start write')
save(fig, 'fig_cycle_schedule_s2b.png', 'Clocks per controller state, one inference, RTL of record (s2b)', P[14:] + ' (Icarus, image 340)')
