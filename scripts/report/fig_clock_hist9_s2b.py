"""Histogram of clock arrival at flops and SRAM clock pins, one panel for each of the 9 signoff corners."""
import re, statistics
from figlib import *
D, T, W = 'docs/evidence/vclk_host_s2b_2026-11-17/record/', 'docs/evidence/clock_tree_s2b_2026-11-17/run/clock_dataset.txt', 0.025
rec = {m[1]: [float(x) for x in m.groups()[1:]] for m in re.finditer(r'(?m)^(\w+)\s+flops 2753 ([\d.]+)/([\d.]+)/([\d.]+) sram 22 ([\d.]+)/([\d.]+) spread ([\d.]+)', read(T))}
fig, ax = plt.subplots(3, 3, figsize=(10, 6.6), sharey=True, sharex='row')
fig.subplots_adjust(left=0.07, right=0.985, top=0.87, bottom=0.12, hspace=0.5, wspace=0.07)
for r, v in enumerate(('ss_100C_1v60', 'tt_025C_1v80', 'ff_n40C_1v95')):
    for k, q in enumerate(('min', 'nom', 'max')):
        c, a = q + '_' + v, ax[r][k]; w = [l.split() for l in read(D + c + '.sinks').split('\n') if l.strip()]
        f = sorted(float(x[2]) for x in w if x[0] == 'F'); s = sorted(float(x[2]) for x in w if x[0] != 'F')
        got = [f[0], statistics.median(f), f[-1], s[0], s[-1], max(f + s) - min(f + s)] if len(f) == 2753 and len(s) == 22 else []
        if c not in rec or len(got) != 6 or any(abs(x - y) > 0.00011 for x, y in zip(got, rec[c])): sys.exit('REFUSE: %s differs from the dataset: %s against %s' % (c, got, rec.get(c)))
        lo = int(min(f + s) / W) * W; b = [lo + W * i for i in range(int((max(f + s) - lo) / W) + 2)]
        a.hist(f, b, color=BLUE, edgecolor='white', lw=1); a.set_title(c); a.tick_params(length=0); a.yaxis.grid(True, color=GRID, lw=0.8)
        a.plot(s, [-0.055] * 22, '|', color=ORANGE, ms=9, mew=1.6, transform=a.get_xaxis_transform(), clip_on=False)
        a.set_title('spread %.4f ns' % got[5], loc='right', fontsize=8.5, color=SOFT); a.tick_params(axis='x', pad=11)
    ax[r][0].set_ylabel('flops per 0.025 ns')
for a in ax[2]: a.set_xlabel('latest clock arrival, ns after the clk port')
fig.text(0.07, 0.915, 'Bars: the 2,753 flops.', color=INK, fontsize=8.5); fig.text(0.215, 0.915, '|', color=ORANGE, fontsize=11, weight='bold'); fig.text(0.226, 0.915, 'the 22 SRAM clock pins. The spread is over all 2,775 sinks. Each row has its own time axis.', fontsize=8.5)
save(fig, 'fig_clock_hist9_s2b.png', 'Clock arrival at the 9 signoff corners, ' + LAY, D[14:] + '*.sinks, checked against ' + T[14:])
