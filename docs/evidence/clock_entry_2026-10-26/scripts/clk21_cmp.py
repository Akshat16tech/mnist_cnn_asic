import fnmatch, glob, json, os, re, statistics, subprocess, sys, time
if not len(sys.argv) == 4: sys.exit('usage: clk21_cmp.py OUTDIR RUN_A RUN_B')
RUNS = sys.argv[2:4]
B = 'pnr/openlane/runs/'; O = os.path.expanduser(sys.argv[1])
for r in RUNS:
    if not os.path.isfile(B + r + '/final/metrics.json'): sys.exit('STOP: %s has no final/metrics.json' % r)
if os.path.exists(O): sys.exit('STOP: %s exists' % O)
os.makedirs(O)
def libs_for(c, corner):
    L = []
    for pat, ls in (c.get('LIB') or {}).items():
        if fnmatch.fnmatch(corner, pat): L += ls
    for v in (c.get('MACROS') or {}).values():
        for pat, ls in (v.get('lib') or {}).items():
            if fnmatch.fnmatch(corner, pat): L += ls if isinstance(ls, list) else [ls]
    return L + (c.get('EXTRA_LIBS') or [])
TCL = '''%(libs)s
read_db {%(odb)s}
read_spef {%(spef)s}
read_sdc {%(sdc)s}
set_propagated_clock [all_clocks]
puts "WS_SETUP"; report_worst_slack -max -digits 4
puts "WS_HOLD"; report_worst_slack -min -digits 4
set f [open {%(o)s.sinks} w]
foreach p [get_pins -hierarchical */CLK] { puts $f "F [get_full_name $p] [get_property $p arrival_max_rise] [get_property $p arrival_min_rise]" }
foreach p [concat [get_pins -hierarchical */clk0] [get_pins -hierarchical */clk1]] { puts $f "S [get_full_name $p] [get_property $p arrival_max_rise] [get_property $p arrival_min_rise] [get_property $p arrival_max_fall] [get_property $p arrival_min_fall]" }
close $f
puts "SKEW_SETUP"; report_clock_skew -setup -digits 4
puts "SKEW_HOLD"; report_clock_skew -hold -digits 4
puts "LATENCY"; if {[catch {report_clock_latency -digits 4} e]} { puts "LAT ERR $e" }
puts "END_LATENCY"
set ins [all_inputs -no_clocks]
report_checks -from $ins -path_delay min -format full_clock_expanded -digits 4 > {%(o)s.inhold}
report_checks -from $ins -path_delay max -format full_clock_expanded -digits 4 > {%(o)s.insetup}
exit
'''
def path(f):
    if not os.path.exists(f): return None
    t = open(f).read()
    if 'slack' not in t: return None
    t = t[:t.index('slack') + 5]
    s = re.search(r'Startpoint: (\S+)', t).group(1); e = re.search(r'Endpoint: (\S+)', t).group(1)
    j = t.rindex('clock clk', 0, t.index('data required time'))
    ce = re.search(r'(-?[\d.]+)\s+(-?[\d.]+)\s+[\^v]\s+' + re.escape(e) + r'/(CLK|clk\d)\b', t[j:])
    cr = re.search(r'(-?[\d.]+)\s+(-?[\d.]+)\s+clock reconvergence pessimism', t)
    sl = float(re.search(r'(-?[\d.]+)\s+slack', t).group(1))
    return s, e, sl, float(ce.group(2)) if ce else None, float(cr.group(1)) if cr else 0.0
def wl(block, u):
    tot = 0; prev = None; skip = False
    for tok in re.findall(r'\(([^)]*)\)|\b(NEW|ROUTED|FIXED|COVER|RECT|VIRTUAL)\b', block):
        if tok[1] in ('RECT', 'VIRTUAL'): skip = True; continue
        if tok[1]: prev = None; continue
        if skip: skip = False; continue
        v = tok[0].split()
        if len(v) < 2: continue
        x = prev[0] if v[0] == '*' else int(v[0]); y = prev[1] if v[1] == '*' else int(v[1])
        if prev is not None: tot += abs(x - prev[0]) + abs(y - prev[1])
        prev = (x, y)
    return tot / u
def clockwire(R, m):
    d = glob.glob(R + '/final/def/*.def')[0]; u = 1000; inn = False; buf = []; total = 0.0; ck = {}
    for line in open(d):
        if line.startswith('UNITS DISTANCE'): u = int(line.split()[3])
        if line.startswith('NETS'): inn = True; continue
        if line.startswith('END NETS'): break
        if not inn: continue
        if line.lstrip().startswith('- ') and not buf: buf = [line]
        elif buf: buf.append(line)
        if buf and line.rstrip().endswith(';'):
            blk = ''.join(buf); buf = []
            if '+ ROUTED' not in blk: continue
            name = blk.split()[1]; L = wl(blk.split('+ ROUTED', 1)[1], u); total += L
            if name == 'clk' or name.startswith('clknet_'): ck[name] = L
    return total, float(m.get('route__wirelength', 0) or 0), ck
