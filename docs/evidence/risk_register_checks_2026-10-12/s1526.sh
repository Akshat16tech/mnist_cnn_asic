set -u -o pipefail
# Step 1526 (read-only, no OpenROAD): the CHECK rows of RISK_REGISTER.md.
# A1 SRAM Liberty addr-pin transition index range vs 0.0739 ns; A5 routed wirelength of the final DEF (post-ECO) and of
# the pre-ECO p51_19ns DEF, against the metric 1,178,394; B3 the net on clkbuf_5_7__f_clk/X and its length (and the
# longest nets); B5 via4 cuts per via in the PDN (DEF VIAS or tech LEF); E8 every LIM-20 line. Writes only ~/scratch/s1526.
O=$HOME/scratch/s1526; R=$HOME/mnist_cnn_asic; RUNS=$HOME/scratch/p51/tree/pnr/openlane/runs
POST=$RUNS/p63_19ns_eco/final/def/mnist_cnn_top.def; PRE=$RUNS/p51_19ns/final/def/mnist_cnn_top.def
PDK=$(grep -o -E '[^ {}]*/sky130A/' $HOME/scratch/s1523/max_ss_100C_1v60.tcl | head -n 1)
B=sky130_sram_1kbyte_1rw1r_8x1024_8; TT=$(ls ${PDK}libs.ref/sky130_sram_macros/lib/${B}_TT*.lib 2>/dev/null | head -n 1)
EST=$R/docs/evidence/sram_corner_est_sta_2026-10-06/lib; TLEF=$(ls ${PDK}libs.ref/sky130_fd_sc_hd/techlef/*nom*.tlef 2>/dev/null | head -n 1)
[ -e $O ] && { echo "STOP: $O exists"; exit 1; }
for f in $POST $PRE "$TT" $EST/${B}_SS_1p6V_100C_EST.lib $EST/${B}_FF_1p95V_n40C_EST.lib "$TLEF"; do [ -s "$f" ] || { echo "FAIL: missing '$f'"; exit 1; }; done
mkdir -p $O; echo "== PDK $PDK; tech LEF $TLEF"
python3 - $TT $EST/${B}_SS_1p6V_100C_EST.lib $EST/${B}_FF_1p95V_n40C_EST.lib <<'PY' | tee $O/A1.txt || echo 'FAIL: A1 block'
import sys, re
def block(t, i):
    i = t.index('{', i); d = 0
    for k in range(i, len(t)):
        d += (t[k] == '{') - (t[k] == '}')
        if d == 0: return t[i + 1:k]
def attr(t, n):
    m = re.search(r'\b%s\s*:\s*"?([^";]*)"?\s*;' % n, t); return m.group(1).strip() if m else None
def idx(t, n):
    m = re.search(r'\b%s\s*\(\s*"([^"]*)"\s*\)' % n, t); return [float(x) for x in m.group(1).replace(',', ' ').split()] if m else None
print('== A1: SRAM Liberty, addr0/addr1 transition index range (worst routed addr slew 0.0739 ns, max_ss)')
for p in sys.argv[1:]:
    t = open(p, errors='replace').read()
    tm = {m.group(1): block(t, m.end() - 1) for m in re.finditer(r'lu_table_template\s*\(\s*"?([^")]*)"?\s*\)\s*\{', t)}
    print('-- %s (library default_max_transition %s)' % (p, attr(t, 'default_max_transition')))
    found = 0
    for m in re.finditer(r'\b(bus|pin)\s*\(\s*"?(addr[01](?:\[\d+\])?)"?\s*\)\s*\{', t):
        b = block(t, m.end() - 1); found += 1
        mx = attr(b, 'max_transition'); hi = []
        for tm_ in re.finditer(r'\btiming\s*\(\s*\)\s*\{', b):
            tb = block(b, tm_.end() - 1); tt = attr(tb, 'timing_type'); rp = attr(tb, 'related_pin')
            for g in re.finditer(r'\b(rise_constraint|fall_constraint)\s*\(\s*"?([^")]*)"?\s*\)\s*\{', tb):
                gb = block(tb, g.end() - 1); tmpl = tm.get(g.group(2), '')
                v = [attr(tmpl, 'variable_%d' % k) for k in (1, 2)]
                for k, var in enumerate(v, 1):
                    ix = idx(gb, 'index_%d' % k) or idx(tmpl, 'index_%d' % k)
                    if var == 'constrained_pin_transition' and ix: hi.append((tt, rp, g.group(1), min(ix), max(ix), len(ix)))
        lo_hi = sorted(set(hi))
        print('   %s %s: max_transition %s; constrained-pin transition index ranges %s' % (m.group(1), m.group(2), mx, ['%s %s %s %.4f..%.4f (%d points)' % x for x in lo_hi[:6]] or 'none found'))
        if found >= 2: break
    if found == 0: print('   addr pins not found')
PY
python3 - $PRE $POST $O/lefvias.json <<'PY' | tee $O/A5_B3_B5.txt || { echo 'FAIL: A5/B3/B5 block'; exit 1; }
import sys, re
def nets(p, section):
    unit, rec, inside, out = 1000.0, '', False, []
    for line in open(p, errors='replace'):
        s = line.strip()
        if s.startswith('UNITS DISTANCE MICRONS'): unit = float(s.split()[3])
        if s.startswith(section + ' '): inside = True; continue
        if s.startswith('END ' + section): break
        if not inside: continue
        rec += ' ' + s
        if s.endswith(';'): out.append(rec.strip()); rec = ''
    return unit, out
def length(r):
    if '+ ROUTED' not in r and '+ FIXED' not in r and '+ COVER' not in r: return 0
    k = min(r.index(w) for w in ('+ ROUTED', '+ FIXED', '+ COVER') if w in r)
    tok = r[k:].replace('(', ' ( ').replace(')', ' ) ').split(); L, prev, i = 0, None, 0
    while i < len(tok):
        x = tok[i]
        if x in ('NEW', 'ROUTED', 'FIXED', 'COVER'): prev = None; i += 1; continue
        if x == 'RECT': i += 6; continue
        if x == 'VIRTUAL': prev = (tok[i + 2], tok[i + 3]); i += 5; continue
        if x == '(':
            j = tok.index(')', i); a = tok[i + 1:j]
            if len(a) >= 2 and prev is not None:
                px, py = prev; cx = px if a[0] == '*' else a[0]; cy = py if a[1] == '*' else a[1]
                L += abs(float(cx) - float(px)) + abs(float(cy) - float(py)); prev = (cx, cy)
            elif len(a) >= 2: prev = (a[0], a[1])
            i = j + 1; continue
        i += 1
    return L
res = {}
for tag, p in (('pre-ECO p51_19ns', sys.argv[1]), ('post-ECO p63_19ns_eco', sys.argv[2])):
    u, N = nets(p, 'NETS'); lens = [(length(r) / u, r.split()[1], r) for r in N]
    tot = sum(x[0] for x in lens); res[tag] = (tot, lens, u, p)
    print('== A5: %s routed wirelength (NETS, Manhattan sum of DEF segments) %.0f um over %d nets' % (tag, tot, len(N)))
print('   metric route__wirelength 1,178,394 um (stale after the ECO); post minus pre %+.0f um' % (res['post-ECO p63_19ns_eco'][0] - res['pre-ECO p51_19ns'][0]))
tot, lens, u, p = res['post-ECO p63_19ns_eco']
hit = [x for x in lens if re.search(r'\(\s*clkbuf_5_7__f_clk\s+X\s*\)', x[2])]
for L, n, r in hit: print('== B3: net on clkbuf_5_7__f_clk/X: %s, %.2f um routed, %d connections' % (n, L, len(re.findall(r'\(\s*\S+\s+\S+\s*\)\s', r.split('+')[0] + ' '))))
if len(hit) == 0: print('== B3: no net with (clkbuf_5_7__f_clk X) found')
print('== longest nets (post-ECO): ' + '; '.join('%s %.2f um' % (n, L) for L, n, r in sorted(lens, reverse=True)[:6]))
u, S = nets(p, 'SPECIALNETS'); V = {}
vin, cur = False, None
for line in open(p, errors='replace'):
    s = line.strip()
    if s.startswith('VIAS '): vin = True; continue
    if s.startswith('END VIAS'): break
    if vin:
        if s.startswith('- '): cur = s.split()[1]; V[cur] = s
        elif cur: V[cur] += ' ' + s
uses = {}
for r in S:
    for t in r.replace('(', ' ').replace(')', ' ').split():
        if re.match(r'^[A-Za-z_][\w.]*$', t): uses[t] = uses.get(t, 0) + 1
v4 = {n: c for n, c in uses.items() if n in V and re.search(r'\bvia4\b', V[n])}
print('== B5: DEF VIAS on layer via4 used in SPECIALNETS: %s' % (v4 or 'none'))
for n in sorted(v4):
    d = V[n]; rc = re.search(r'\+ ROWCOL (\d+) (\d+)', d); nr = len(re.findall(r'RECT\s+via4\b', d))
    print('   %s (DEF VIAS): %s cuts per via (%s); %d uses' % (n, int(rc.group(1)) * int(rc.group(2)) if rc else nr, 'ROWCOL %s x %s' % rc.groups() if rc else 'RECT count', v4[n]))
import json; json.dump({n: c for n, c in uses.items() if n not in V}, open(sys.argv[3], 'w'))
PY
python3 - "$TLEF" $O/lefvias.json <<'PY' | tee -a $O/A5_B3_B5.txt || echo 'FAIL: B5 tech LEF block'
import sys, re, json
t = open(sys.argv[1], errors='replace').read(); uses = json.load(open(sys.argv[2])); n4 = 0
for m in re.finditer(r'^\s*VIA\s+(\S+)[^\n]*\n(.*?)^\s*END\s+\1\b', t, re.S | re.M):
    n, layer, cuts = m.group(1), None, 0
    for l in m.group(2).split('\n'):
        l = l.strip()
        if l.startswith('LAYER'): layer = l.split()[1].rstrip(';')
        elif l.startswith('RECT') and layer == 'via4': cuts += 1
    if cuts == 0: continue
    n4 += 1
    print('   %s (tech LEF via): %d via4 cut(s) per via; %d uses in SPECIALNETS' % (n, cuts, uses.get(n, 0)))
print('   tech LEF vias with a via4 cut: %d' % n4)
PY
echo "== E8: LIM-20 lines (repo, tracked files):" | tee $O/E8.txt; ( cd $R && git grep -n 'LIM-20' | cut -c1-220 ) | tee -a $O/E8.txt
echo "== E8: is LIM-20 a heading or row in WAIVERS.md: $(cd $R && git grep -c -E '(^#+ .*LIM-20|^\| *LIM-20)' -- WAIVERS.md docs/WAIVERS.md 2>/dev/null | tr '\n' ' ')(none means 0)" | tee -a $O/E8.txt
