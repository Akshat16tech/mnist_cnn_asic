set -u -o pipefail
# Step 1529 (read-only; writes only ~/scratch/s1529). The s1528 slew check on the 6.3 rebuild (repro19, r19_eco): worst
# SRAM clock-pin slew per corner against the 0.75 ns limit OpenSTA applies, all SRAM slew violators, side by side with
# p63 (from ~/scratch/s1528 logs), and the clock net on the worst clk pin. Gate (user 2026-10-12): worst SRAM clock-pin
# slew above 0.75 at any corner, any non-addr SRAM violator, or an addr violator above 0.077 ns prints STOP.
cd $HOME/mnist_cnn_asic
O=$HOME/scratch/s1529; P63=$HOME/scratch/s1528; RD=$HOME/scratch/repro19/mnist_cnn_asic/pnr/openlane/runs/r19_eco
CPD=docs/evidence/clock_period_eco2_2026-09-30; DEF=$RD/final/def/mnist_cnn_top.def
[ -e $O ] && { echo "STOP: $O exists"; exit 1; }
for f in $DEF $RD/final/odb/mnist_cnn_top.odb $P63/body.tcl $P63/max_ss_100C_1v60.log; do [ -s $f ] || { echo "FAIL: missing $f"; exit 1; }; done
[ "$(sha256sum $HOME/scratch/s1528.sh | cut -c1-16)" = 0b2fb26be17c556b ] || { echo "STOP: ~/scratch/s1528.sh is not the script that produced the p63 logs"; exit 1; }
command -v openroad > /dev/null || { echo "FAIL: openroad not on PATH"; exit 1; }
CORN=$(ls $CPD/*.tcl | xargs -n 1 basename | sed 's/\.tcl$//' | grep -E '^(nom|min|max)_(tt|ss|ff)_' | sort | tr '\n' ' ')
[ "$(echo $CORN | wc -w)" = 9 ] || { echo "FAIL: expected 9 corners, found: $CORN"; exit 1; }
mkdir -p $O; sed '/^foreach d {max min} {/,$d' $P63/body.tcl > $O/body.tcl; grep -q 'report_checks' $O/body.tcl && { echo "STOP: body.tcl trim failed"; exit 1; }
for n in $CORN; do T=$O/$n.tcl
  grep -E '^(read_liberty|read_db|read_spef)( |$)' $CPD/$n.tcl | sed -E "s#[^ {]*so_ef854d9_eco2/final/#$RD/final/#" > $T
  printf 'read_sdc {%s}\nset_propagated_clock [all_clocks]\nsource %s\nexit\n' $PWD/syn/constraints.sdc $O/body.tcl >> $T
  [ "$(grep -c "$RD/final/" $T)" = 2 ] || { echo "STOP: $T does not read the r19_eco odb and spef"; exit 1; }
  t0=$(date +%s); ( timeout 1800 openroad -no_init -no_splash -exit $T > $O/$n.log 2>&1 < /dev/null ); rc=$?
  echo "== STA r19_eco $n: openroad rc $rc, $(( $(date +%s) - t0 )) s, $(grep -c '^PIN ' $O/$n.log) PIN lines, $(grep -c -E 'ERROR|REPORT_ERR' $O/$n.log) error lines"
done
python3 - $O $P63 $DEF $CORN <<'PY' | tee $O/report.txt
import sys, re, os
O, P63, DEF, CORN = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4:]
VL = re.compile(r'^\s*(\S+)\s+(-?\d+\.\d+)\s+(-?\d+\.\d+)\s+(-?\d+\.\d+)\s+\((VIOLATED|MET)\)')
def num(x):
    try: return float(x)
    except ValueError: return None
def rd(p):
    pins, sec, cur = {}, {}, None
    if os.path.exists(p) == False: return pins, sec
    for l in open(p, errors='replace'):
        l = l.rstrip('\n')
        if l.startswith('PIN '):
            f = l.split()
            if len(f) >= 7: pins[(' '.join(f[1:-5]), f[-5])] = [num(x) for x in f[-4:]]
        elif l.startswith('MARK end'): cur = None
        elif l.startswith('MARK '): cur = l[5:].strip(); sec[cur] = []
        elif cur: sec[cur].append(l)
    return pins, sec
def cl(p): return re.sub(r'\[.*', '', p)
def ws(v): return max([x for x in v[0:2] if x is not None] or [0.0])
LIM = 0.75; gate, fail = [], []
print('== worst SRAM pin slew per class, r19_eco (rebuild) vs p63 (signoff), limit %.2f ns from syn/constraints.sdc:49' % LIM)
print('   %-18s %-6s %-36s %-8s %-8s %-8s %-8s' % ('corner', 'class', 'worst pin (r19_eco)', 'r19', 'slack', 'p63', 'r19-p63'))
for n in CORN:
    R, S = rd(os.path.join(O, n + '.log')), rd(os.path.join(P63, n + '.log'))
    if len(R[0]) == 0: fail.append(n + ' no PIN lines'); print('   %s FAIL no PIN lines' % n); continue
    for c in ('clk0', 'clk1', 'csb0', 'csb1', 'web0', 'din0'):
        r = sorted(((ws(v), '%s/%s' % k) for k, v in R[0].items() if cl(k[1]) == c), reverse=True)
        s = sorted((ws(v) for k, v in S[0].items() if cl(k[1]) == c), reverse=True)
        if len(r) == 0: continue
        print('   %-18s %-6s %-36s %.4f   %+.4f  %s   %s' % (n, c, r[0][1][:36], r[0][0], LIM - r[0][0], '%.4f' % s[0] if s else 'n/a   ', '%+.4f' % (r[0][0] - s[0]) if s else 'n/a'))
        if c.startswith('clk') and r[0][0] > LIM: gate.append('%s %s slew %.4f > %.2f' % (n, r[0][1], r[0][0], LIM))
    vs = R[1].get('violators')
    if vs is None or any(l.startswith('REPORT_ERR') for l in vs): fail.append(n + ' violators report missing'); continue
    insts = set(i for i, p in R[0])
    sv = [m for m in (VL.match(l) for l in vs) if m and m.group(5) == 'VIOLATED' and m.group(1).rsplit('/', 1)[0] in insts]
    na = [m for m in sv if cl(m.group(1).rsplit('/', 1)[1]) not in ('addr0', 'addr1')]
    hi = [m for m in sv if cl(m.group(1).rsplit('/', 1)[1]) in ('addr0', 'addr1') and float(m.group(3)) > 0.077]
    alln = len([m for m in (VL.match(l) for l in vs) if m and m.group(5) == 'VIOLATED'])
    p63n = len([1 for l in S[1].get('violators', []) if VL.match(l) and '(VIOLATED)' in l])
    print('   %-18s violators: %d in design (p63 %d), %d on SRAM pins, %d non-addr, %d addr above 0.077' % (n, alln, p63n, len(sv), len(na), len(hi)))
    for m in na + hi: gate.append('%s %s limit %s slew %s' % (n, m.group(1), m.group(2), m.group(3)))
    nm = [k for k in R[1] if k.startswith('verbose NAMED')]
    if nm:
        lim = [re.search(r'max slew\s+(-?\d+\.\d+)', l) for l in R[1][nm[0]]]; lim = [m.group(1) for m in lim if m]
        if lim and abs(float(lim[0]) - LIM) > 1e-6: gate.append('%s: OpenSTA limit on the named pin is %s, not %.2f' % (n, lim[0], LIM))
if fail: print('== FAIL (missing data): ' + '; '.join(fail)); sys.exit(0)
if gate:
    print('== STOP: decision reopens (user 2026-10-12). %d finding(s):' % len(gate)); [print('   ' + g) for g in gate]; sys.exit(0)
print('== GATE PASS: r19_eco worst SRAM clock-pin slew <= %.2f at all 9 corners; no non-addr SRAM violator; no addr violator above 0.077' % LIM)
R = rd(os.path.join(O, [n for n in CORN if n.startswith('max_ss')][0] + '.log'))[0]
w, inst, port = max((ws(v), k[0], k[1]) for k, v in R.items() if k[1] in ('clk0', 'clk1'))
print('== worst SRAM clock pin at max_ss in r19_eco: %s/%s %.4f; its net in the r19_eco DEF:' % (inst, port, w))
unit, rec, inside, hit = 1000.0, '', False, None
for line in open(DEF, errors='replace'):
    s = line.strip()
    if s.startswith('UNITS DISTANCE MICRONS'): unit = float(s.split()[3])
    if s.startswith('NETS '): inside = True; continue
    if s.startswith('END NETS'): break
    if inside == False: continue
    rec += ' ' + s
    if s.endswith(';'):
        if re.search(r'\(\s*%s\s+%s\s*\)' % (re.escape(inst), port), rec.split('+')[0].replace('\\', '')): hit = rec.strip(); break
        rec = ''
if hit is None: print('   net not found'); sys.exit(0)
k = min([hit.index(x) for x in ('+ ROUTED', '+ FIXED') if x in hit] or [len(hit)])
tok = hit[k:].replace('(', ' ( ').replace(')', ' ) ').split(); L, prev, i = 0, None, 0
while i < len(tok):
    x = tok[i]
    if x in ('NEW', 'ROUTED', 'FIXED'): prev = None; i += 1; continue
    if x == 'RECT': i += 6; continue
    if x == 'VIRTUAL': prev = (tok[i + 2], tok[i + 3]); i += 5; continue
    if x == '(':
        j = tok.index(')', i); a = tok[i + 1:j]
        if len(a) >= 2 and prev is not None:
            cx = prev[0] if a[0] == '*' else a[0]; cy = prev[1] if a[1] == '*' else a[1]
            L += abs(float(cx) - float(prev[0])) + abs(float(cy) - float(prev[1])); prev = (cx, cy)
        elif len(a) >= 2: prev = (a[0], a[1])
        i = j + 1; continue
    i += 1
conn = re.findall(r'\(\s*(\S+)\s+(\S+)\s*\)', hit.split('+')[0])
print('   %s: %.2f um routed, %d connections: %s' % (hit.split()[1], L / unit, len(conn), '; '.join('%s/%s' % c for c in conn).replace('\\', '')[:700]))
PY
echo "== outputs in $O: report.txt, 9 STA logs"
