# Analyser for audit_sta_checks.sh. Part 1: A2 re-read with the right step-folder names (antenna, disconnected pins, manufacturability,
# hybrid Magic of p63). Part 2: flow STA checks.rpt (TT SRAM lib): slew violators classified, full unconstrained list.
# Part 3: audit_sta_checks STA logs (SS/FF SRAM estimate libs, TT lib at tt corners): every check type per corner.
#   python3 a3.py <run dir> <audit_sta_checks dir> <hybrid mdrc.out>
import sys, os, re, glob, collections
RD, O, MD = sys.argv[1], sys.argv[2], sys.argv[3]
out = open(os.path.join(O, 'A3.txt'), 'w')
def P(s=''):
    print(s); out.write(s + '\n')
FL = re.compile(r'-?\d+\.\d+')
ADDR = re.compile(r'u_sram/addr[01]\[\d+\]$')
CONST = re.compile(r'^(s_rdata\[(\d+)\]|s_rresp\[\d+\]|s_bresp\[\d+\])$')
def is_const(n):
    m = CONST.match(n)
    return bool(m) and (m.group(2) is None or int(m.group(2)) >= 4)
def one(pat):
    L = sorted(glob.glob(os.path.join(RD, pat)))
    return L[-1] if L else None
# ---------------- part 1
P('== A2 re-read')
a = one('*-openroad-checkantennas*/reports/antenna_summary.rpt'); b = one('*-openroad-checkantennas*/reports/antenna.rpt')
if a is None or b is None: P('   antenna: FAIL (summary %s, report %s)' % (a, b))
else:
    L = [l for l in open(a, errors='replace').read().splitlines() if l.strip()]
    nets = len(re.findall(r'^\s*Net:\s*\S+', open(b, errors='replace').read(), re.M))
    P('   antenna: %s: %d non-empty lines; %s: %d "Net:" lines (= route__antenna_violation__count method)' % (os.path.relpath(a, RD), len(L), os.path.relpath(b, RD), nets))
    for l in L[:12]: P('      ' + l[:150])
d = one('*-odb-reportdisconnectedpins/full_disconnected_pins_table.txt')
if d is None: P('   disconnected pins: FAIL (no full_disconnected_pins_table.txt)')
else:
    L = open(d, errors='replace').read().splitlines()
    P('   disconnected pins: %s: %d lines; first 6:' % (os.path.relpath(d, RD), len(L)))
    for l in L[:6]: P('      ' + l[:150])
    g = collections.Counter()
    for l in L:
        for t in re.findall(r'\b([A-Za-z_][A-Za-z0-9_]*)\[\d+\]', l): g[t] += 1
    P('   disconnected pins: bus-name counts in the table: %s' % (dict(g.most_common(12)) or 'none'))
m = one('*-misc-reportmanufacturability/*.rpt')
if m is None: P('   manufacturability: FAIL (no .rpt)')
else:
    P('   manufacturability: %s' % os.path.relpath(m, RD))
    for l in [x for x in open(m, errors='replace').read().splitlines() if x.strip()][:40]: P('      ' + l[:150])
if os.path.isfile(MD):
    L = open(MD, errors='replace').read().splitlines()
    h = [l.strip() for l in L if re.search(r'COUNT|control|result|INVALID|p63|RD=|run', l, re.I)]
    P('   hybrid Magic DRC %s: %d lines; key lines:' % (MD, len(L)))
    for l in h[:10]: P('      ' + l[:180])
else: P('   hybrid Magic DRC: FAIL (%s missing)' % MD)
# ---------------- part 2
def viol_lines(txt):
    res, prev = [], ''
    for l in txt.splitlines():
        s = l.strip()
        if '(VIOLATED)' in s:
            toks = s.split()
            name = prev.split()[0] if (FL.fullmatch(toks[0]) and prev) else toks[0]
            nums = [float(x) for x in FL.findall(s)]
            res.append((name, nums))
        prev = s if s else prev
    return res
def classify(v):
    c = collections.Counter('SRAM addr' if ADDR.search(n) else 'OTHER' for n, _ in v)
    worst = max((x[1][-2] for x in v if ADDR.search(x[0]) and len(x[1]) >= 2), default=None)
    return c, worst, [n for n, _ in v if not ADDR.search(n)]
P('== flow STA (11-openroad-stapostpnr, TT SRAM lib): max slew/cap/fanout violators classified')
st = one('*-openroad-stapostpnr')
uncon = None
for c in sorted(os.listdir(st)) if st else []:
    f = os.path.join(st, c, 'checks.rpt')
    if not os.path.isfile(f): continue
    t = open(f, errors='replace').read()
    sec = t.split('report_check_types', 1)[1].split('report_parasitic_annotation', 1)[0] if 'report_check_types' in t else None
    if sec is None: P('   %s: FAIL (no report_check_types section)' % c); continue
    v = viol_lines(sec); cnt, w, oth = classify(v)
    P('   %s: %d violator lines: %s; worst addr slew %s; non-addr: %s' % (c, len(v), dict(cnt), '%.4f' % w if w is not None else '-', oth[:5] or 'none'))
    if c.startswith('max_ss') and 'unconstrained endpoints' in t:
        blk = t.split('unconstrained endpoints', 1)[1]
        uncon = []
        for l in blk.splitlines()[1:]:
            s = l.strip()
            if not s and len(uncon) == 0: continue
            if not s or s.startswith(('Warning', '=', '%')): break
            uncon.append(s)
