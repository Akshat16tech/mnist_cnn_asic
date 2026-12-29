"""Standard-cell area by RTL module after synthesis with the hierarchy kept."""
import re
from figlib import *
P = 'docs/evidence/area_hier_s2b_2026-12-20/README.md'; t = read(P); s = t[t.index('without submodules:'):t.index('um2 (yosys.log)')]
m = [(a, b) for a, b in re.findall(r'(\w+) (\d[\d,]*\d)', s)]; tot = re.search(r'Total ([\d,]+) um2', t).group(1); w = lambda a, b: num(b) * (5 if a == 'mac_unit' else 1)
if len(m) != 11 or sum(w(a, b) for a, b in m) != num(tot): sys.exit('REFUSE: the modules do not add up to ' + tot)
if '200,353.40 um2' not in read('docs/flow/02_synthesis.md') or '295,468 um2' not in t: sys.exit('REFUSE: an area in the caption is not in its source')
m.sort(key=lambda x: -w(*x)); fig, ax = plt.subplots(figsize=(9, 4.2)); fig.subplots_adjust(left=0.17, right=0.98, top=0.88, bottom=0.17)
ax.barh(range(11), [w(*x) for x in m], 0.55, color=BLUE)
for i, (a, b) in enumerate(m): ax.text(w(a, b) + 500, i, ('5 x ' if a == 'mac_unit' else '') + b, va='center')
ax.set_yticks(range(11), [x[0] for x in m]); ax.invert_yaxis(); ax.set_xlim(0, 56000); ax.set_xticks([]); ax.spines['bottom'].set_visible(False); ax.tick_params(length=0)
fig.text(0.01, 0.05, 'Without submodules and without the SRAMs. Separate run with Yosys 0.65 and the hierarchy kept.\nThe netlist of record, from Yosys 0.46, has 200,353 um2; the final layout has 295,468 um2.', fontsize=8)
save(fig, 'fig_area_blocks_s2b.png', 'Cell area by module after synthesis, um2, %s in total, not the netlist of record' % tot, P[14:] + '; docs/flow/02_synthesis.md')
