"""Hold slack at max_ff with one setting of the signoff changed at a time."""
import re
from figlib import *
E = 'docs/evidence/'; A, B, C = E + 'derate_crpr_s2b_2026-11-18/README.md', E + 'closure_tables_s2b_2026-12-27/single_effects.tsv', E + 'sram_breakeven_waivers_s2b_2026-11-17/README.md'
h = next(r for r in table(A, '| Check |', 5) if r[0] == 'hold, max_ff'); d0, rec, d10, off = map(num, h[1:])
S = {(x[0], x[1]): num(x[3]) for x in (l.split('\t') for l in read(B).strip().split('\n')[1:])}
m = re.search(r'([+-][\d.]+), ([+-][\d.]+) and ([+-][\d.]+) ns at \+0\.05, \+0\.10 and \+0\.15 ns', read(C))
if rec != 0.0643 or not m: sys.exit('REFUSE: not the record value, or no SRAM offset values')
R = [('Derate 0 % instead of 5 %', d0), ('Derate 10 % instead of 5 %', d10), ('CRPR off', off), ('Coupling capacitance x 0', S['coupling x0.0', 'max_ff_n40C_1v95']), ('Coupling capacitance x 2', S['coupling x2.0', 'max_ff_n40C_1v95']), ('SRAM hold requirement + 0.15 ns', num(m[3]))]
fig, ax = plt.subplots(figsize=(9, 4.1)); fig.subplots_adjust(left=0.25, right=0.97, top=0.84, bottom=0.27)
for i, (n, v) in enumerate(R):
    print(n, v); c = ORANGE if v < 0 else BLUE; ax.barh(i, v - rec, 0.5, left=rec, color=c, zorder=3)
    ax.text(v + (0.003 if v > rec else -0.003), i, '%+.4f' % v, ha='left' if v > rec else 'right', va='center', bbox=dict(fc='white', ec='none', pad=1))
ax.axvline(rec, color=INK, lw=1); ax.axvline(0, color=SOFT, lw=1, ls=(0, (3, 2)))
ax.text(rec, -0.72, 'record, %+.4f' % rec, ha='center', va='bottom'); ax.text(0, -0.72, 'zero', ha='center', va='bottom', color=SOFT)
ax.set_yticks(range(len(R)), [r[0] for r in R]); ax.set_ylim(len(R) - 0.5, -0.65); ax.set_xlim(-0.085, 0.16); ax.set_xlabel('worst hold slack at max_ff, ns'); ax.tick_params(length=0); ax.spines['left'].set_visible(False)
fig.text(0.01, 0.045, 'Each bar is its own run and starts at the record. The runs were not combined, so the bars do not add up. Orange: hold is violated.\nCoupling x2 at max_ss gives hold %+.4f ns (W-XTALK); this figure is max_ff.' % S['coupling x2.0', 'max_ss_100C_1v60'], fontsize=8)
save(fig, 'fig_hold_effects_s2b.png', 'Hold at max_ff with one setting changed at a time, ' + LAY, 'README.md of derate_crpr_s2b_2026-11-18 and sram_breakeven_waivers_s2b_2026-11-17, single_effects.tsv of closure_tables_s2b_2026-12-27')
