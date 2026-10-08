set -u
# Step 1439: test the VCD time-origin fix for read_vcd (5.3). Copies ~/scratch/s1438/w.vcd with every timestamp shifted so
# the window starts at 0, counts the top-level clk changes, and reruns the s1438 power report on the shifted file.
I=$HOME/scratch/s1438; OUT=$HOME/scratch/s1439
[ -e $OUT ] && { echo "STOP: $OUT exists"; exit 1; }
for f in $I/w.vcd $I/pw.tcl $I/pw.log; do [ -s $f ] || { echo "STOP: missing $f"; exit 1; }; done
mkdir -p $OUT
python3 - $I/w.vcd $OUT/w0.vcd <<'PY'
import sys
src, dst = sys.argv[1:3]
t0 = None; nt = 0; clk_id = None; clk_n = 0; scope = []; hdr = True
with open(src, errors='replace') as f, open(dst, 'w') as g:
    for l in f:
        if hdr:
            w = l.split()
            if w[:1] == ['$scope']: scope.append(w[2])
            elif w[:1] == ['$upscope']: scope.pop()
            elif w[:1] == ['$var'] and len(scope) == 1 and w[4] == 'clk': clk_id = w[3]
            elif w[:1] == ['$enddefinitions']: hdr = False
            g.write(l); continue
        if l.startswith('#'):
            t = int(l[1:])
            if t0 is None: t0 = t
            g.write('#%d\n' % (t - t0)); nt += 1; continue
        if clk_id is not None and len(l) > 1 and l[0] in '01xz' and l[1:].strip() == clk_id: clk_n += 1
        g.write(l)
print('shifted %d timestamps by %s ps; top-level clk id %s, %d value records in the window (1000 clocks = 2000 edges)' % (nt, t0, clk_id, clk_n))
PY
sed -e "s#$I/w.vcd#$OUT/w0.vcd#" $I/pw.tcl > $OUT/pw.tcl; grep -c "$OUT/w0.vcd" $OUT/pw.tcl | sed 's/^/vcd path replaced in pw.tcl: /'
( cd $HOME/mnist_cnn_asic && timeout 3600 openroad -no_init -no_splash -exit $OUT/pw.tcl ) > $OUT/pw.log 2>&1; echo "== openroad rc $? done $(grep -c 'TCL DONE' $OUT/pw.log)"
grep -E 'STA-1452|Annotated' $OUT/pw.log
python3 - $I/pw.log $OUT/pw.log <<'PY'
import sys, re
def grab(p):
    t = open(p).read(); s = t[t.index('BEGIN_VCD'):t.index('END_VCD')]; d = {}
    for l in s.split('\n'):
        w = l.split()
        if len(w) >= 5 and w[0] in ('Sequential', 'Combinational', 'Clock', 'Macro', 'Total'): d[w[0]] = [float(x) for x in w[1:5]]
    return d
a, b = grab(sys.argv[1]), grab(sys.argv[2])
print('group          | 1438 internal / switching / total (mW) | 1439 internal / switching / total (mW) | switching ratio')
for k in ('Sequential', 'Combinational', 'Clock', 'Macro', 'Total'):
    x, y = a.get(k), b.get(k)
    if x is None or y is None: print(k, 'MISSING'); continue
    r = y[1] / x[1] if x[1] else float('nan')
    print('%-14s | %8.3f %8.3f %8.3f | %8.3f %8.3f %8.3f | %.1f' % (k, x[0]*1e3, x[1]*1e3, x[3]*1e3, y[0]*1e3, y[1]*1e3, y[3]*1e3, r))
PY
echo "== END step 1439"
