"""Cells of the final layout by kind."""
import re
from figlib import *
A, B = 'docs/evidence/via_counts_s2b_2026-11-18/count.txt', 'docs/evidence/power_breakdown_s2b_2026-11-18/groups.txt'
C = 'docs/evidence/eco_map_s2b_2026-12-27/cells.tsv'; e = [l.split('\t')[0] for l in read(C).split('\n')]; eco = e.count('pinbuf') + e.count('slewbuf')
t = read(A); tot = int(re.search(r'components: (\d+)', t).group(1)); c = {k: int(v) for k, v in re.findall(r"'(diode|decap|fill|tap|other)': (\d+)", t)}
g = {x[0]: int(x[1]) for x in (re.split(r'\s{2,}', l.strip()) for l in read(B).split('\n')) if len(x) > 1 and x[1].isdigit()}
if sum(c.values()) != tot or g['total'] != tot: sys.exit('REFUSE: the counts do not add up')
p = [('decap', c['decap']), ('fill', c['fill']), ('tap', c['tap']), ('all other cells', c['other']), ('antenna diodes', c['diode'])]
q = [('hold cells', g['inserted hold']), ('fanout buffers', g['inserted fanout']), ('long-wire buffers', g['inserted wire']), ('clock tree, leaf level', g['clock tree leaf']), ('capacitance buffers', g['inserted max_cap']), ('ECO buffers', eco), ('SRAMs', g['sram'])]
fig, ax = plt.subplots(1, 2, figsize=(9, 3.6)); fig.subplots_adjust(left=0.13, right=0.98, top=0.76, bottom=0.12, wspace=0.55)
for a, d, n, col in ((ax[0], p, 'All cells', BLUE), (ax[1], q, 'Some of the other cells', AQUA)):
    a.barh([x[0] for x in d], [x[1] for x in d], 0.55, color=col); a.invert_yaxis(); a.set_title(n); a.set_xlim(0, d[0][1] * 1.25); a.set_xticks([]); a.spines['bottom'].set_visible(False); a.tick_params(length=0)
    for i, x in enumerate(d): a.text(x[1] + d[0][1] * 0.015, i, format(x[1], ','), va='center')
n = c['tap'] + c['diode'] + c['other'] - g['sram']; fig.text(0.01, 0.875, '%s standard cells and %d SRAMs without decap and fill; the %s taps are in that count' % (format(n, ','), g['sram'], format(c['tap'], ',')), fontsize=8.5, color=SOFT)
if eco != 194 or e.count('slewbuf') != g['inserted eco_']: sys.exit('REFUSE: %d ECO buffers, not 194' % eco)
if n != 47448: sys.exit('REFUSE: %d standard cells, not 47,448' % n)
save(fig, 'fig_cell_mix_s2b.png', 'The %s cells of the final layout, ' % format(tot, ',') + LAY, A[14:] + ', ' + B[14:] + ', ' + C[14:])
