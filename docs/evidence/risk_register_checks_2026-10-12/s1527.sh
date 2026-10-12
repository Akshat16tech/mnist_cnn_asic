set -u -o pipefail
# Step 1527 (read-only on the repo; writes only ~/scratch/s1527). E8: SDC lines 40-46 and every transition line.
# B5: via4 cut RECTs in each PDN via definition. A1 widened: (1) index axes of every SRAM timing table; (2) worst
# routed slew per SRAM pin class; (3) constraint at the routed slews, extrapolated vs capped at the last index;
# (4) worst setup/hold slack ending on addr0/addr1 with the tool's library setup/hold time checked against (3).
# STA: p63_19ns_eco at max_ss, max_ff, min_ff, each with the flow SRAM library (TT) and with the SS/FF EST library.
cd $HOME/mnist_cnn_asic
O=$HOME/scratch/s1527; RD=$HOME/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco; CPD=docs/evidence/clock_period_eco2_2026-09-30
B=sky130_sram_1kbyte_1rw1r_8x1024_8; LIBD=$PWD/docs/evidence/sram_corner_est_sta_2026-10-06/lib; DEF=$RD/final/def/mnist_cnn_top.def
SS=$LIBD/${B}_SS_1p6V_100C_EST.lib; FF=$LIBD/${B}_FF_1p95V_n40C_EST.lib
[ -e $O ] && { echo "STOP: $O exists"; exit 1; }
for f in $DEF $SS $FF syn/constraints.sdc syn/constraints_pnr.sdc docs/SDC_RATIONALE.md $CPD/max_ss_100C_1v60.tcl $CPD/max_ff_n40C_1v95.tcl $CPD/min_ff_n40C_1v95.tcl; do [ -s $f ] || { echo "FAIL: missing $f"; exit 1; }; done
command -v openroad > /dev/null || { echo "FAIL: openroad not on PATH"; exit 1; }
TT=$(grep -o -E "[^ {}]*sky130_sram_macros/lib/${B}_TT_1p8V_25C\.lib" $CPD/max_ss_100C_1v60.tcl | head -n 1)
[ -s "$TT" ] || { echo "FAIL: TT SRAM lib from $CPD/max_ss_100C_1v60.tcl not found: '$TT'"; exit 1; }
mkdir -p $O
{ echo "== E8: syn/constraints.sdc lines 40-46"; awk 'NR>=40 && NR<=46 {printf "%d: %s\n", NR, $0}' syn/constraints.sdc
  echo "== E8: every set_clock_transition / set_input_transition line (signoff and PnR SDC)"; grep -n -E 'set_clock_transition|set_input_transition' syn/constraints.sdc syn/constraints_pnr.sdc | cut -c1-220
  echo "== E8: docs/SDC_RATIONALE.md line 13"; sed -n '13p' docs/SDC_RATIONALE.md | cut -c1-300; } | tee $O/E8.txt
python3 - $DEF <<'PY' | tee $O/B5.txt || echo 'FAIL: B5 block'
import sys, re
p = sys.argv[1]; V, S, vin, sin, cur, rec = {}, [], False, False, None, ''
for line in open(p, errors='replace'):
    s = line.strip()
    if s.startswith('VIAS '): vin = True; continue
    if s.startswith('END VIAS'): vin = False; continue
    if s.startswith('SPECIALNETS '): sin = True; continue
    if s.startswith('END SPECIALNETS'): break
    if vin:
        if s.startswith('- '): cur = s.split()[1]; V[cur] = s
        elif cur: V[cur] += ' ' + s
    if sin:
        rec += ' ' + s
        if s.endswith(';'): S.append(rec); rec = ''
uses = {}
for r in S:
    for t in r.replace('(', ' ').replace(')', ' ').split():
        if t in V: uses[t] = uses.get(t, 0) + 1
print('== B5: DEF VIAS definitions that touch layer via4 (from %s)' % p)
tot = 0
for n in sorted(V):
    d = V[n]
    if re.search(r'\bvia4\b', d) is None: continue
    rects = len(re.findall(r'\bRECT\s+via4\b', d)); polys = len(re.findall(r'\bPOLYGON\s+via4\b', d))
    rule = re.search(r'\+\s*VIARULE\s+(\S+)', d); rc = re.search(r'\+\s*ROWCOL\s+(\d+)\s+(\d+)', d)
    if rule: cuts = int(rc.group(1)) * int(rc.group(2)) if rc else 1; how = 'VIARULE %s, %s' % (rule.group(1), 'ROWCOL %s x %s' % rc.groups() if rc else 'no ROWCOL (DEF default 1 x 1)')
    else: cuts = rects + polys; how = 'fixed via: %d RECT via4 + %d POLYGON via4' % (rects, polys)
    u = uses.get(n, 0); tot += cuts * u
    print('-- %s: %d via4 cut(s) per via [%s]; %d placements in SPECIALNETS' % (n, cuts, how, u))
    print('   definition: %s' % d[:600])
