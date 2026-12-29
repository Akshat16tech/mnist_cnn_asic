"""Slew at the 220 SRAM address pins at max_ss, before and after the last two ECO rounds."""
import re
from figlib import *
A, B = 'docs/evidence/final_layout_p119_t1550_2026-10-29/signoff_sta/max_ss_100C_1v60_checks.rpt', 'docs/evidence/sram_breakeven_waivers_s2b_2026-11-17/slew/max_ss_100C_1v60.log'
v = [[float(x) for x in re.findall(r'^\S+/addr[01]\[\d\]\s+0\.0400*\s+([\d.]+)\s+-[\d.]+ \(VIOLATED\)', read(p), re.M)] for p in (A, B)]; over = [sum(x > 0.077 for x in w) for w in v]
if [len(w) for w in v] != [220, 220] or over != [201, 0] or ['%.4f' % max(w) for w in v] != ['0.3837', '0.0689']: sys.exit('REFUSE: %s pins, %s over 0.077 ns' % ([len(w) for w in v], over))
fig, ax = plt.subplots(2, 1, figsize=(9, 5), sharex=True); fig.subplots_adjust(left=0.08, right=0.98, top=0.84, bottom=0.19, hspace=0.42)
for a, w, n, t, c in zip(ax, v, over, ('After ECO pass 4', 'After s2b, the layout of record'), (ORANGE, BLUE)):
    a.hist(w, bins=[i / 200 for i in range(81)], color=c, edgecolor='white', linewidth=0.4); a.set_title('%s: %d of 220 pins over 0.077 ns, slew %.4f to %.4f ns' % (t, n, min(w), max(w))); a.set_ylabel('pins'); a.tick_params(length=0); a.grid(axis='y', color=GRID)
    for x in (0.04, 0.077): a.axvline(x, color=INK, lw=1, ls=':')
for a in ax: a.text(0.037, a.get_ylim()[1] * 0.93, '0.040,\nend of\nvendor\ntable', ha='right', va='top', fontsize=7.5, linespacing=1.15)
ax[1].text(0.08, ax[1].get_ylim()[1] * 0.93, '0.077, ECO target', va='top', fontsize=8)
ax[1].set_xlim(0, 0.4); ax[1].set_xlabel('slew at the pin, ns, 0.005 ns bins')
fig.text(0.01, 0.05, 'max_ss, 100 C, 1.60 V, max extraction. Between the two: 193 address drivers upsized (s1) and 121 address buffers added (s2b). The two pin axes differ.', fontsize=8)
save(fig, 'fig_addr_slew_s2b.png', 'Slew at the 220 SRAM address pins before and after the address-pin ECO', A[14:] + '; ' + B[14:])