res = {}
for r in RUNS:
    R = B + r; c = json.load(open(R + '/resolved.json')); m = json.load(open(R + '/final/metrics.json'))
    sdc = glob.glob(R + '/final/sdc/*.sdc')[0]; odb = glob.glob(R + '/final/odb/*.odb')[0]
    der = [l.strip() for l in open(sdc) if 'derate' in l]
    print('==', r, '| sdc derate lines', len(der), der[:2])
    for corner in c['STA_CORNERS']:
        rc = corner.split('_')[0]; spef = glob.glob(R + '/final/spef/%s/*.spef' % rc)[0]; o = os.path.join(O, r + '__' + corner)
        open(o + '.tcl', 'w').write(TCL % dict(libs='\n'.join('read_liberty {%s}' % l for l in libs_for(c, corner)), odb=odb, spef=spef, sdc=sdc, o=o))
        t0 = time.time(); p = subprocess.run(['timeout', '900', 'openroad', '-no_init', '-no_splash', '-exit', o + '.tcl'], stdin=subprocess.DEVNULL, stdout=open(o + '.log', 'w'), stderr=subprocess.STDOUT)
        log = open(o + '.log').read(); ws = re.findall(r'worst slack (-?[\d.]+)', log)
        fs, fh = m.get('timing__setup__ws__corner:' + corner), m.get('timing__hold__ws__corner:' + corner)
        ok = len(ws) == 2 and fs is not None and abs(float(ws[0]) - fs) <= 0.0006 and abs(float(ws[1]) - fh) <= 0.0006
        F = []; S = []
        if os.path.exists(o + '.sinks'):
            for line in open(o + '.sinks'):
                v = line.split()
                if v[0] == 'F': F.append((v[1], float(v[2]), float(v[3])))
                elif v[0] == 'S': S.append((v[1], float(v[2]), float(v[3]), float(v[4]), float(v[5])))
        sk = {}
        for part in ('SKEW_SETUP', 'SKEW_HOLD'):
            seg = log.split(part, 1)[1].split('SKEW_HOLD' if part == 'SKEW_SETUP' else 'LATENCY', 1)[0] if part in log else ''
            sk[part] = {k: float(v) for v, k in re.findall(r'(-?[\d.]+)\s+(source latency|target latency|clock uncertainty|CRPR|setup skew|hold skew)', seg)}
            if not sk[part]: sk[part] = {'raw': ' | '.join(x.strip() for x in seg.strip().splitlines()[:6])}
        lat = log.split('LATENCY', 1)[1].split('END_LATENCY', 1)[0].strip().splitlines()[:8] if 'END_LATENCY' in log else []
        res[(r, corner)] = dict(rc=p.returncode, ws=ws, gate=ok, F=F, S=S, sk=sk, lat=lat, ih=path(o + '.inhold'), isu=path(o + '.insetup'),
                                ms=m.get('clock__skew__worst_setup__corner:' + corner), mh=m.get('clock__skew__worst_hold__corner:' + corner))
        print('  %-18s rc %d %3d s  ws %s flow %.4f/%.4f gate %s  flops %d srampins %d' % (corner, p.returncode, time.time() - t0, '/'.join(ws), fs or 0, fh or 0, 'ok' if ok else 'FAIL', len(F), len(S)))
    tot, ref, ck = clockwire(R, m); res[(r, 'wire')] = (tot, ref, ck)
gate = all(v['gate'] and len(v['F']) == 2753 and len(v['S']) == 22 for k, v in res.items() if not k[1] == 'wire')
print('\nGATE all 18 sessions reproduce flow WS within 0.0006 ns with 2753 flop and 22 SRAM clock pins:', 'ok' if gate else 'FAIL')
def st(r, corner):
    v = res[(r, corner)]; F, S = v['F'], v['S']
    if not F: return None
    late = [x[1] for x in F]; early = [x[2] for x in F]
    return dict(fl_late_max=max(late), fl_late_min=min(late), fl_early_min=min(early), fl_late_mean=statistics.mean(late),
                fl_spread=max(late) - min(late), sr_late_max=max(x[1] for x in S) if S else None, sr_late_min=min(x[1] for x in S) if S else None,
                skew_s=v['sk']['SKEW_SETUP'].get('setup skew'), crpr_s=v['sk']['SKEW_SETUP'].get('CRPR'), skew_h=v['sk']['SKEW_HOLD'].get('hold skew'), crpr_h=v['sk']['SKEW_HOLD'].get('CRPR'),
                in_hold_slack=v['ih'][2] if v['ih'] else None, in_hold_cap=v['ih'][3] if v['ih'] else None, in_setup_slack=v['isu'][2] if v['isu'] else None, in_setup_cap=v['isu'][3] if v['isu'] else None)
