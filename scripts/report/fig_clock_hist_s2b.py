"""Histogram of clock arrival at flops and SRAM clock pins, max_ss and max_ff."""
from figlib import *
D = 'docs/evidence/vclk_host_s2b_2026-11-17/record/'; fig, ax = plt.subplots(2, 2, figsize=(9, 4.4), sharex='col', height_ratios=(3, 1)); fig.subplots_adjust(left=0.08, right=0.98, top=0.84, bottom=0.16, hspace=0.12, wspace=0.14)
for k, c in enumerate(('max_ss_100C_1v60', 'max_ff_n40C_1v95')):
    w = [l.split() for l in read(D + c + '.sinks').split('\n') if l.strip()]; f = [float(x[2]) for x in w if x[0] == 'F']; s = [float(x[2]) for x in w if x[0] != 'F']
    if (len(f), len(s)) != (2753, 22): sys.exit('REFUSE: %d flops and %d SRAM pins' % (len(f), len(s)))
    lo = min(f + s); st = (max(f + s) - lo) / 24; b = [lo + st * i for i in range(25)]
    for a, v, col, n in ((ax[0][k], f, BLUE, '2,753 flops'), (ax[1][k], s, ORANGE, '22 SRAM clock pins')): a.hist(v, b, color=col, edgecolor='white', lw=1); a.set_ylim(0, a.get_ylim()[1] * 1.45 if n[0:2] == '22' else None); a.text(0.02, 0.82, n, transform=a.transAxes); a.tick_params(length=0)
    ax[0][k].set_title(c); ax[1][k].set_xlabel('latest clock arrival, ns after the clk port')
ax[0][0].set_ylabel('pins'); ax[1][0].set_ylabel('pins')
save(fig, 'fig_clock_hist_s2b.png', 'Clock arrival at flops and at SRAM clock pins, ' + LAY, D[14:] + '*.sinks')