print('== B5: via4 cuts in SPECIALNETS (cuts x placements, summed): %d' % tot)
PY
cat > $O/body.tcl <<'TCL'
set B sky130_sram_1kbyte_1rw1r_8x1024_8
set srams {}
foreach c [get_cells *] { if {[get_property $c ref_name] eq $B} { lappend srams $c } }
puts "MARK srams [llength $srams]"
set cls [dict create]
foreach c $srams {
  foreach p [get_pins -of_objects $c] {
    set n [get_full_name $p]
    if {[regexp {/((clk0|clk1|csb0|csb1|web0|wmask0|addr0|addr1|din0|dout1)(\[[0-9]+\])?)$} $n -> port k]} {
      set v {}
      foreach q {slew_max_rise slew_max_fall slew_min_rise slew_min_fall slack_max slack_min} {
        if {[catch {set x [get_property $p $q]}]} { set x ERR }
        lappend v $x
      }
      puts "PIN [get_full_name $c] $port [join $v { }]"
      dict lappend cls $k $p
    }
  }
}
foreach k {addr0 addr1} {
  foreach d {max min} {
    puts "MARK path $k $d"
    if {[dict exists $cls $k]} {
      if {[catch {report_checks -to [dict get $cls $k] -path_delay $d -format full_clock_expanded -fields {slew input_pins} -digits 4} e]} { puts "REPORT_ERR $e" }
    } else { puts "REPORT_ERR no $k pins" }
    puts "MARK end"
  }
}
TCL
cat > $O/a1.py <<'PY'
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
def pathcheck(lines, arcs):
    err = [l for l in lines if l.startswith('REPORT_ERR')]
    if err: return err[0]
    da = [i for i, l in enumerate(lines) if 'data arrival time' in l]; lb = [i for i, l in enumerate(lines) if LL.match(l)]
    sl = [SL.match(l) for l in lines if SL.match(l)]
    if len(da) == 0 or len(lb) == 0 or len(sl) == 0: return 'no path parsed (%d lines): %s' % (len(lines), ' / '.join(l.strip() for l in lines[:3]))
    ends = [PL.match(l) for l in lines[:da[0]] if PL.match(l)]; cks = [PL.match(l) for l in lines[da[0]:lb[0]] if PL.match(l) and PL.match(l).group(6) == B]
    if len(ends) == 0 or len(cks) == 0: return 'endpoint or SRAM clock pin line not found'
    e, k, lm = ends[-1], cks[-1], LL.match(lines[lb[0]]); chk = lm.group(3)
    tool = -float(lm.group(1)) if chk == 'setup' else float(lm.group(1))
    port = e.group(5).rsplit('/', 1)[1]; clk = k.group(5).rsplit('/', 1)[1]
    rec = find(arcs, cl(port), chk, clk, 'rise_constraint' if e.group(4) == '^' else 'fall_constraint')
    s = 'endpoint %s %s data slew %s; %s slew %s; tool library %s time %.4f; slack %s %s' % (e.group(5), e.group(4), e.group(1), k.group(5), k.group(1), chk, tool, sl[0].group(1), sl[0].group(2))
    if rec is None: return s + '; no matching Liberty table'
    v = {'constrained_pin_transition': float(e.group(1)), 'related_pin_transition': float(k.group(1))}
    ex, cp = look(rec, v, False), look(rec, v, True)
    m = 'extrapolated' if abs(ex - tool) <= 0.0006 else 'capped' if abs(cp - tool) <= 0.0006 else 'neither'
    return s + '\n      Liberty at these slews: extrapolated %.4f, capped %.4f -> tool matches %s (extrapolated minus capped %+.4f)' % (ex, cp, m, ex - cp)
mode = sys.argv[1]; L = {'TT': sys.argv[2], 'SS': sys.argv[3], 'FF': sys.argv[4]}
P = {k: parse(v) for k, v in L.items()}
if mode == 'dump':
    print('== A1 part 1: every SRAM timing table, index axes (variable lo..hi, points). Axis names come from lu_table_template.')
    dm, info, arcs, nvar = P['TT']; print('-- %s: default_max_transition %s' % (L['TT'], dm))
    for c in CLS:
        if c not in info: print('   %s: not in the cell' % c); continue
        print('   %s: direction %s, max_transition %s' % (c, info[c][0], info[c][1]))
        for key in sorted(x for x in arcs if x[0] == c):
            v, i1, i2, val = arcs[key]
            ax = ['%s %s' % (v[j] if j < len(v) else 'index_%d' % (j + 1), rng(i)) for j, i in enumerate((i1, i2)) if i]
            print('      %-18s rel %-5s %-16s %s%s' % (key[1], key[2], key[3], ' | '.join(ax) or 'scalar', '' if len(nvar[key]) == 1 else '  [%d distinct per-bit tables]' % len(nvar[key])))
    for k in ('SS', 'FF'):
        dm, info, arcs, nvar = P[k]; ref = P['TT'][2]
        d = sorted(x for x in set(ref) | set(arcs) if ((ref.get(x) or (0, 0, 0))[:3] == (arcs.get(x) or (0, 0, 0))[:3]) == False)
        print('-- %s: default_max_transition %s; %d tables; axes and variables identical to TT: %s' % (L[k], dm, len(arcs), 'yes' if len(d) == 0 else 'NO, %d differ: %s' % (len(d), d[:8])))
        print('   max_transition per class: %s' % ', '.join('%s %s' % (c, info[c][1]) for c in CLS if c in info))
    sys.exit(0)
