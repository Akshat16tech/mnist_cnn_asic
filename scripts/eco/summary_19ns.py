import json, re, sys
P, s, mj, runs, nl, sf = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4].split(), sys.argv[5], sys.argv[6]
m = json.load(open(mj))
def fl(x):
    try: return float(x)
    except (TypeError, ValueError): return None
cs = [r.split(':')[1] for r in runs[:9]]
fs = {c: fl(m.get('timing__setup__ws__corner:' + c)) for c in cs}; fh = {c: fl(m.get('timing__hold__ws__corner:' + c)) for c in cs}
res = {}
for r in runs:
    n = r.split(':')[0]; d = {}
    try: t = open('%s/log/%s.log' % (s, n), errors='replace').read()
    except OSError: t = ''
    for l in t.splitlines():
        mm = re.match(r'RESULT (\S+) (.*)', l.strip())
        if mm and not mm.group(1) == 'lib': d.setdefault(mm.group(1), mm.group(2).split())
    h = re.search(r'RPT half\n(.*?)\nRPT end', t, re.S); hs = re.findall(r'^\s*(-?[\d.]+)\s+slack', h.group(1), re.M) if h else []
    d['half'] = hs[:1] or ['MISSING']; res[n] = d
g = lambda n, k: fl((res.get(n, {}).get(k) or ['MISSING'])[0])
es = {c: g(c, 'setup_all') for c in cs}; eh = {c: g(c, 'hold_all') for c in cs}
def wst(d):
    v = [(x, k) for k, x in d.items() if x is not None]
    return (min(v), len(v)) if v else ((None, '-'), 0)
(fsw, fsc), nfs = wst(fs); (fhw, fhc), nfh = wst(fh); (esw, esc), nes = wst(es); (ehw, ehc), neh = wst(eh)
c1, c2 = g('ctl_max_ss_TT', 'setup_all'), g('ctl_max_ff_TT', 'hold_all')
ctl = None not in (c1, c2, fs.get('max_ss_100C_1v60'), fh.get('max_ff_n40C_1v95')) and abs(c1 - fs['max_ss_100C_1v60']) < 0.002 and abs(c2 - fh['max_ff_n40C_1v95']) < 0.002
mg = (re.findall(r'result: COUNT: (\d+)', open(s + '/mdrc.out').read()) or ['MISSING'])[0]
k = lambda key: m.get(key, 'MISSING')
zero = {key: k(key) for key in ('antenna__violating__nets', 'antenna__violating__pins', 'klayout__drc_error__count', 'design__lvs_error__count', 'design__xor_difference__count', 'route__drc_errors', 'design__max_cap_violation__count', 'design__max_fanout_violation__count')}
zero['magic_hybrid'] = mg
diodes = sum(1 for l in open(nl) if re.match(r'\s*sky130_fd_sc_hd__diode', l))
pins, nlines = {}, 0
for f in [x.strip() for x in open(sf) if x.strip()]:
    sec = False
    for l in open(f, errors='replace'):
        if re.search(r'[Ss]lew', l): sec = True
        if re.search(r'[Cc]apacitance|[Ff]anout', l): sec = False
        if sec and '(VIOLATED)' in l:
            fld = l.split(); nums = [fl(x) for x in fld[1:] if fl(x) is not None]; nlines += 1
            if len(nums) >= 2: pins[fld[0]] = max(pins.get(fld[0], 0), nums[1])
grp = {}
for p in pins:
    gname = re.sub(r'\[\d+\]$', '', p.split('/')[-1]) if 'sram' in p.lower() else 'logic'
    grp[gname] = grp.get(gname, 0) + 1
addr = {p: v for p, v in pins.items() if 'sram' in p.lower() and re.search(r'/addr[01]', p)}
print('6.1a at %s ns (ECO on p51_%sns, signoff from the ECO state)' % (P, P))
print('zero checks: ' + ', '.join('%s %s' % (a, b) for a, b in zero.items()))
print('diodes in the final netlist %d' % diodes)
print('flow STA: setup %s at %s, hold %s at %s (%d/%d corners)' % (fsw, fsc, fhw, fhc, nfs, nfh))
print('estimate STA: setup %s at %s, hold %s at %s (%d/%d corners); half-cycle max_ss %s' % (esw, esc, ehw, ehc, nes, neh, res.get('max_ss_100C_1v60', {}).get('half', ['MISSING'])[0]))
print('controls vs flow: %s (max_ss setup %s, max_ff hold %s)' % ('SAME' if ctl else 'CONTROL MISMATCH', c1, c2))
print('max slew: metric %s; violating pins parsed %d from %d lines (%d files): %s' % (k('design__max_slew_violation__count'), len(pins), nlines, len(open(sf).read().split()), sorted(grp.items())))
print('SRAM address pins above 0.077 ns (D-060 exit, any corner listed): %d of %d listed; worst %s' % (sum(1 for v in addr.values() if v > 0.077), len(addr), max(addr.values()) if addr else '-'))
ok0 = all(str(v) in ('0', '0.0') for v in zero.values())
okt = 9 == nfs == nfh == nes == neh and ctl and min(fsw, fhw, esw, ehw) >= 0
print('6.1a VERDICT: %s' % ('CLEAN except slew rows' if ok0 and okt and grp.get('logic', 0) == 0 else 'NOT CLEAN'))
