import sys, re, os, hashlib
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.patches import Patch
plt.rcParams['font.family'] = 'DejaVu Sans'
E, out = sys.argv[1:3]
sh = lambda p: hashlib.sha256(open(p, 'rb').read()).hexdigest()[:16]
T = [l.split('\t') for l in open(os.path.join(E, 'table.tsv')).read().strip().split('\n')]
hdr, T = T[0], T[1:]
if not hdr[:7] == ['cell', 'type', 'max_ss_delay_ns', 'min_ff_delay_ns', 'hold_endpoints_min_ff', 'first_endpoint', 'class']: sys.exit('STOP: table.tsv header %s' % hdr)
cells = [dict(cell=r[0], type=r[1], ss=float(r[2]), ff=float(r[3]), nep=int(r[4]), first=r[5], cls=r[6]) for r in T]
P = [l.split('\t') for l in open(os.path.join(E, 'paths.tsv')).read().strip().split('\n')]
ph, P = P[0], [dict(zip(P[0], r)) for r in P[1:]]
def one(corner, query, endpoint):
    rs = [r for r in P if r['corner'] == corner and r['query'] == query and r['startpoint'] == 's_awvalid']
    if not len(rs) == 1: sys.exit('STOP: %d rows for %s %s, want 1' % (len(rs), corner, query))
    if not rs[0]['endpoint'] == endpoint: sys.exit('STOP: %s %s ends at %s, want %s' % (corner, query, rs[0]['endpoint'], endpoint))
    return rs[0]
H = one('min_ff_n40C_1v95', 'awvalid_hold', '_28529_')
S = one('max_ss_100C_1v60', 'awvalid_setup', '_28580_')
f = lambda r, k: float(r[k])
chk = open(os.path.join(E, 'check.txt')).read()
got = lambda pat: float(re.search(pat + r'\s+got (-?[\d.]+)', chk).group(1))
own_ss = sum(x['ss'] for x in cells if x['cls'] == 'OWN'); sh_ss = sum(x['ss'] for x in cells if x['cls'] == 'SHARED')
first29 = [x for x in cells if x['first'] == '_28529_/D']
C = [('OWN sum max_ss vs check.txt', own_ss, got('CHECK max_ss OWN sum')), ('SHARED sum max_ss vs check.txt', sh_ss, got('CHECK max_ss SHARED sum')),
     ('9-cell sum max_ss vs paths.tsv', own_ss + sh_ss, f(S, 'hold_cell_sum_ns')), ('capture latency max_ss vs check.txt', f(S, 'capture_latency_ns'), got('CHECK max_ss s_awvalid setup capture latency')),
     ('cells on the max_ss path', len(cells), int(S['hold_cells'])), ('count only: first endpoint _28529_ vs hold query', len(first29), int(H['hold_cells']))]
bad = 0
for n, a, b in C:
    ok = abs(a - b) < 0.00015; bad += 0 if ok else 1; print('CONTROL %-42s %.4f vs %.4f %s' % (n, a, b, 'OK' if ok else 'DIFF'))
