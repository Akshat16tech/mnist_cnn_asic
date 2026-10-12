set -u
# Step 1520 (read-only, no OpenROAD): classify the 238 drivers in ~/scratch/s1519/drivers.txt from the p63_19ns_eco
# final DEF. Prints counts by instance-name prefix and by output pin, the first STA-0323 line of the s1519 run-2 log,
# each driver's master cell (COMPONENTS) and whether its (instance, pin) appears in any net of the NETS section.
# Gate: benign only if every driver is a tie-cell output, or a clkload (CTS dummy load) output with no net.
# Missing data = FAIL. Writes only ~/scratch/s1520.
O=$HOME/scratch/s1520; DRV=$HOME/scratch/s1519/drivers.txt; R2=$HOME/scratch/s1519/r2.log
DEF=$HOME/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco/final/def/mnist_cnn_top.def
[ -e $O ] && { echo "STOP: $O exists"; exit 1; }
for f in $DRV $R2 $DEF; do [ -s $f ] || { echo "FAIL: missing or empty $f"; exit 1; }; done
mkdir -p $O; echo "== DEF $DEF ($(du -h $DEF | cut -f1)); drivers $(grep -c . $DRV)"
echo "== first STA-0323 line in s1519 run-2 log:"; grep -m1 -n 'STA-0323' $R2 | cut -c1-240 || echo "   none found"
python3 - $DRV $DEF $O/classified.tsv <<'PY'
import sys, re
from collections import Counter
drv_f, def_f, out = sys.argv[1:4]
un = lambda s: s.replace('\\', '')
D = [l.strip() for l in open(drv_f) if l.strip()]
print('== drivers read: %d' % len(D))
split = []
for d in D:
    i = d.rfind('/')
    split.append((un(d[:i]), d[i + 1:]) if i > 0 else (None, d))
print('== by instance-name prefix: %s' % Counter(re.match(r'[A-Za-z_]*', s[0] or 'PORT:').group(0) or 'digits/other' for s in split).most_common(10))
print('== by output pin: %s' % Counter(s[1] for s in split).most_common(10))
want = set(s[0] for s in split if s[0])
comp, conn, sec, buf = {}, set(), None, ''
with open(def_f, errors='replace') as f:
    for line in f:
        t = line.strip()
        if t.startswith('COMPONENTS '): sec = 'C'; continue
        if t.startswith('END COMPONENTS'): sec = None; continue
        if t.startswith('NETS '): sec = 'N'; buf = ''; continue
        if t.startswith('END NETS'): sec = None; continue
        if sec == 'C' and t.startswith('- '):
            x = t.split()
            if len(x) > 2 and un(x[1]) in want: comp[un(x[1])] = x[2]
        elif sec == 'N':
            buf += ' ' + t
            if t.endswith(';'):
                for m in re.finditer(r'\(\s*(\S+)\s+(\S+)\s*\)', buf):
                    if un(m.group(1)) in want: conn.add((un(m.group(1)), m.group(2)))
                buf = ''
print('== DEF: masters found for %d of %d driver instances; (instance, pin) pairs found in NETS: %d' % (len(comp), len(want), len(conn)))
rows, bad, miss = [], [], []
for (inst, pin), d in zip(split, D):
    if inst is None: miss.append(d + ' (port, not an instance)'); m = '-'; innet = False
    else:
        m = comp.get(inst); innet = (inst, pin) in conn
        if m is None: miss.append(d + ' (instance not in COMPONENTS)')
    tie = bool(m) and '__conb' in m
    cl = bool(inst) and inst.startswith('clkload')
    cls = 'tie' if tie else 'clkload_no_net' if (cl and not innet) else 'OTHER'
    if cls == 'OTHER' and m is not None and inst is not None: bad.append((d, m, innet))
    rows.append('%s\t%s\t%s\t%s' % (d, m, 'in_net' if innet else 'no_net', cls))
open(out, 'w').write('driver\tmaster\tnet\tclass\n' + '\n'.join(rows) + '\n')
print('== by master: %s' % Counter(r.split('\t')[1] for r in rows).most_common(10))
print('== by class: %s' % Counter(r.split('\t')[3] for r in rows).most_common())
print('== clkload drivers in a net: %d' % sum(1 for (i, p) in split if i and i.startswith('clkload') and (i, p) in conn))
for x in miss[:20]: print('   MISSING: %s' % x)
for d, m, innet in bad[:40]: print('   OTHER: %s (%s, %s)' % (d, m, 'in net' if innet else 'no net'))
if miss: print('VERDICT FAIL: %d drivers with missing data' % len(miss)); sys.exit(1)
if bad: print('VERDICT LISTED: %d drivers are neither tie outputs nor clkload outputs without a net (named above, first 40)' % len(bad)); sys.exit(2)
print('VERDICT BENIGN: all %d are tie-cell outputs or clkload outputs with no net' % len(D))
PY
echo "== python rc $?; table in $O/classified.tsv"
