import json, re, os, sys, collections
M = '/home/ak_4682/mnist_cnn_asic'
RUNS = ['p119_final_t1550', 'p119_final_t1550_s2b']
cf = json.load(open(M + '/pnr/openlane/config_final_t1550.json'))
for r in RUNS:
    d = '%s/pnr/openlane/runs/%s' % (M, r)
    c = json.load(open(d + '/resolved.json'))
    dead = [k for k in cf if k not in c]
    print('== %s: resolved keys %d, config keys %d, not resolved %d %s' % (r, len(c), len(cf), len(dead), dead))
    for k in sorted(c):
        if re.search(r'THREAD|CORES|QUIT_ON|ERROR_ON|^RUN_', k):
            print('   %s %s' % (k, c[k]))
    print('   LIB', {k: [os.path.basename(p) for p in v] for k, v in (c.get('LIB') or {}).items()})
    for k, v in (c.get('MACROS') or {}).items():
        print('   MACRO lib', k, {kk: [os.path.basename(p) for p in vv] for kk, vv in (v.get('lib') or {}).items()})
    w = collections.Counter(re.sub(r'[0-9]+(\.[0-9]+)?', 'N', l.rstrip()) for l in open(d + '/warning.log'))
    print('   warning.log lines %d, distinct %d' % (sum(w.values()), len(w)))
    for l, n in w.most_common():
        print('   %4d %s' % (n, l[:150]))
S = '%s/pnr/openlane/runs/p119_final_t1550_s2b/11-openroad-stapostpnr' % M
pat = re.compile(r'^\s*(\S+/\S+)\s+[0-9.]+\s+[0-9.]+\s+(-[0-9.]+) \(VIOLATED\)')
print('== max slew violations per corner (flow STA, s2b)')
for cdir in sorted(os.listdir(S)):
    f = os.path.join(S, cdir, 'checks.rpt')
    if not os.path.isfile(f): continue
    v = [m.groups() for m in map(pat.match, open(f)) if m]
    s = [p for p, _ in v if re.search(r'sram\S*/addr[01]\[', p)]
    worst = min((float(x) for _, x in v), default=None)
    print('   %s total %d sram_addr %d other %d worst %s' % (cdir, len(v), len(s), len(v) - len(s), worst))
