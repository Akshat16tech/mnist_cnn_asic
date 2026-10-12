set -u -o pipefail
# Step 1528 (read-only on the repo; writes only ~/scratch/s1528). S1: which max_transition limit OpenSTA applies to the
# SRAM pins (SDC set_max_transition, MAX_TRANSITION_CONSTRAINT in config/resolved.json, report_check_types -max_slew
# -verbose -net on u_feat_buf.g_sram[7].u_sram/clk1 and on the worst pin of each class). S2: SRAM pins above 0.5 ns and
# SRAM pins in the -max_slew -violators list, 9 corners, flow SRAM library. Gate: any SRAM violator outside the W-SLEW
# waiver (addr pins <= 0.077 ns) prints STOP and nothing else. S3 (only after the gate): table values (flatness),
# clk1->dout1 delay extrapolated vs capped, worst setup/hold path through dout1 with launch/capture edges, clock net on
# the worst clk1 pin.
cd $HOME/mnist_cnn_asic
O=$HOME/scratch/s1528; RD=$HOME/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco; CPD=docs/evidence/clock_period_eco2_2026-09-30
B=sky130_sram_1kbyte_1rw1r_8x1024_8; LIBD=$PWD/docs/evidence/sram_corner_est_sta_2026-10-06/lib; DEF=$RD/final/def/mnist_cnn_top.def
SS=$LIBD/${B}_SS_1p6V_100C_EST.lib; FF=$LIBD/${B}_FF_1p95V_n40C_EST.lib
[ -e $O ] && { echo "STOP: $O exists"; exit 1; }
for f in $DEF $SS $FF syn/constraints.sdc syn/constraints_pnr.sdc $RD/resolved.json; do [ -s $f ] || { echo "FAIL: missing $f"; exit 1; }; done
command -v openroad > /dev/null || { echo "FAIL: openroad not on PATH"; exit 1; }
CORN=$(ls $CPD/*.tcl | xargs -n 1 basename | sed 's/\.tcl$//' | grep -E '^(nom|min|max)_(tt|ss|ff)_' | sort | tr '\n' ',' | sed 's/,$//')
[ "$(echo $CORN | tr ',' '\n' | wc -l)" = 9 ] || { echo "FAIL: expected 9 corner Tcl files in $CPD, found: $CORN"; exit 1; }
TT=$(grep -o -E "[^ {}]*sky130_sram_macros/lib/${B}_TT_1p8V_25C\.lib" $CPD/max_ss_100C_1v60.tcl | head -n 1)
[ -s "$TT" ] || { echo "FAIL: TT SRAM lib not found: '$TT'"; exit 1; }
mkdir -p $O
{ echo "== S1 sources: set_max_transition in the SDCs"; grep -n 'set_max_transition' syn/constraints.sdc syn/constraints_pnr.sdc | cut -c1-220 || echo "   none"
  echo "== S1 sources: MAX_TRANSITION_CONSTRAINT in tracked config files"; git grep -n 'MAX_TRANSITION_CONSTRAINT' -- pnr syn scripts | cut -c1-220 || echo "   none"
  echo "== S1 sources: MAX_TRANSITION_CONSTRAINT in p63_19ns_eco/resolved.json"; grep -n 'MAX_TRANSITION_CONSTRAINT' $RD/resolved.json | cut -c1-220 || echo "   none"
  echo "== S1 sources: SRAM Liberty default_max_transition"; grep -n 'default_max_transition' "$TT" $SS $FF | cut -c1-220; } | tee $O/S1_sources.txt
cat > $O/body.tcl <<'TCL'
set B sky130_sram_1kbyte_1rw1r_8x1024_8
set NAMED {u_feat_buf.g_sram[7].u_sram/clk1}
set srams {}
foreach c [get_cells *] { if {[get_property $c ref_name] eq $B} { lappend srams $c } }
puts "MARK srams [llength $srams]"
puts "MARK end"
set worst [dict create]
set dout {}
set named {}
foreach c $srams {
  foreach p [get_pins -of_objects $c] {
    set n [get_full_name $p]
    if {[regexp {/((clk0|clk1|csb0|csb1|web0|wmask0|addr0|addr1|din0|dout1)(\[[0-9]+\])?)$} $n -> port k]} {
      set v {}
      foreach q {slew_max_rise slew_max_fall slew_min_rise slew_min_fall} { if {[catch {set x [get_property $p $q]}]} { set x ERR }; lappend v $x }
      puts "PIN [get_full_name $c] $port [join $v { }]"
      set s 0.0
      foreach x [lrange $v 0 1] { if {[string is double -strict $x] && $x > $s} { set s $x } }
      if {[dict exists $worst $k] == 0 || $s > [lindex [dict get $worst $k] 1]} { dict set worst $k [list $p $s] }
      if {$k eq "dout1"} { lappend dout $p }
      if {$n eq $NAMED} { set named $p }
    }
  }
}
puts "MARK violators"
if {[catch {report_check_types -max_slew -violators -digits 4} e]} { puts "REPORT_ERR $e" }
puts "MARK end"
set targets {}
if {[llength $named]} { lappend targets [list NAMED $named] } else { puts "MARK verbose NAMED missing"; puts "REPORT_ERR pin $NAMED not found"; puts "MARK end" }
foreach k {clk0 clk1 csb0 csb1 web0 din0} { if {[dict exists $worst $k]} { lappend targets [list $k [lindex [dict get $worst $k] 0]] } }
foreach t $targets {
  set p [lindex $t 1]
  puts "MARK verbose [lindex $t 0] [get_full_name $p]"
  if {[catch {report_check_types -max_slew -verbose -digits 4 -net [get_nets -of_objects $p]} e]} { puts "REPORT_ERR $e" }
  puts "MARK end"
}
foreach d {max min} {
  puts "MARK dout $d"
  if {[catch {report_checks -through $dout -path_delay $d -format full_clock_expanded -fields {cap slew input_pins} -digits 4} e]} { puts "REPORT_ERR $e" }
  puts "MARK end"
}
TCL
cat > $O/a2.py <<'PY'
import sys, re, os
B = 'sky130_sram_1kbyte_1rw1r_8x1024_8'
CLS = ['clk0', 'clk1', 'csb0', 'csb1', 'web0', 'wmask0', 'addr0', 'addr1', 'din0', 'dout1']
INP = ['addr0', 'addr1', 'csb0', 'csb1', 'web0', 'wmask0', 'din0']
TABLES = ['cell_rise', 'cell_fall', 'rise_transition', 'fall_transition', 'rise_constraint', 'fall_constraint']
def block(t, i):
    i = t.index('{', i); d = 0
    for k in range(i, len(t)):
        if t[k] == '{': d += 1
        elif t[k] == '}':
            d -= 1
            if d == 0: return t[i + 1:k]
    raise ValueError('unbalanced braces')
def groups(t, kind):
    return [(m.group(1).strip(), block(t, m.end() - 1)) for m in re.finditer(r'(?:^|[\s;{}])%s\s*\(\s*"?([^")]*)"?\s*\)\s*\{' % kind, t)]
def attr(t, n):
    m = re.search(r'(?:^|[\s;{}])%s\s*:\s*"?([^";]*)"?\s*;' % n, t); return m.group(1).strip() if m else None
def nums(t, n):
    m = re.search(r'(?:^|[\s;{}])%s\s*\(\s*(.*?)\)\s*;' % n, t, re.S)
    if m is None: return None
    rows = re.findall(r'"([^"]*)"', m.group(1))
    return [[float(x) for x in r.replace(',', ' ').split()] for r in rows]
def parse(p):
    t = open(p, errors='replace').read(); tv, ti = {}, {}
    for n, b in groups(t, 'lu_table_template'):
        tv[n] = [attr(b, 'variable_%d' % k) for k in (1, 2, 3) if attr(b, 'variable_%d' % k)]
        ti[n] = (nums(b, 'index_1'), nums(b, 'index_2'))
    cb = [b for n, b in groups(t, 'cell') if n == B]
    if len(cb) == 0: sys.exit('FAIL: cell %s not in %s' % (B, p))
    info, arcs, nvar = {}, {}, {}
    for kind in ('bus', 'pin'):
        for n, b in groups(cb[0], kind):
            c = re.sub(r'\[.*', '', n)
            if c not in CLS: continue
            info.setdefault(c, (attr(b, 'direction'), attr(b, 'max_transition')))
            for _, tb in groups(b, 'timing'):
                tt = attr(tb, 'timing_type') or 'combinational'; rel = attr(tb, 'related_pin')
                for tab in TABLES:
                    for tn, gb in groups(tb, tab):
                        i1 = nums(gb, 'index_1') or (ti.get(tn) or (None, None))[0]
                        i2 = nums(gb, 'index_2') or (ti.get(tn) or (None, None))[1]
                        rec = (tuple(tv.get(tn, [])), tuple(i1[0]) if i1 else (), tuple(i2[0]) if i2 else (), tuple(tuple(r) for r in (nums(gb, 'values') or [])))
                        key = (c, tt, rel, tab); arcs.setdefault(key, rec); nvar.setdefault(key, set()).add(rec)
    return attr(t, 'default_max_transition'), info, arcs, nvar
def rng(x): return '%.5f..%.5f (%d pts)' % (min(x), max(x), len(x)) if x else '-'
def seg(xs, x, cap):
    if cap: x = min(max(x, xs[0]), xs[-1])
    if len(xs) == 1: return 0, 0, 0.0
    i = 0
    while i < len(xs) - 2 and x > xs[i + 1]: i += 1
    return i, i + 1, (x - xs[i]) / (xs[i + 1] - xs[i])
def look(rec, v, cap):
    vars_, i1, i2, val = rec
    a, b, fa = seg(i1, v[vars_[0]], cap)
    if len(vars_) < 2 or len(i2) == 0:
        g = (lambda r: val[0][r]) if len(val) == 1 else (lambda r: val[r][0])
        return (1 - fa) * g(a) + fa * g(b)
    c, d, fc = seg(i2, v[vars_[1]], cap)
    return (1 - fa) * ((1 - fc) * val[a][c] + fc * val[a][d]) + fa * ((1 - fc) * val[b][c] + fc * val[b][d])
def axis_last(arcs, var, filt):
    xs = [max(i) for key, rec in arcs.items() if filt(key) for j, i in enumerate(rec[1:3]) if i and j < len(rec[0]) and rec[0][j] == var]
    return max(xs) if xs else None
def num(x):
    try: return float(x)
    except ValueError: return None
def readlog(p):
    pins, paths, cur, ns = {}, {}, None, None
    if os.path.exists(p) == False: return pins, paths, ns
    for l in open(p, errors='replace'):
        l = l.rstrip('\n')
        if l.startswith('PIN '):
            f = l.split()
            if len(f) >= 9: pins[(' '.join(f[1:-7]), f[-7])] = [num(x) for x in f[-6:]]
        elif l.startswith('MARK srams'): ns = l.split()[-1]
        elif l.startswith('MARK path '): cur = tuple(l.split()[2:4]); paths[cur] = []
        elif l.startswith('MARK end'): cur = None
        elif cur: paths[cur].append(l)
    return pins, paths, ns
def cl(port): return re.sub(r'\[.*', '', port)
def f4(x): return 'n/a' if x is None else '%.4f' % x
PL = re.compile(r'^\s*(-?\d+\.\d+)\s+(-?\d+\.\d+)\s+(-?\d+\.\d+)\s+([\^v])\s+(\S+)\s+\((\S+)\)')
LL = re.compile(r'^\s*(-?\d+\.\d+)\s+(-?\d+\.\d+)\s+library (setup|hold) time')
SL = re.compile(r'^\s*(-?\d+\.\d+)\s+slack \((MET|VIOLATED)\)')
def find(arcs, c, chk, rel, tab):
    k = [key for key in arcs if key[0] == c and chk in key[1] and key[2] == rel and key[3] == tab]
    return arcs[k[0]] if k else None
VL = re.compile(r'^\s*(\S+)\s+(-?\d+\.\d+)\s+(-?\d+\.\d+)\s+(-?\d+\.\d+)\s+\((VIOLATED|MET)\)')
PC = re.compile(r'^\s*(?:(-?\d+\.\d+)\s+)?(-?\d+\.\d+)\s+(-?\d+\.\d+)\s+(-?\d+\.\d+)\s+([\^v])\s+(\S+)\s+\((\S+)\)')
CK = re.compile(r'^\s*(-?\d+\.\d+)\s+(-?\d+\.\d+)\s+clock (\S+) \((rise|fall) edge\)')
def readlog2(p):
    pins, sec, cur, ns, named = {}, {}, None, None, None
    if os.path.exists(p) == False: return pins, sec, ns
    for l in open(p, errors='replace'):
        l = l.rstrip('\n')
        if l.startswith('PIN '):
            f = l.split()
            if len(f) >= 7: pins[(' '.join(f[1:-5]), f[-5])] = [num(x) for x in f[-4:]]
        elif l.startswith('MARK srams'): ns = l.split()[-1]
        elif l.startswith('MARK end'): cur = None
        elif l.startswith('MARK '): cur = l[5:].strip(); sec[cur] = []
        elif cur: sec[cur].append(l)
    return pins, sec, ns
def wslew(v, k): return max([x for x in v[k:k + 2] if x is not None] or [0.0])
mode = sys.argv[1]; L = {'TT': sys.argv[2], 'SS': sys.argv[3], 'FF': sys.argv[4]}; O = sys.argv[5]; DEF = sys.argv[6]; CORN = sys.argv[7].split(',')
P = {k: parse(v) for k, v in L.items()}
D = {n: readlog2(os.path.join(O, '%s.log' % n)) for n in CORN}
LIMCLS = ['clk0', 'clk1', 'csb0', 'csb1', 'web0', 'din0', 'wmask0', 'addr0', 'addr1', 'dout1']
print('== S1: limit OpenSTA applies (report_check_types -max_slew -verbose -net, on the named pin and on the worst-slew pin of each class)')
fail = []
for n in CORN:
    pins, sec, ns = D[n]
    if len(pins) == 0: fail.append('%s: no PIN lines' % n); print('   %s: FAIL no PIN lines' % n); continue
    for k in sorted(x for x in sec if x.startswith('verbose ')):
        lines = sec[k]; tag = k.split()[1]; pin = k.split()[2] if len(k.split()) > 2 else '?'
        err = [l for l in lines if l.startswith('REPORT_ERR')]
        lim = [re.search(r'max slew\s+(-?\d+\.\d+)', l) for l in lines]; lim = [m.group(1) for m in lim if m]
        sl = [re.search(r'^\s*Slack\s+(-?\d+\.\d+)', l) for l in lines]; sl = [m.group(1) for m in sl if m]
        if err: s = err[0][:160]
        elif lim: s = 'limit %s, slack %s' % (lim[0], sl[0] if sl else 'n/a')
        else: s = 'no max slew check reported for this net (%d report lines)' % len([l for l in lines if l.strip()])
        if n.startswith('max_ss') or tag == 'NAMED' or err: print('   %s %-6s %s: %s' % (n, tag, pin, s))
    if n.startswith('max_ss'):
        nm = [k for k in sec if k.startswith('verbose NAMED')]
        if nm: print('   raw verbose report, NAMED pin at %s:' % n); [print('      | ' + l[:150]) for l in sec[nm[0]][:24]]
print('== S2: SRAM pins above 0.5 ns and SRAM pins in the -max_slew -violators list, per corner (flow SRAM library)')
gate = []
for n in CORN:
    pins, sec, ns = D[n]
    if len(pins) == 0: continue
    insts = set(i for i, p in pins)
    vs = sec.get('violators')
    if vs is None or any(l.startswith('REPORT_ERR') for l in vs): fail.append('%s: violators report missing or failed' % n); print('   %s: FAIL violators report missing or failed' % n); continue
    V = [VL.match(l) for l in vs if VL.match(l)]
    sv = [m for m in V if m.group(1).rsplit('/', 1)[0] in insts and m.group(5) == 'VIOLATED']
    print('-- %s: %s SRAMs; %d slew violators in the design, %d on SRAM pins' % (n, ns, len([m for m in V if m.group(5) == 'VIOLATED']), len(sv)))
    for c in LIMCLS:
        ws = [wslew(v, 0) for (i, p), v in pins.items() if cl(p) == c]
        cv = [m for m in sv if cl(m.group(1).rsplit('/', 1)[1]) == c]
        lims = sorted(set(m.group(2) for m in cv))
        print('   %-6s pins %3d  worst slew %s  above 0.5 ns: %3d  violators %3d  limits in violator rows %s  worst violator slew %s' % (c, len(ws), f4(max(ws) if ws else None), len([x for x in ws if x > 0.5]), len(cv), lims or '-', max([m.group(3) for m in cv]) if cv else '-'))
        for m in cv:
            if c in ('addr0', 'addr1') and float(m.group(3)) <= 0.077: continue
            gate.append('%s %s limit %s slew %s slack %s' % (n, m.group(1), m.group(2), m.group(3), m.group(4)))
if fail:
    print('== FAIL (missing data): ' + '; '.join(fail)); sys.exit(0)
if gate:
    print('== STOP: %d SRAM pin violations outside the W-SLEW waiver (addr pins <= 0.077 ns). Design decision needed; section 3 not printed.' % len(gate))
    [print('   ' + g) for g in gate[:40]]; sys.exit(0)
print('== GATE PASS: no SRAM pin violates the limit OpenSTA applies, apart from addr pins within the W-SLEW waiver (<= 0.077 ns)')
print('== S3a: constraint and delay table values (flatness)')
for k in ('TT', 'SS', 'FF'):
    dm, info, arcs, nvar = P[k]; print('-- %s' % L[k])
    flat = {}
    for key in sorted(arcs):
        vals = [x for r in arcs[key][3] for x in r]
        if key[3].endswith('constraint') and key[1] in ('setup_rising', 'hold_rising'):
            u = sorted(set(vals)); flat.setdefault((key[1], tuple(u)), []).append('%s %s' % (key[0], key[3]))
        else:
            print('   %-6s %-15s rel %-4s %-16s values %s' % (key[0], key[1], key[2], key[3], ' / '.join(','.join('%g' % x for x in r) for r in arcs[key][3]) or '-'))
    for (tt, u), who in sorted(flat.items()):
        print('   %-12s %d tables, %s: %s' % (tt, len(who), 'all entries equal %s' % u[0] if len(u) == 1 else 'NOT FLAT, distinct values %s' % (u,), ', '.join(who)))
print('== S3b: clk1 -> dout1 delay (falling_edge arc), extrapolated vs capped at each SRAM clk1 fall slew (TT lib, flow)')
arcs = P['TT'][2]
for n in CORN:
    pins, sec, ns = D[n]
    rows = []
    for tab in ('cell_rise', 'cell_fall'):
        rec = find(arcs, 'dout1', 'edge', 'clk1', tab)
        if rec is None: continue
        for (i, p), v in sorted(pins.items()):
            if p == 'clk1': pass
            else: continue
            for cap in (rec[2][0], rec[2][-1]):
                vin = {'input_net_transition': v[1] or 0.0, 'total_output_net_capacitance': cap}
                ex, cp = look(rec, vin, False), look(rec, vin, True)
                rows.append((abs(ex - cp), ex - cp, ex, cp, v[1] or 0.0, cap, i, tab))
    if rows:
        w = max(rows)
        print('   %s: %d evaluations; max |extrap - capped| %.4f (extrap %.4f, capped %.4f; clk1 fall slew %.4f, load %.5f pF; %s %s)' % (n, len(rows), w[0], w[2], w[3], w[4], w[5], w[6], w[7]))
        if n.startswith('max_ss'):
            for r in sorted(rows, key=lambda r: (r[6], r[7], r[5])): print('      %s %-9s clk1 slew %.4f load %.5f: extrap %.4f capped %.4f diff %+.4f' % (r[6], r[7], r[4], r[5], r[2], r[3], r[1]))
print('== S3c: worst setup and hold path through dout1, per corner (launch/capture edges, tool clk1->dout1 delay vs Liberty)')
for n in CORN:
    pins, sec, ns = D[n]
    for d, chk, der in (('max', 'setup', 1.05), ('min', 'hold', 0.95)):
        lines = sec.get('dout ' + d, [])
        err = [l for l in lines if l.startswith('REPORT_ERR')]
        sl = [SL.match(l) for l in lines if SL.match(l)]
        if err or len(sl) == 0: print('   %s %s: %s' % (n, chk, err[0][:160] if err else 'no path parsed (%d lines)' % len(lines))); continue
        ck = [CK.match(l) for l in lines if CK.match(l)]
        pc = [(j, PC.match(l)) for j, l in enumerate(lines) if PC.match(l)]
        dj = [(j, m) for j, m in pc if '/dout1' in m.group(6) and m.group(7) == B]
        s = '   %s %-5s slack %s %s' % (n, chk, sl[0].group(1), sl[0].group(2))
        if len(ck) >= 2: s += '; launch %s edge at %s, capture %s edge at %s (%s ns apart)' % (ck[0].group(4), ck[0].group(2), ck[1].group(4), ck[1].group(2), '%.4f' % (float(ck[1].group(2)) - float(ck[0].group(2))))
        if dj:
            j, m = dj[0]; prev = [x for jj, x in pc if jj < j and x.group(7) == B and x.group(6).endswith('/clk1')]
            s += '\n      %s %s cap %s slew %s delay %.4f (/%.2f = %.4f)' % (m.group(6), m.group(5), m.group(1), m.group(2), float(m.group(3)), der, float(m.group(3)) / der)
            if prev and m.group(1):
                rec = find(arcs, 'dout1', 'edge', 'clk1', 'cell_rise' if m.group(5) == '^' else 'cell_fall')
                if rec:
                    vin = {'input_net_transition': float(prev[-1].group(2)), 'total_output_net_capacitance': float(m.group(1))}
                    ex, cp = look(rec, vin, False), look(rec, vin, True); t = float(m.group(3))
                    mt = [nm for nm, x in (('extrapolated', ex), ('capped', cp)) if min(abs(x - t), abs(x - t / der)) <= 0.0006]
                    s += '; clk1 slew %s -> Liberty extrapolated %.4f, capped %.4f; tool matches %s' % (prev[-1].group(2), ex, cp, ' and '.join(mt) or 'neither')
        else: s += '\n      dout1 line not found in the path'
        print(s)
print('== S3d: clock net on the worst clk1 pin at max_ss (from the final DEF)')
ms = [n for n in CORN if n.startswith('max_ss')]
pins = D[ms[0]][0] if ms else {}
c1 = sorted(((wslew(v, 0), i) for (i, p), v in pins.items() if p == 'clk1'), reverse=True)
if len(c1) == 0: print('   no clk1 pins'); sys.exit(0)
ws, inst = c1[0]; print('   worst clk1 pin %s/clk1 slew %.4f' % (inst, ws))
unit, rec, inside, hit = 1000.0, '', False, None
for line in open(DEF, errors='replace'):
    s = line.strip()
    if s.startswith('UNITS DISTANCE MICRONS'): unit = float(s.split()[3])
    if s.startswith('NETS '): inside = True; continue
    if s.startswith('END NETS'): break
    if inside == False: continue
    rec += ' ' + s
    if s.endswith(';'):
        hd = rec.split('+')[0].replace('\\', '')
        if re.search(r'\(\s*%s\s+clk1\s*\)' % re.escape(inst), hd): hit = rec.strip(); break
        rec = ''
if hit is None: print('   net not found in %s' % DEF); sys.exit(0)
L2 = 0; tok = hit[min([hit.index(w) for w in ('+ ROUTED', '+ FIXED') if w in hit] or [len(hit)]):].replace('(', ' ( ').replace(')', ' ) ').split(); prev, i = None, 0
while i < len(tok):
    x = tok[i]
    if x in ('NEW', 'ROUTED', 'FIXED'): prev = None; i += 1; continue
    if x == 'RECT': i += 6; continue
    if x == 'VIRTUAL': prev = (tok[i + 2], tok[i + 3]); i += 5; continue
    if x == '(':
        j = tok.index(')', i); a = tok[i + 1:j]
        if len(a) >= 2 and prev is not None:
            cx = prev[0] if a[0] == '*' else a[0]; cy = prev[1] if a[1] == '*' else a[1]
            L2 += abs(float(cx) - float(prev[0])) + abs(float(cy) - float(prev[1])); prev = (cx, cy)
        elif len(a) >= 2: prev = (a[0], a[1])
        i = j + 1; continue
    i += 1
conn = re.findall(r'\(\s*(\S+)\s+(\S+)\s*\)', hit.split('+')[0])
print('   net %s: %.2f um routed, %d connections: %s' % (hit.split()[1], L2 / unit, len(conn), '; '.join('%s/%s' % c for c in conn)[:900]))
PY
for n in $(echo $CORN | tr ',' ' '); do T=$O/$n.tcl
  grep -E '^(read_liberty|read_db|read_spef)( |$)' $CPD/$n.tcl | sed -E "s#[^ {]*so_ef854d9_eco2/final/#$RD/final/#" > $T
  printf 'read_sdc {%s}\nset_propagated_clock [all_clocks]\nsource %s\nexit\n' $PWD/syn/constraints.sdc $O/body.tcl >> $T
  [ "$(grep -c "$RD/final/" $T)" = 2 ] || { echo "STOP: $T does not read the p63 odb and spef"; exit 1; }
  [ "$(grep -c '_TT_1p8V_25C' $T)" = 1 ] || { echo "STOP: $T has no TT SRAM library"; exit 1; }
  t0=$(date +%s); ( timeout 1800 openroad -no_init -no_splash -exit $T > $O/$n.log 2>&1 < /dev/null ); rc=$?
  echo "== STA $n: openroad rc $rc, $(( $(date +%s) - t0 )) s, $(grep -c '^PIN ' $O/$n.log) PIN lines, $(grep -c -E 'ERROR|REPORT_ERR' $O/$n.log) error lines"
done
python3 $O/a2.py analyze "$TT" $SS $FF $O $DEF $CORN | tee $O/report.txt || echo 'FAIL: analysis'
echo "== outputs in $O: S1_sources.txt report.txt, 9 STA logs"