if bad: sys.exit('STOP: %d control(s) differ' % bad)
ff29 = sum(x['ff'] for x in first29)
print('HOLD min_ff -> _28529_: hold cells %.4f (table min_ff delays of %s: %.4f), capture latency %.4f, slack %.4f' % (f(H, 'hold_cell_sum_ns'), ','.join(x['cell'] for x in first29), ff29, f(H, 'capture_latency_ns'), f(H, 'slack_ns')))
print('SETUP max_ss -> _28580_: hold cells %.4f = shared %.4f + own %.4f, capture latency %.4f, slack %.4f' % (f(S, 'hold_cell_sum_ns'), sh_ss, own_ss, f(S, 'capture_latency_ns'), f(S, 'slack_ns')))
ink, muted, grid = '#1f1f1d', '#52514e', '#e6e5e1'; cl, csh, cown, cin, chd = '#2a78d6', '#eb6834', '#1baf7a', '#9b9a96', '#b8336a'
fig, ax = plt.subplots(figsize=(12.5, 6.2))
yH, yS = 1.5, 0.0
ax.barh(yH + 0.22, f(H, 'capture_latency_ns'), height=0.38, color=cl, edgecolor='white', linewidth=2)
ax.text(f(H, 'capture_latency_ns') + 0.08, yH + 0.22, 'capture clock latency at _28529_/CLK %.4f' % f(H, 'capture_latency_ns'), va='center', fontsize=8.5, color=ink)
ax.barh(yH - 0.22, f(H, 'input_delay_ns'), height=0.38, color=cin, edgecolor='white', linewidth=2)
ax.barh(yH - 0.22, f(H, 'hold_cell_sum_ns'), left=f(H, 'input_delay_ns'), height=0.38, color=chd, edgecolor='white', linewidth=2)
ax.text(f(H, 'input_delay_ns') + f(H, 'hold_cell_sum_ns') + 0.08, yH - 0.22, 'input delay %.1f + %d hold cells %.4f' % (f(H, 'input_delay_ns'), int(H['hold_cells']), f(H, 'hold_cell_sum_ns')), va='center', fontsize=8.5, color=ink)
ax.barh(yS + 0.22, f(S, 'capture_latency_ns'), height=0.38, color=cl, edgecolor='white', linewidth=2)
ax.text(f(S, 'capture_latency_ns') + 0.08, yS + 0.22, 'capture clock latency at _28580_/CLK %.4f' % f(S, 'capture_latency_ns'), va='center', fontsize=8.5, color=ink)
ax.barh(yS - 0.22, sh_ss, height=0.38, color=csh, edgecolor='white', linewidth=2)
ax.barh(yS - 0.22, own_ss, left=sh_ss, height=0.38, color=cown, edgecolor='white', linewidth=2)
ax.text(sh_ss + own_ss + 0.08, yS - 0.22, '%d hold cells %.4f = shared %.4f + own %.4f' % (len(cells), sh_ss + own_ss, sh_ss, own_ss), va='center', fontsize=8.5, color=ink)
ax.set_yticks([yH, yS]); ax.set_yticklabels(['hold check\nmin_ff_n40C_1v95\n-> _28529_/D\nslack %+.4f' % f(H, 'slack_ns'), 'setup check\nmax_ss_100C_1v60\n-> _28580_/D\nslack %+.4f' % f(S, 'slack_ns')], fontsize=8.5)
ax.set_xlabel('ns', color=ink); ax.grid(axis='x', color=grid, lw=0.8); ax.set_axisbelow(True)
for s in ('top', 'right'): ax.spines[s].set_visible(False)
ax.set_xlim(0, f(S, 'hold_cell_sum_ns') * 1.75)
ax.legend(handles=[Patch(color=cl, label='capture clock latency'), Patch(color=cin, label='SDC input delay (hold check)'), Patch(color=chd, label='hold cells on the _28529_ hold path'), Patch(color=csh, label='SHARED hold cells: also on other input hold paths'), Patch(color=cown, label='OWN hold cell: only endpoint is _28580_/D')], frameon=False, loc='upper right', fontsize=8.5)
ax.set_title('At min_ff the hold cells (%.4f ns) roughly match the capture latency (%.4f ns); at max_ss the same kind of cells cost %.4f ns on the setup path' % (f(H, 'hold_cell_sum_ns'), f(H, 'capture_latency_ns'), f(S, 'hold_cell_sum_ns')), fontsize=9.5, loc='left', color=ink)
fig.suptitle('C19  Input s_awvalid: hold-fix cells against the capture clock latency (paths.tsv rows %s and %s)' % ('min_ff awvalid_hold', 'max_ss awvalid_setup'), fontsize=12, x=0.01, ha='left', color=ink)
fig.text(0.01, 0.01, 'The input delay is set at the port with no clock latency modelled, while the capture flops sit behind the propagated clock tree; hold repair adds delay cells to cover that latency at the fast corner.\n'
         'table.tsv lists %d of the 9 cells with first endpoint _28529_/D (%s), table min_ff delays summing to %.4f ns;\nthe hold query counts %s hold cells on the _28529_ path summing to %.4f ns, so they are not shown to be the same cells.\n'
         'Source: c19v2.py on docs/evidence/input_hold_cells_19ns_2026-10-14 table.tsv (sha16 %s), paths.tsv (sha16 %s), check.txt (sha16 %s); 6 controls pass.' % (len(first29), ', '.join(x['cell'] for x in first29), ff29, H['hold_cells'], f(H, 'hold_cell_sum_ns'), sh(os.path.join(E, 'table.tsv')), sh(os.path.join(E, 'paths.tsv')), sh(os.path.join(E, 'check.txt'))), fontsize=7.5, color=muted)
fig.tight_layout(rect=(0, 0.13, 1, 0.95)); fig.savefig(out, dpi=150); print('WROTE', out)
