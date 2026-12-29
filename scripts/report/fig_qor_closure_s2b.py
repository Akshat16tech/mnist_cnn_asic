"""Setup, hold, antenna, area and power from the 19 ns signoff layout to s2b, from analysis/qor/qor.csv."""
import csv, io
from figlib import *
P = 'analysis/qor/qor.csv'; a = {x['run']: x for x in csv.DictReader(io.StringIO(read(P)))}
R = [('p63_19ns_eco', '19 ns layout after its ECO'), ('p81_19ns_base', 'base run for the next change'), ('p82_19ns_iomodel', 'input delays from the clock tree'), ('p83_19ns_axireg', 'AXI write path registered'), ('p85b_19ns_die1900', 'die 1,900 um wide'), ('p85b_19ns_die1750', 'die 1,750 um wide'), ('p87_19ns_ring_c40', 'SRAM ring, 40 um channels'), ('p87_19ns_ring_c60', 'SRAM ring, 60 um channels'), ('p89_19ns_ring_c40', '40 um ring, macros moved'), ('p89_19ns_ring_c40h10', 'macro halo 20 to 10 um'), ('p90_19ns_ring_c40h10_ant', 'antenna ECO'), ('p98_19ns_ring_c40h10_clk43', 'clk pin above the root buffer'), ('p119_final_t1550', 'flow run at 15.5 ns'), ('p119_final_t1550_s2b', 'post-route ECO, layout of record')]
K = [('setup_ws_ns', 'Setup, ns', '%+.4f', 1), ('hold_ws_ns', 'Hold, ns', '%+.4f', 1), ('antenna_nets', 'Antenna nets', '%d', 1), ('stdcell_area_um2', 'Cell area, um2', '{:,.0f}', 1), ('power_total_w', 'Power, mW', '%.2f', 1000)]
if any(a[r]['tr_drc'] != '0' or not all(a[r][k[0]] for k in K) for r, _ in R) or [a[r]['clock_ns'] for r, _ in R] != ['19'] * 12 + ['15.5'] * 2 or list(a)[-1] != R[-1][0]: sys.exit('REFUSE: a run is missing, has routing violations or another period')
fig, ax = plt.subplots(1, 5, figsize=(11, 5.6), sharey=True); fig.subplots_adjust(left=0.232, right=0.985, top=0.85, bottom=0.13, wspace=0.12)
for b, (k, t, f, m) in zip(ax, K):
    v = [float(a[r][k]) * m for r, _ in R]; lo = 0 if k != 'hold_ws_ns' else -0.07; hi = max(v) * 1.62; bad = k == 'hold_ws_ns'
    b.barh(range(len(R)), v, 0.6, color=[ORANGE if i > 11 else BLUE for i in range(len(R))]); b.set_xlim(lo, hi); b.set_xticks([]); b.spines['bottom'].set_visible(False); b.spines['left'].set_position(('data', 0)); b.set_title(t); b.tick_params(length=0)
    for i, x in enumerate(v): b.text(max(x, 0) + (hi - lo) * 0.02, i, f.format(x) if '{' in f else f % x, va='center', fontsize=7.5)
ax[0].set_yticks(range(len(R)), [n for _, n in R], fontsize=8); ax[0].set_ylim(len(R) - 0.4, -0.6)
fig.text(0.01, 0.915, 'Blue: 19 ns. Orange: 15.5 ns. Each row is one run, in the order of the file.', fontsize=8.5, color=SOFT)
fig.text(0.01, 0.045, 'Worst slack over the 9 corners. Power is the max_ff corner at default activity. Antenna: nets over the limit. The two runs with negative hold did not pass signoff.\nLeft out: p85b_19ns_die1650, stopped at placement; p91, the repeat of the 10 um halo run; r19 and r19_eco, rebuilds of the 19 ns layout.', fontsize=7.5)
save(fig, 'fig_qor_closure_s2b.png', 'QoR from the 19 ns layout to s2b, 15.5 ns', P)