O = sys.argv[5]
R = [(n, ls, 'TT' if ls == 'flow' else ('SS' if '_ss_' in n else 'FF')) for n in ('max_ss_100C_1v60', 'max_ff_n40C_1v95', 'min_ff_n40C_1v95') for ls in ('flow', 'est')]
D = {(n, ls): readlog(os.path.join(O, '%s_%s.log' % (n, ls))) for n, ls, _ in R}
print('== A1 clock axis first: worst routed clk0/clk1 slew vs the last index of every table axis that takes the clock slew')
for n, ls, lk in R:
    pins, paths, ns = D[(n, ls)]; arcs = P[lk][2]
    for c in ('clk0', 'clk1'):
        vs = [x for (i, p), v in pins.items() if cl(p) == c for x in v[:4] if x is not None]
        w = max(vs) if vs else None
        a = axis_last(arcs, 'related_pin_transition', lambda key: key[2] == c and 'constraint' in key[3])
        b = axis_last(arcs, 'input_net_transition', lambda key: key[2] == c and key[3].startswith('cell_'))
        flag = lambda x: 'n/a' if x is None or w is None else ('PAST by %.4f' % (w - x) if w > x else 'within')
        print('   %s %-4s (%s lib, %s SRAMs) %s worst slew %s; related_pin_transition last %s: %s; input_net_transition (delay arcs) last %s: %s' % (n, ls, lk, ns, c, f4(w), f4(a), flag(a), f4(b), flag(b)))
print('== A1 part 2: worst routed slew per SRAM pin class (max analysis = setup slews, min analysis = hold slews)')
for n, ls, lk in R:
    pins, paths, ns = D[(n, ls)]; arcs = P[lk][2]
    if len(pins) == 0: print('   %s %s: FAIL no PIN lines' % (n, ls)); continue
    bad = sum(1 for v in pins.values() for x in v[:4] if x is None)
    print('-- %s %s (%s lib): %d SRAMs, %d pins, %d slew values unreadable' % (n, ls, lk, int(ns or 0), len(pins), bad))
    for c in CLS:
        mx = [x for (i, p), v in pins.items() if cl(p) == c for x in v[0:2] if x is not None]
        mn = [x for (i, p), v in pins.items() if cl(p) == c for x in v[2:4] if x is not None]
        last = axis_last(arcs, 'constrained_pin_transition', lambda key: key[0] == c and 'constraint' in key[3])
        if c.startswith('clk'): last = axis_last(arcs, 'related_pin_transition', lambda key: key[2] == c and 'constraint' in key[3])
        if c == 'dout1': last = None
        w = max(mx) if mx else None
        print('   %-6s pins %3d  worst slew max-analysis %s  min-analysis %s  last index on its axis %s  %s' % (c, len([1 for (i, p) in pins if cl(p) == c]), f4(w), f4(max(mn) if mn else None), f4(last), '' if last is None or w is None else ('PAST' if w > last else 'within')))
