"""Clock edge at which rst_synced falls, for 23 release times of rst."""
import csv
from figlib import *
P = 'docs/evidence/reset_sweep_s2b_2026-12-25/sweep.csv'; R = list(csv.DictReader(read(P).splitlines()))
if len(R) != 23: sys.exit('REFUSE: %d rows' % len(R))
fig, ax = plt.subplots(2, 1, figsize=(10, 5.0)); fig.subplots_adjust(left=0.09, right=0.98, top=0.86, bottom=0.21, hspace=0.75)
for a, c in zip(ax, ('min_ff_n40C_1v95', 'max_ss_100C_1v60')):
    q = sorted((r for r in R if r['corner'] == c), key=lambda r: float(r['release_ns']))
    for i, r in enumerate(q):
        s = r['ff1_at_edges_1_to_5']; e = int(r['rst_synced_falls_at_edge'])
        if s != ('x' if s[0] == 'x' else '1') * (e - 1) + '0' * (6 - e): sys.exit('REFUSE: %s' % r)
        k = ORANGE if s[0] == 'x' else BLUE; a.plot([i, i], [0, e], color=k, lw=1.6); a.plot(i, e, 'o', color=k, ms=8)
        if s[0] == 'x': a.text(i + 0.14, 1, 'x', va='center', fontsize=9)
    a.set_xticks(range(len(q)), [r['release_ns'] for r in q]); a.set_yticks([1, 2], ['edge 1', 'edge 2']); a.set_ylim(0, 2.45); a.set_xlim(-0.6, 13.6); a.grid(axis='y', color=GRID); a.tick_params(length=0); a.set_title('%s, %d runs' % (c, len(q))); a.set_xlabel('rst falls this long after a rising clock edge at the port, ns (not to scale)', fontsize=8)
n = sum(r['ff1_at_edges_1_to_5'][0] == 'x' for r in R)
fig.text(0.01, 0.05, 'A dot marks the first clock edge after which rst_synced is 0. Orange: rst_synced is x after edge 1 and 0 after edge 2, %d of 23 runs. The x comes with violation reports\nthat this simulator raises wrongly (W-GLS-RST), so the figure shows the clock edge and not that recovery and removal are met. In all 23 runs rst_synced is 0 from edge 2 on.' % n, fontsize=8)
save(fig, 'fig_rst_release_s2b.png', 'End of reset against the release time, SDF simulation, ' + LAY, P[14:])