if uncon is None: P('   unconstrained endpoints (max_ss): FAIL (list not found)')
else:
    k = [n for n in uncon if is_const(n)]; o = [n for n in uncon if not is_const(n)]
    P('   unconstrained endpoints (flow, max_ss): %d; constant AXI outputs (s_rdata[31:4], s_rresp, s_bresp): %d; others %d: %s' % (len(uncon), len(k), len(o), ' '.join(o) or 'none'))
# ---------------- part 3
TYPES = ['max_slew', 'max_capacitance', 'max_fanout', 'min_pulse_width', 'min_period', 'recovery', 'removal', 'clock_gating_setup', 'clock_gating_hold', 'max_skew']
def blocks(t):
    d = {}
    for m in re.finditer(r'^MARK (\S+)(?: (\S+))?\n(.*?)^MARK end$', t, re.M | re.S):
        d[(m.group(1), m.group(2) or '')] = m.group(3)
    return d
logs = sorted(glob.glob(os.path.join(O, 'log', '*.log')))
P('== s1577 STA: %d corner logs (SS/FF corners with the SRAM estimate libs, TT corners with the vendor TT lib; flow SPEF per corner)' % len(logs))
tab = {}; unions = collections.Counter(); bad = 0
for p in logs:
    c = os.path.basename(p)[:-4]; t = open(p, errors='replace').read(); B = blocks(t)
    er = [l for l in t.splitlines() if re.match(r'^\[ERROR|^Error|^REPORT_ERR', l)]
    ws = re.findall(r'^worst slack (-?\d+\.\d+)', B.get(('ws', ''), ''), re.M)
    P('   %s: error lines %d; worst slack setup/hold %s; MARK blocks %d' % (c, len(er), '/'.join(ws) or 'MISSING', len(B)))
    for l in er[:4]: P('      ' + l[:180])
    if er or len(ws) < 2: bad += 1
    row = {}
    for ty in TYPES:
        if ('viol', ty) not in B: row[ty] = 'MISSING'; bad += 1; continue
        v = viol_lines(B[('viol', ty)])
        if ty == 'max_slew':
            cnt, w, oth = classify(v); row[ty] = '%d (addr %d, other %d; worst addr %s)' % (len(v), cnt['SRAM addr'], cnt['OTHER'], '%.4f' % w if w is not None else '-')
            for n in oth: unions['max_slew non-addr: ' + n] += 1
        else:
            row[ty] = str(len(v))
            for n, _ in v: unions['%s: %s' % (ty, n)] += 1
        wb = B.get(('worst', ty), '')
        wl = [l.strip() for l in wb.splitlines() if re.search(r'\((MET|VIOLATED)\)', l)]
        nl = [l.strip() for l in wb.splitlines() if l.strip()]
        row[ty + '_worst'] = (wl[0] if wl else (nl[-1] if nl else 'empty'))[:110]
    s = B.get(('setup', ''), None)
    if s is None: row['check_setup'] = 'MISSING'; bad += 1
    else:
        w = [l.strip() for l in s.splitlines() if l.startswith('Warning')]
        row['check_setup'] = '; '.join(w) or 'no warnings'
        names = [l.strip() for l in s.splitlines() if l.strip() and not l.startswith('Warning')]
        for n in names: unions['check_setup: ' + n] += 0
        row['setup_names'] = names
    an = B.get(('ann', ''), None)
    row['annotation'] = ' / '.join(l.strip() for l in (an or '').splitlines() if l.strip().startswith('Found')) or 'MISSING'
    for n in ('VDD', 'VSS'):
        if ('pdn', n) in B: row['pdn ' + n] = ' | '.join(l.strip() for l in B[('pdn', n)].splitlines() if l.strip())[:200] or 'no output (no error)'
    tab[c] = row
for ty in TYPES:
    P('   %-18s %s' % (ty, ' | '.join('%s=%s' % (c.split('_')[0] + '_' + c.split('_')[1], tab[c][ty]) for c in tab)))
P('   worst check per type (nom_tt_025C_1v80 and max_ss_100C_1v60 shown):')
for ty in TYPES:
    for c in ('nom_tt_025C_1v80', 'max_ss_100C_1v60'):
        if c in tab: P('      %s %s: %s' % (ty, c, tab[c][ty + '_worst']))
for c in tab:
    P('   %s check_setup: %s; annotation: %s' % (c, tab[c]['check_setup'][:200], tab[c]['annotation']))
    for k in ('pdn VDD', 'pdn VSS'):
        if k in tab[c]: P('      %s: %s' % (k, tab[c][k]))
sn = sorted(set(n for c in tab for n in tab[c].get('setup_names', [])))
k = [n for n in sn if is_const(n)]; o = [n for n in sn if not is_const(n)]
P('   check_setup names (union over corners): %d; constant AXI outputs %d; others %d: %s' % (len(sn), len(k), len(o), ' '.join(o) or 'none'))
nz = [(x, n) for x, n in unions.items() if n > 0]
P('   distinct violators outside the SRAM address class (union over corners): %d' % len(nz))
for x, n in sorted(nz)[:40]: P('      %s (%d corners)' % (x[:170], n))
P('== s1577 VERDICT: %s' % ('FAIL (%d missing or error items)' % bad if bad else 'all blocks present'))
out.close()
