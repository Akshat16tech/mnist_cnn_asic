"""Worst slack of every endpoint, by path group: setup at max_ss, hold at max_ff."""
import math
from figlib import *
E = 'docs/evidence/slack_endpoints_s2b_2026-12-29/'; G = 'docs/evidence/path_groups_s2b_2026-11-18/table.txt'; t = read(G).split('\n')
N = {'reg2reg': 'register to register', 'sram2reg': 'SRAM to register', 'reg2sram': 'register to SRAM', 'in2reg': 'input to register', 'reg2out': 'register to output'}
def group(s, e):
    a = 'sram' if 'u_sram/' in s else 'reg' if '/' in s else 'in'; b = 'sram' if 'u_sram/' in e else 'reg' if '/' in e else 'out'; return a + '2' + b
fig, ax = plt.subplots(5, 2, figsize=(9, 6.6), sharex='col'); fig.subplots_adjust(left=0.03, right=0.98, top=0.87, bottom=0.14, hspace=0.75, wspace=0.08)
for j, (f, side, head, w, c) in enumerate((('ends_max_ss_100C_1v60_max.tsv', 'max', 'Setup at max_ss, 100 C, 1.60 V', 0.25, BLUE), ('ends_max_ff_n40C_1v95_min.tsv', 'min', 'Hold at max_ff, -40 C, 1.95 V', 0.05, AQUA))):
    r = [l.split('\t') for l in read(E + f).split('\n') if l]; d = {}
    for v, s, e in r: d.setdefault(group(s, e), []).append(float(v))
    want = {l.split()[0]: float(l.split()[3]) for l in t if len(l.split()) == 6 and l.split()[1:3] == [side, '1']}; worst = min(map(min, d.values()))
    print(side, {k: (len(v), '%.4f' % min(v)) for k, v in d.items()}, 'median %.4f, below 0.5 ns %d, below 1 ns %d' % (sorted(float(x[0]) for x in r)[len(r) // 2], sum(float(x[0]) < 0.5 for x in r), sum(float(x[0]) < 1 for x in r)))
    if len(r) != 3102 or set(d) - set(N) or abs(worst - want['all']) > 0.00006 or any(min(d[k]) < want[k] - 0.00006 for k in d): sys.exit('REFUSE: not 3,102 endpoints in 5 groups, or the worst slack differs from table.txt')
    top = 2 if side == 'min' else math.ceil(max(map(max, d.values()))); off = [k for k in d for x in d[k] if x > top]; bins = [i * w for i in range(int(round(top / w)) + 1)]
    if off != ['sram2reg'] * (8 if side == 'min' else 0): sys.exit('REFUSE: other slacks are off the axis')
    for a, k in zip(ax[:, j], N):
        v = d.get(k, []); a.hist(v, bins=bins, color=c); a.set_yticks([]); a.spines['left'].set_visible(False); a.set_xlim(0, top); a.tick_params(length=0)
        a.set_title('%s: %s' % (N[k], '{:,} endpoints, worst {:+.4f} ns{}'.format(len(v), min(v), ', off the axis' if min(v) > top else '') if v else 'worst path of no endpoint'), fontsize=8.5)
    ax[4, j].set_xlabel('worst slack at the endpoint, ns, %g ns bins' % w); fig.text((0.03, 0.525)[j], 0.915, head, fontsize=9.5)
fig.text(0.01, 0.038, 'Each of the 3,102 endpoints is counted once, in the group of its worst path. Every row has its own height scale. Max extraction, SRAM library TT.', fontsize=8)
save(fig, 'fig_endpoint_slack_s2b.png', 'Slack at every endpoint, ' + LAY, E[14:] + '; ' + G[14:])
