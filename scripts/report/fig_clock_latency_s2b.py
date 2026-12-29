"""The clock at the pin, at the flops and at the virtual host clock, max_ss."""
import re
from figlib import *
A, B = 'syn/constraints_t1550.sdc', 'docs/evidence/vclk_host_s2b_2026-11-17/latency.txt'; s, l = read(A), read(B)
T = float(re.search(r'(?m)^create_clock -name clk -period ([\d.]+)', s)[1]); ve, vl = [float(re.search(r'(?m)^set_clock_latency -source -%s\s+([\d.]+)' % k, s)[1]) for k in ('early', 'late')]
m = re.search(r'LAT max_ss_100C_1v60\s+flops (\d+) min ([\d.]+) max ([\d.]+)', l); fe, fl = float(m[2]), float(m[3])
if T != 15.5 or m[1] != '2753': sys.exit('REFUSE: not the period or the flop count of the record')
v = read('docs/evidence/vclk_host_s2b_2026-11-17/README.md'); hs = re.search(r's2b: early ([\d.]+) ns, late ([\d.]+) ns', v); hc = re.search(r'Input setup slack falls by ([\d.]+) ns', v)
ct = re.search(r'Flop clock pins arrive between ([\d.]+) and ([\d.]+) ns', read('docs/evidence/clock_tree_s2b_2026-11-17/README.md'))
if ct is None or float(ct[2]) != fl or abs(float(ct[1]) * 0.95 / 1.05 - fe) > 0.0002: sys.exit('REFUSE: the two arrival records do not agree')
print('s2b host latency', hs[1], hs[2], 'cost', hc[1])
print('period', T, 'flops', fe, fl, 'vclk_host', ve, vl)
R = [('clk pin', 0, INK), ('vclk_host, early', ve, AQUA), ('vclk_host, late', vl, AQUA), ('earliest flop,\nearly derate 0.95', fe, BLUE), ('latest flop,\nlate derate 1.05', fl, BLUE)]
fig, ax = plt.subplots(figsize=(10, 4.6)); fig.subplots_adjust(left=0.17, right=0.98, top=0.88, bottom=0.27)
for i, (n, d, c) in enumerate(R):
    x, y = [-1.5], [0]
    for k in range(2): a = d + k * T; x += [a, a, a + T / 2, a + T / 2]; y += [0, 0.6, 0.6, 0]
    x.append(29); y.append(0); ax.plot(x, [v - i for v in y], color=c, lw=1.6)
    if d: ax.annotate('', (d, 0.3 - i), (0, 0.3 - i), arrowprops=dict(arrowstyle='->', color=SOFT, lw=0.8, shrinkA=0, shrinkB=0)); ax.text(d + 0.25, 0.3 - i, '%.4f ns' % d, va='center')
for k in (0, T): ax.axvline(k, color=GRID, lw=1, zorder=0)
ax.set_yticks([0.3 - i for i in range(5)], [r[0] for r in R]); ax.set_ylim(-4.3, 0.9); ax.set_xlim(-1.5, 29); ax.set_xlabel('time from the rising edge at the clk pin, ns'); ax.tick_params(axis='y', length=0); ax.spines['left'].set_visible(False)
fig.text(0.01, 0.04, 'Period %.1f ns. An SRAM read launches on the falling edge, which leaves %.2f ns to the capturing flop. The SDC uses one early and one late value for vclk_host at every corner.\nThe SDC host latencies are from the 19 ns layout; on s2b they measure %s and %s ns, which costs input setup %s ns (vclk_host_s2b_2026-11-17).\nWith the late derate on both, the flops span %s to %s ns.' % (T, T / 2, hs[1], hs[2], hc[1], ct[1], ct[2]), fontsize=8)
save(fig, 'fig_clock_latency_s2b.png', 'Clock arrival at max_ss against the host clock of the SDC, ' + LAY, A + ', vclk_host_s2b_2026-11-17/latency.txt, clock_tree_s2b_2026-11-17/README.md')
