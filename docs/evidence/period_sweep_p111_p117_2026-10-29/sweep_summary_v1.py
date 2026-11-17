#!/usr/bin/env python3
"""p111-p117 summary from the runs themselves (2026-10-29). Run from the repo root: python3 sweep_summary_v1.py [OUT.tsv]

One row per full run (not *_pdn probes): period, setup WNS max_ss, hold WNS max_ff and min_ff, max-slew count,
SRAM address pins above 0.077 ns at max_ss (last stapostpnr checks.rpt), antenna nets, route wirelength, and the
resolved.json keys that differ from the reference run (p111_19ns_ring_c40h10_cd50), paths and lists left out.
Missing values print as MISSING. Writes OUT.tsv only if given and absent.
"""
import glob, json, os, re, sys
REF = 'pnr/openlane/runs/p111_19ns_ring_c40h10_cd50'
runs = sorted(d.rstrip('/') for d in glob.glob('pnr/openlane/runs/p11[1-7]*/') if not d.rstrip('/').endswith('_pdn'))
def load(p):
    try: return json.load(open(p))
    except (OSError, ValueError): return None
def simple(v): return isinstance(v, (int, float, bool)) or (isinstance(v, str) and '/' not in v and len(v) < 40)
ref = load(os.path.join(REF, 'resolved.json')) or {}
def addr(run):
    st = sorted(glob.glob(os.path.join(run, '*-openroad-stapostpnr')), key=lambda d: int(os.path.basename(d).split('-')[0]))
    if not st: return 'MISSING'
    f = os.path.join(st[-1], 'max_ss_100C_1v60', 'checks.rpt')
    if not os.path.exists(f): return 'MISSING'
    n = a = 0; sec = False
    for l in open(f, errors='replace'):
        if l.startswith('max slew'): sec = True; continue
        if sec and re.match(r'max (cap|fanout)', l): break
        if sec and re.search(r'u_sram/addr[01]\[', l.replace('\\', '')) and 'VIOLATED' in l:
            n += 1; a += float(l.split()[2]) > 0.077
    return '%d/%d' % (a, n)
H = ['run', 'period', 'setup_max_ss', 'hold_max_ff', 'hold_min_ff', 'max_slew', 'addr>0.077@max_ss', 'antenna_nets', 'wirelength_um', 'differs_from_ref']
out = []
for r in runs:
    m = load(os.path.join(r, 'final', 'metrics.json')); c = load(os.path.join(r, 'resolved.json')) or {}
    g = lambda k: ('%.4f' % m[k]) if m and isinstance(m.get(k), (int, float)) else 'MISSING'
    gi = lambda k: str(m[k]) if m and k in m else 'MISSING'
    diff = ['%s=%s' % (k, c[k]) for k in sorted(c) if simple(c[k]) and k in ref and c[k] != ref[k] and not k.startswith('_')]
    out.append([os.path.basename(r), str(c.get('CLOCK_PERIOD', 'MISSING')), g('timing__setup__ws__corner:max_ss_100C_1v60'), g('timing__hold__ws__corner:max_ff_n40C_1v95'),
                g('timing__hold__ws__corner:min_ff_n40C_1v95'), gi('design__max_slew_violation__count'), addr(r), gi('antenna__violating__nets'), gi('route__wirelength'),
                '; '.join(diff[:5]) + (' ...+%d' % (len(diff) - 5) if len(diff) > 5 else '') if m else 'no final/metrics.json'])
w = [max(len(H[i]), *(len(o[i]) for o in out)) if out else len(H[i]) for i in range(len(H) - 1)]
print('  '.join(H[i].ljust(w[i]) for i in range(len(H) - 1)) + '  ' + H[-1])
for o in out: print('  '.join(o[i].ljust(w[i]) for i in range(len(H) - 1)) + '  ' + o[-1])
print('runs %d; reference %s' % (len(out), os.path.basename(REF)))
if len(sys.argv) > 1:
    if os.path.exists(sys.argv[1]): sys.exit('STOP: %s exists' % sys.argv[1])
    with open(sys.argv[1], 'w') as f:
        f.write('\t'.join(H) + '\n')
        for o in out: f.write('\t'.join(o) + '\n')