print('== A1 part 3: constraint at the routed slews, extrapolated vs capped at the last index, per pin class')
print('   error = extrapolated minus capped (setup: positive = extrapolation asks for more setup time). margin = worst class slack minus max |error|.')
for n, ls, lk in R:
    pins, paths, ns = D[(n, ls)]; arcs = P[lk][2]
    if len(pins) == 0: continue
    print('-- %s %s (%s lib)' % (n, ls, lk))
    for c in INP:
        res = {}
        for (inst, port), v in pins.items():
            if cl(port) == c: pass
            else: continue
            for key, rec in arcs.items():
                if key[0] == c and key[3] in ('rise_constraint', 'fall_constraint'): pass
                else: continue
                chk = 'setup' if 'setup' in key[1] else 'hold' if 'hold' in key[1] else None
                if chk is None or len(rec[0]) < 2: continue
                e = 0 if key[3] == 'rise_constraint' else 1; ds = v[e] if chk == 'setup' else v[2 + e]
                ce = 0 if key[1].endswith('rising') else 1; cv = pins.get((inst, key[2])); sl = v[4] if chk == 'setup' else v[5]
                if ds is None or cv is None: continue
                r = res.setdefault(chk, {'n': set(), 'err': None, 'slack': None, 'slew': None})
                r['n'].add((inst, port))
                if sl is not None and (r['slack'] is None or sl < r['slack']): r['slack'] = sl
                for cs in (cv[ce], cv[2 + ce]):
                    if cs is None: continue
                    vin = {'constrained_pin_transition': ds, 'related_pin_transition': cs}
                    if any(x not in vin for x in rec[0]): continue
                    ex, cp = look(rec, vin, False), look(rec, vin, True)
                    t = (abs(ex - cp), ex - cp, ex, cp, ds, cs, '%s/%s' % (inst, port), key[3])
                    if r['err'] is None or t[0] > r['err'][0]: r['err'] = t
                    if r['slew'] is None or (ds, t[0]) > (r['slew'][4], r['slew'][0]): r['slew'] = t
        for chk in ('setup', 'hold'):
            r = res.get(chk)
            if r is None or r['err'] is None: print('   %-6s %-5s no arcs evaluated' % (c, chk)); continue
            t, w = r['err'], r['slew']
            print('   %-6s %-5s pins %3d  worst slack %s  max |error| %.4f (extrap %.4f vs capped %.4f; data slew %.4f, clk slew %.4f; %s %s)  margin %s' % (c, chk, len(r['n']), f4(r['slack']), t[0], t[2], t[3], t[4], t[5], t[6], t[7], f4(None if r['slack'] is None else r['slack'] - t[0])))
            if c in ('addr0', 'addr1'): print('                at the worst data slew %.4f (%s, clk slew %.4f, %s): extrapolated %.4f, capped %.4f' % (w[4], w[6], w[5], w[7], w[2], w[3]))
print('== A1 part 4: worst slack ending on addr0 / addr1 (report_checks -to the class pins), tool library time vs Liberty')
for n, ls, lk in R:
    pins, paths, ns = D[(n, ls)]; arcs = P[lk][2]
    for c in ('addr0', 'addr1'):
        for d in ('max', 'min'):
            print('   %s %-4s %s %s: %s' % (n, ls, c, 'setup' if d == 'max' else 'hold', pathcheck(paths.get((c, d), []), arcs)))
PY
python3 $O/a1.py dump "$TT" $SS $FF | tee $O/A1_tables.txt || echo 'FAIL: A1 table dump'
for c in max_ss_100C_1v60:$SS max_ff_n40C_1v95:$FF min_ff_n40C_1v95:$FF; do n=${c%%:*}; E=${c#*:}
  for ls in flow est; do L=""; [ $ls = est ] && L=$E; T=$O/${n}_$ls.tcl
    grep -E '^(read_liberty|read_db|read_spef)( |$)' $CPD/$n.tcl | awk -v L="$L" -v B="$B" '{ if (length(L) > 0 && index($0, "sky130_sram_macros/lib/" B "_TT_1p8V_25C.lib")) print "read_liberty {" L "}"; else print }' | sed -E "s#[^ {]*so_ef854d9_eco2/final/#$RD/final/#" > $T
    printf 'read_sdc {%s}\nset_propagated_clock [all_clocks]\nsource %s\nexit\n' $PWD/syn/constraints.sdc $O/body.tcl >> $T
    [ "$(grep -c "$RD/final/" $T)" = 2 ] || { echo "STOP: $T does not read the p63 odb and spef"; exit 1; }
    if [ $ls = est ]; then { [ "$(grep -c -F "$E" $T)" = 1 ] && [ "$(grep -c '_TT_1p8V_25C' $T)" = 0 ]; } || { echo "STOP: $T SRAM library not swapped"; exit 1; }
    else [ "$(grep -c '_TT_1p8V_25C' $T)" = 1 ] || { echo "STOP: $T has no TT SRAM library"; exit 1; }; fi
    t0=$(date +%s); ( timeout 1800 openroad -no_init -no_splash -exit $T > $O/${n}_$ls.log 2>&1 < /dev/null ); rc=$?
    echo "== STA $n $ls: openroad rc $rc, $(( $(date +%s) - t0 )) s, $(grep -c '^PIN ' $O/${n}_$ls.log) PIN lines, $(grep -c -E 'ERROR|REPORT_ERR' $O/${n}_$ls.log) error lines"
  done
done
python3 $O/a1.py analyze "$TT" $SS $FF $O | tee $O/A1_slew_error_slack.txt || echo 'FAIL: A1 analysis'
echo "== outputs in $O: E8.txt B5.txt A1_tables.txt A1_slew_error_slack.txt, 6 STA logs"
