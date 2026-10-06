set -u
# Step 1245 (read-only): trace the repro1 slew FAIL, list the 16 differing step-56 metrics,
# classify repro1 max-slew and fanout violators. Writes nothing outside ~/scratch/s1245.out.
REPO=${REPO:-$HOME/mnist_cnn_asic}
C=${C:-$HOME/scratch/repro_b455bb5/chain}
R=${R:-$HOME/scratch/repro_b455bb5/mnist_cnn_asic/pnr/openlane/runs/repro1}
EV=$REPO/docs/evidence/sram_addr_slew_repair_lib_2026-10-06
CR=56-openroad-stapostpnr/max_ss_100C_1v60/checks.rpt
E=$EV/reports/p4trial_r2/$CR
N=$R/$CR
echo "== A. step56.txt"
if [ -f "$C/step56.txt" ]; then
  n=$(wc -l < "$C/step56.txt"); echo "lines $n"
  if [ "$n" -le 45 ]; then cut -c1-200 "$C/step56.txt"; else grep -inE 'diff' "$C/step56.txt" | cut -c1-200 | head -30; fi
else echo "MISSING $C/step56.txt"; fi
echo "== B. where 0.1362 / 0.4297 could come from (any spelling)"
grep -rnE '0?\.136[0-9]? ?/ ?0?\.4297|0\.4297|0\.1362[^0-9]' "$REPO/docs" 2>/dev/null | cut -c1-200 | head -8
find "$EV" -name 'stage_table*' -print 2>/dev/null | while read -r f; do echo "-- $f"; grep -nE 'max_ss|median|worst' "$f" | cut -c1-200 | head -12; done
echo "== C. address-pin slew at max_ss, step 56 checks.rpt, 6-decimal values"
for f in "$E" "$N"; do [ -f "$f" ] || { echo "MISSING $f"; continue; }; done
python3 - "$E" "$N" <<'PY'
import re, sys
def addr(f):
    v = {}
    sec = None
    for l in open(f):
        m = re.match(r'^max (slew|capacitance|fanout)', l.strip())
        if m: sec = m.group(1); continue
        p = l.split()
        if sec == 'slew' and len(p) >= 4 and re.search(r'u_sram/addr[01]\[', p[0]):
            try: v[p[0]] = float(p[2])
            except ValueError: pass
    return v
res = {}
for tag, f in zip(('trial', 'repro1'), sys.argv[1:]):
    try: v = addr(f)
    except OSError: print(tag, 'MISSING'); continue
    s = sorted(v.values()); res[tag] = v
    if s: print('%-7s addr pins %d, over 0.077 %d, median %.4f, worst %.4f' % (tag, len(s), sum(x > 0.077 for x in s), s[len(s)//2], s[-1]))
    else: print(tag, 'no address pins found in the max slew section')
if len(res) == 2:
    a, b = res['trial'], res['repro1']
    same = sorted(a.items()) == sorted(b.items())
    print('identical pin and slew sets:', 'yes' if same else 'no')
    if not same:
        for k in sorted(set(a) | set(b)):
            if a.get(k) != b.get(k): print('  diff', k, a.get(k), b.get(k))
PY
echo "== D. repro1 violators by section at max_ss (sram pins vs other)"
python3 - "$N" <<'PY'
import re, sys
sec = None; cnt = {}; other = {}
try: lines = open(sys.argv[1]).readlines()
except OSError: print('MISSING', sys.argv[1]); sys.exit(0)
for l in lines:
    m = re.match(r'^max (slew|capacitance|fanout)', l.strip())
    if m: sec = m.group(1); continue
    if sec and 'VIOLATED' in l:
        p = l.split(); kind = 'sram' if 'u_sram/' in p[0] else 'other'
        cnt[(sec, kind)] = cnt.get((sec, kind), 0) + 1
        if kind == 'other': other.setdefault(sec, []).append(' '.join(p)[:150])
for k in sorted(cnt): print('%-12s %-6s %d' % (k[0], k[1], cnt[k]))
for s, ls in sorted(other.items()):
    print('-- non-SRAM %s violators (first 8)' % s)
    for x in ls[:8]: print('  ' + x)
if not cnt: print('no VIOLATED lines found under max slew/capacitance/fanout headers')
PY
echo "== E. antenna metrics source"
ls -d "$R"/*antenna* 2>/dev/null | head -4
date +%H:%M