keys = ['fl_late_max', 'fl_late_min', 'fl_early_min', 'fl_late_mean', 'fl_spread', 'sr_late_max', 'sr_late_min', 'skew_s', 'crpr_s', 'skew_h', 'crpr_h', 'in_hold_slack', 'in_hold_cap', 'in_setup_slack', 'in_setup_cap']
corners = json.load(open(B + RUNS[0] + '/resolved.json'))['STA_CORNERS']
print('\nper corner: %s / %s / |diff|' % tuple(RUNS) + '  (ns; fl = flop CLK rise arrival, sr = SRAM clk0/clk1 rise arrival, in_ = worst path from input ports, cap = capture CLK arrival)')
for corner in corners:
    a, b = st(RUNS[0], corner), st(RUNS[1], corner)
    print('--', corner, '| flow skew metric setup %s / %s' % (res[(RUNS[0], corner)]['ms'], res[(RUNS[1], corner)]['ms']))
    for k in keys:
        x, y = (a or {}).get(k), (b or {}).get(k)
        print('   %-15s %s / %s / %s' % (k, '%.4f' % x if x is not None else 'n/a', '%.4f' % y if y is not None else 'n/a', '%.4f' % abs(x - y) if x is not None and y is not None else 'n/a'))
    for r in RUNS:
        for part in ('SKEW_SETUP', 'SKEW_HOLD'):
            if 'raw' in res[(r, corner)]['sk'][part]: print('   raw', r, part, res[(r, corner)]['sk'][part]['raw'])
v = res[(RUNS[0], 'max_ss_100C_1v60')]
print('\nreport_clock_latency, %s max_ss, first lines:' % RUNS[0]); [print('   ', l) for l in v['lat']]
print('worst input-port paths at max_ss, %s: hold' % RUNS[0], v['ih'][:2] if v['ih'] else None, '| setup', v['isu'][:2] if v['isu'] else None)
print('\nSRAM clock pins at max_ss (late rise arrival) %s / %s:' % tuple(RUNS))
A = {x[0]: x for x in res[(RUNS[0], 'max_ss_100C_1v60')]['S']}; Bm = {x[0]: x for x in res[(RUNS[1], 'max_ss_100C_1v60')]['S']}
for n in sorted(A): print('   %-48s %.4f / %s' % (n.replace('\\', ''), A[n][1], '%.4f' % Bm[n][1] if n in Bm else 'n/a'))
print('\nclock wire (DEF parse):')
for r in RUNS:
    tot, ref, ck = res[(r, 'wire')]
    ok = ref and abs(tot - ref) <= 0.01 * ref
    print('  ', r, 'DEF total %.0f vs route__wirelength %.0f %s | clock nets %d total %.1f um | root net clk %s um | longest %s' % (tot, ref, 'GATE ok' if ok else 'GATE FAIL (p90 metric is copied from before the ECO)', len(ck), sum(ck.values()), '%.1f' % ck['clk'] if 'clk' in ck else 'n/a',
          ', '.join('%s %.1f' % (k, ck[k]) for k in sorted(ck, key=ck.get, reverse=True)[:3])))

print('\nsignoff metrics (A / B):')
pat = re.compile(r'^(timing__(setup|hold)__(ws|tns)$|timing__(setup|hold)__ws__corner:max_ss|design__max_(cap|slew|fanout)_violation__count$|route__drc_errors$|route__antenna_violation__count$|antenna__violating__(nets|pins)$|magic__drc_error__count$|klayout__drc_error__count$|design__lvs_error__count$|design__xor_difference__count$|design__instance__count$|route__wirelength$|power__total$)')
ma = json.load(open(B + RUNS[0] + '/final/metrics.json')); mb = json.load(open(B + RUNS[1] + '/final/metrics.json'))
for k in sorted(k for k in set(ma) | set(mb) if pat.search(k)): print('   %-52s %s / %s' % (k, ma.get(k), mb.get(k)))
for r in RUNS:
    t = open(glob.glob(B + r + '/final/def/*.def')[0]).read(); u = int(re.search(r'UNITS DISTANCE MICRONS (\d+)', t).group(1))
    mm = re.search(r'- clkbuf_0_clk (\S+)[^;]*?\+ (?:PLACED|FIXED) \( (-?\d+) (-?\d+) \)', t)
    pp = re.search(r'- clk \+ NET clk[^;]*?\+ (?:PLACED|FIXED) \( (-?\d+) (-?\d+) \)', t)
    print('   %s root buffer %s at %s | clk pin at %s' % (r, mm.group(1) if mm else '?', '(%.2f, %.2f)' % (int(mm.group(2)) / u, int(mm.group(3)) / u) if mm else '?', '(%.2f, %.2f)' % (int(pp.group(1)) / u, int(pp.group(2)) / u) if pp else '?'))
