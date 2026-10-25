import csv, glob, json, os, re, collections
B = 'pnr/openlane/runs/'; E = os.path.expanduser('~/eco_ant_c40h10_2026-10-25')
RUNS = (('p89_19ns_ring_c40', 'halo 20'), ('p89_19ns_ring_c40h10', 'halo 10 pre-ECO'), ('p90_19ns_ring_c40h10_ant', 'halo 10 + ECO'))
print('--- ECO (source: eco.log, ant_*.rpt, *.drc in', E + ')')
log = open(E + '/eco.log', errors='replace').read() if os.path.exists(E + '/eco.log') else ''
for l in re.findall(r'^ECO: .*$', log, re.M):
    if not l.startswith('ECO: swap'): print('  ', l[:160])
d0 = re.search(r'diodes at start (\d+)', log); dl = re.findall(r'\(diodes (\d+)\)', log)
if d0: print('   diodes at start', d0.group(1), '| after last loop', dl[-1] if dl else 'no loop ran', '| added', int(dl[-1]) - int(d0.group(1)) if dl else 0)
tags = ['drt1'] + ['loop%d' % i for i in range(1, 10) if os.path.exists('%s/loop%d.drc' % (E, i))]
last = tags[-1]
for t in tags:
    f = '%s/%s.drc' % (E, t)
    if os.path.exists(f): print('   route DRC markers', t, sum(1 for l in open(f, errors='replace') if l.lower().startswith('violation type')))
ar = '%s/ant_%s.rpt' % (E, last)
viol = []
if os.path.exists(ar):
    net = pin = lay = None; par = None
    for l in open(ar, errors='replace'):
        s = l.strip()
        m = re.match(r'Net:\s*(\S+)', s)
        if m: net = m.group(1); continue
        m = re.match(r'Pin:\s*(\S+)', s)
        if m: pin = m.group(1); continue
        m = re.match(r'Layer:\s*(\S+)', s)
        if m: lay = m.group(1); continue
        m = re.search(r'[Pp]artial area ratio:\s*([\d.]+)', s)
        if m: par = m.group(1)
        if 'VIOLATED' in s:
            nums = re.findall(r'(\d+\.\d+|\d+)', s)
            viol.append((net, pin, lay, 'partial ' + str(par) + ' | ' + s[:100], nums[:2]))
    print('   last antenna report', os.path.basename(ar), 'VIOLATED lines', len(viol), 'nets', len({v[0] for v in viol}))
    if viol and os.path.exists(E + '/eco.def'):
        cfg = json.load(open('pnr/openlane/config_ring_c40_h10.json')); Mk = list(cfg['MACROS'])[0]
        box = {k.split('.u_sram')[0]: (v['location'][0], v['location'][1], v['location'][0] + 455.3, v['location'][1] + 446.46) for k, v in cfg['MACROS'][Mk]['instances'].items()}
        t = open(E + '/eco.def').read(); u = int(re.search(r'UNITS DISTANCE MICRONS (\d+)', t).group(1)); comp = t[t.index('COMPONENTS'):t.index('END COMPONENTS')]
        pos = {mm.group(1).replace('\\', ''): (int(mm.group(2)) / u, int(mm.group(3)) / u) for mm in re.finditer(r'- (\S+) \S+[^;]*?\+ (?:PLACED|FIXED) \( (-?\d+) (-?\d+) \)', comp)}
        for net, pin, lay, s, nums in viol:
            inst = (pin or '').rsplit('/', 1)[0].replace('\\', '')
            if inst in pos:
                x, y = pos[inst]; dist, mac = min(((max(a - x, 0, x - c) ** 2 + max(b - y, 0, y - dd) ** 2) ** 0.5, n) for n, (a, b, c, dd) in box.items())
                print('    ', 'NEAR' if dist < 30 else 'far ', round(dist, 1), mac, net, pin, lay, '|', s)
            else: print('     ? ', net, pin, lay, '|', s)
    elif viol: print('    no eco.def; raw lines:'); [print('     ', v) for v in viol[:20]]
else: print('   no antenna report', ar)
print('--- signoff (source: each run final/metrics.json and its last stapostpnr max_ss checks.rpt)')
keys = [('setup ws', 'timing__setup__ws'), ('hold ws', 'timing__hold__ws'), ('max-cap', 'design__max_cap_violation__count'), ('max-slew', 'design__max_slew_violation__count')]
M = {}
for r, lab in RUNS:
    f = B + r + '/final/metrics.json'
    M[r] = json.load(open(f)) if os.path.exists(f) else None
    print('  ', r, '(' + lab + ')', 'final/metrics.json' if M[r] else 'MISSING')
corners = sorted({k.split(':', 1)[1] for r in M if M[r] for k in M[r] if k.startswith('timing__setup__ws__corner:')})
for lab, k in keys:
    for c in corners:
        print('  %-9s %-20s' % (lab, c), ' | '.join('%10s' % (round(M[r][k + '__corner:' + c], 4) if M[r] and (k + '__corner:' + c) in M[r] and isinstance(M[r][k + '__corner:' + c], float) else (M[r].get(k + '__corner:' + c, 'n/a') if M[r] else 'n/a')) for r, _ in RUNS))
for lab, k in [('LVS errors', 'design__lvs_error__count'), ('KLayout DRC', 'klayout__drc_error__count'), ('XOR', 'design__xor_difference__count'), ('route DRC (metrics)', 'route__drc_errors'), ('antenna nets (metrics)', 'antenna__violating__nets'), ('wire um', 'route__wirelength')]:
    print('  %-24s' % lab, ' | '.join('%10s' % (M[r].get(k, 'n/a') if M[r] else 'n/a') for r, _ in RUNS))
for r, _ in RUNS:
    st = sorted(glob.glob(B + r + '/*-openroad-stapostpnr'), key=lambda p: int(os.path.basename(p).split('-')[0]))
    g = glob.glob(st[-1] + '/max_ss*/checks.rpt') if st else []
    if not g: print('  ', r, 'no max_ss checks.rpt'); continue
    sec = None; cnt = collections.Counter()
    for line in open(g[0]):
        s = line.strip().lower()
        if s.startswith('max slew'): sec = 'slew'; continue
        if s.startswith('max cap'): sec = 'cap'; continue
        if s.startswith('max fanout'): sec = 'fanout'; continue
        t = line.split()
        if sec and len(t) >= 4 and '/' in t[0] and 'VIOLATED' in line:
            inst, p = t[0].rsplit('/', 1); p = re.sub(r'\[.*', '', p)
            cnt[(sec, 'SRAM addr' if 'u_sram' in inst and p in ('addr0', 'addr1') else 'SRAM ' + p if 'u_sram' in inst else 'logic')] += 1
    print('  ', r, os.path.basename(st[-1]), dict(sorted(cnt.items())))
steps = sorted(os.path.basename(p) for p in glob.glob(B + RUNS[2][0] + '/[0-9]*'))
print('   resumed run steps with antenna/drc/pdn in the name:', [s for s in steps if re.search('antenna|drc|pdn', s)])
