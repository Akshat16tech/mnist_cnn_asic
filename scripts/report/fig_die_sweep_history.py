"""Global-route overflow and demand against die size, 9 and 11 macros, September 2026 trials."""
import re
from figlib import *
E = 'docs/evidence/'; A, B, C, W = 'floorplan_2026-09-25/src/sweep1_d63dda5.log', 'floorplan_2026-09-25/src/sweep2_2481a71.log', 'floorplan_2026-09-26/src/sweep5_chain.log', 'weights_sram_2026-09-26/summary.txt'
def runs(p):
    r = {}
    for l in read(E + p).split('\n'):
        m = re.match(r'(\S+) (netlist|resolved|Total) +(.*)', l)
        if m: r.setdefault(m[1], {})[m[2]] = m[3]
    return {k: (int(re.search(r'die(\d+)', k + 'die2200')[1]), v.get('resolved', ''), v.get('netlist', ''), int(v['Total'].split()[1]), int(v['Total'].split('/')[-1])) for k, v in r.items()}
n9 = [v for p in (A, B) for v in runs(p).values() if "DENSITY_PCT': 40," in v[1]]; n11 = [v for k, v in runs(C).items() if k.startswith('w11_')]
w = read(E + W); d9, d11 = re.search(r'GRT demand +([\d,]+) +([\d,]+)', w).groups(); o9, o11 = re.search(r'GRT overflow \(total\) +([\d,]+) +([\d,]+)', w).groups()
if [v[0] for v in n9] != [2200, 2400, 2600] or [v[0] for v in n11] != [2200, 2300, 2400] or n9[-1][3:] != (num(d9), num(o9)) or {v[2][:8] for v in n9} != {'cb9a875a'} or {v[2][:8] for v in n11} != {'a44935c1'}: sys.exit('REFUSE: unexpected runs %s %s' % (n9, n11))
n11.append((2600, '', '', int(num(d11)), int(num(o11))))
fig, ax = plt.subplots(1, 2, figsize=(9, 4.1)); fig.subplots_adjust(left=0.09, right=0.97, top=0.8, bottom=0.25, wspace=0.25)
for a, k, t in ((ax[0], 4, 'Overflow, total'), (ax[1], 3, 'Demand, total')):
    for v, c, n in ((n9, ORANGE, '9 macros, weights in logic'), (n11, BLUE, '11 macros, weights in SRAM')):
        a.plot([x[0] for x in v], [x[k] for x in v], '-o', color=c, lw=2, ms=6, label=n)
        for x in v: a.annotate(format(x[k], ','), (x[0], x[k]), (0, 8), textcoords='offset points', ha='center', fontsize=8)
    a.set_title(t); a.set_xticks([2200, 2300, 2400, 2600]); a.set_xlabel('square die side, um'); a.grid(axis='y', color=GRID); a.set_xlim(2140, 2660); a.set_ylim(0 if k == 3 else -1200, max(x[k] for x in n9) * 1.18); a.yaxis.set_major_formatter(lambda v, _: format(int(v), ',') if v >= 0 else ''); a.tick_params(length=0)
ax[1].legend(frameon=False, loc='center left', fontsize=8)
fig.text(0.01, 0.055, 'Global-route probe of 5 iterations after clock tree synthesis, placement density 40 %. History: neither netlist is the one of the layout of record.\n9 macros: netlist cb9a875a, 25 September 2026. 11 macros: netlist a44935c1, 26 September 2026.', fontsize=7.5)
save(fig, 'fig_die_sweep_history.png', 'Die sweep with 9 and with 11 SRAM macros, September 2026', ', '.join((A.replace('src/', ''), B.split('/')[-1], C.replace('src/', ''), W)))
