"""Checks for PL5, PL10, R12 and R3. Each part rebuilds its numbers from a second
source (the flat netlist, a direct pass over the DEF COMPONENTS text, the
technology LEF, the run's metrics.json) and prints PASS or FAIL per item.
usage: checks.py PART DEF NETLIST TLEF METRICS OUTDIR LEF..."""
import sys, re, json, collections
import defparse as dp
part, defp, nlp, tlef, metp, out = sys.argv[1:7]; lefs = sys.argv[7:]
res = collections.Counter()
def L(ok, msg):
    k = 'PASS' if ok else 'FAIL'; res[k] += 1; print(k, msg)
def info(msg):
    print('INFO', msg)
raw = open(defp).read()
comp = raw[raw.index('\nCOMPONENTS'):raw.index('END COMPONENTS')]
ctypes = re.findall(r'\n\s*- (\S+) (\S+)', comp)
nfunc = sum(1 for n, c in ctypes if dp.kind(c) == 'func')
try:
    met = json.load(open(metp))
except Exception:
    met = {}
if part == 'pl5':
    a = json.load(open(out + '/pl5_assign.json'))
    cnt = collections.Counter(v[1] for v in a.values() if v[0] == 'func')
    L(sum(cnt.values()) == nfunc, 'functional cells in PL5 %d equal functional COMPONENTS entries %d' % (sum(cnt.values()), nfunc))
    L(sum(1 for v in a.values() if v[0] == 'sram') == 11, '11 SRAMs attributed by instance name')
    nl = dp.read_nl(nlp)
    miss = [i for i, v in a.items() if v[0] == 'func' and i not in nl]
    L(len(miss) == 0, 'every functional DEF cell is in the netlist (%d missing)' % len(miss))
    fl = [(i, c, p) for i, (c, p) in nl.items() if '__df' in c or '__sdf' in c or '__dl' in c and 'dlygate' not in c]
    good = bad = unnamed = 0
    for i, c, p in fl:
        q = p.get('Q') or p.get('Q_N')
        m = dp.module_of(q) if q else None
        if m is None:
            unnamed += 1
        elif a.get(i, ('', ''))[1].rstrip('*') == m:
            good += 1
        else:
            bad += 1
    L(bad == 0, 'flops whose Q net names a module: %d attributed to that module, %d to another' % (good, bad))
    info('flops %d, of which %d have an unnamed Q net' % (len(fl), unnamed))
    info('cells with outputs naming two modules (marked *): %d' % sum(1 for v in a.values() if v[1].endswith('*')))
elif part == 'pl10':
    import numpy as np
    j = json.load(open(out + '/pl10.json')); f = np.load(out + '/pl10_func_area.npy'); dn = np.load(out + '/pl10_density.npy')
    lef = dp.read_lef(lefs)
    tot = sum(lef[c]['w'] * lef[c]['h'] for n, c in ctypes if dp.kind(c) == 'func')
    L(abs(f.sum() - j['func_area']) < 1e-6 * j['func_area'], 'binned functional area %.3f equals the summed cell area %.3f' % (f.sum(), j['func_area']))
    L(abs(tot - j['func_area']) < 1e-6 * tot, 'functional area from a direct pass over COMPONENTS %.3f equals PL10 %.3f' % (tot, j['func_area']))
    L(j['func_cells'] == nfunc, 'functional cells %d equal COMPONENTS count %d' % (j['func_cells'], nfunc))
    L(np.nanmax(dn) <= 1.0 + 1e-9, 'no bin above density 1.0 (max %.4f)' % np.nanmax(dn))
    for k in sorted(met):
        if 'util' in k or k == 'design__instance__area__stdcell':
            info('metrics.json %s = %s' % (k, met[k]))
elif part == 'r12':
    r = json.load(open(out + '/r12.json'))
    s1 = sum(a + b for a, b in r['layers'].values()); s2 = sum(r['per_net'].values())
    L(abs(s1 - s2) < 1e-6 * s1, 'sum over layers %.1f equals sum over nets %.1f' % (s1, s2))
    want = {'met1': 'HORIZONTAL', 'met2': 'VERTICAL', 'met3': 'HORIZONTAL', 'met4': 'VERTICAL', 'met5': 'HORIZONTAL'}
    for k, v in want.items():
        L(r['pref'].get(k) == v, '%s preferred direction in the technology LEF: %s (stated: %s)' % (k, r['pref'].get(k), v))
    info('li1 preferred direction in the technology LEF: %s' % r['pref'].get('li1'))
    wl = {k: v for k, v in met.items() if 'wirelength' in k}
    for k, v in sorted(wl.items()):
        info('metrics.json %s = %s' % (k, v))
    info('metrics.json in the s2b run folder holds route__wirelength of the parent run (W-ECOMET), not s2b; the s2b value is 1,260,074 um (plan item 02-050)')
    L(abs(s1 - 1260074) <= 0.01 * 1260074, 'DEF total %.1f um within 1 %% of the s2b route wirelength 1,260,074 um (difference %.2f %%)' % (s1, 100 * (s1 - 1260074) / 1260074))
elif part == 'r3':
    rows = json.load(open(out + '/r3_rows.json')); r12 = json.load(open(out + '/r12.json'))
    d = dp.read_def(defp); nl = dp.read_nl(nlp)
    nn = collections.defaultdict(set)
    for i, (c, p) in nl.items():
        for pin, net in p.items():
            nn[net].add((i, pin))
    mism = 0; checked = 0
    for n in d['nets']:
        a = set(x for x in n['conns'] if not x[0] == 'PIN')
        b = nn.get(n['name'], set())
        checked += 1
        if not a == b:
            mism += 1
            if mism <= 5:
                info('pin set differs on %s: DEF only %s, netlist only %s' % (n['name'], sorted(a - b)[:3], sorted(b - a)[:3]))
    L(mism == 0, 'cell pins of each DEF net equal the netlist connections (%d nets, %d differ)' % (checked, mism))
    bad = sum(1 for x in rows if abs(x[4] - r12['per_net'][x[1]]) > 1e-6)
    L(bad == 0, 'routed length per net in R3 equals R12 for all %d nets (%d differ)' % (len(rows), bad))
    lo = sum(1 for x in rows if x[0] < 0.9)
    info('nets with routed length under 0.9 x half-perimeter: %d (pin centres are not the access points)' % lo)
    L(rows == sorted(rows, reverse=True), 'rows sorted by ratio, worst first')
print('RESULT %d pass, %d fail' % (res['PASS'], res['FAIL']))
