set -u
# Step 1490 (1488 stopped at the parser check: net names keep their escapes, totals sum per-net values rounded to 0.1 um): 4.1 macro table on the signed-off 19 ns database p63_19ns_eco with the committed baseline method
# (docs/evidence/macro_baseline_2026-10-06: body.tcl and the two corner wrappers, paths changed only). The baseline's
# log parser was not kept, so parse_macro.py is new: it is first checked by re-deriving the committed per_macro.csv and
# macro_nets.csv from the committed baseline logs (must match exactly). Read-only on runs and repo; writes ~/scratch/s1488.
OUT=$HOME/scratch/s1490; R=$HOME/mnist_cnn_asic; B=$R/docs/evidence/macro_baseline_2026-10-06
RD=$HOME/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco/final
[ -e $OUT ] && { echo "STOP: $OUT exists"; exit 1; }
for f in $B/body.tcl $B/max_ss_100C_1v60.tcl $B/min_ff_n40C_1v95.tcl $B/max_ss_100C_1v60.log $B/min_ff_n40C_1v95.log $B/per_macro.csv $B/macro_nets.csv $RD/odb/mnist_cnn_top.odb $RD/spef/max/mnist_cnn_top.max.spef $RD/spef/min/mnist_cnn_top.min.spef $R/syn/constraints.sdc; do [ -s $f ] || { echo "STOP: missing $f"; exit 1; }; done
grep -q 'create_clock -name clk -period 19 ' $R/syn/constraints.sdc || { echo "STOP: syn/constraints.sdc is not the 19 ns SDC"; exit 1; }
mkdir -p $OUT/check
cat > $OUT/parse_macro.py <<'PY'
"""Parse the body.tcl logs (MDBU, MINST, MNET, MSLK, MALL lines) of a max_ss and a min_ff run into per_macro.csv,
macro_nets.csv and summary.txt. Usage: parse_macro.py max_ss.log min_ff.log outdir"""
import re, sys
from collections import defaultdict
mx, mn, out = sys.argv[1:4]
def lines(p): return [l.split() for l in open(p, errors='replace') if l.startswith('M')]
def nm(s): return s.replace('\\', '')
L = lines(mx); dbu = float([l[1] for l in L if l[0] == 'MDBU'][0])
inst = {}; order = []; nets = []
for l in L:
    if l[0] == 'MINST':
        n = nm(l[1]); inst[n] = (int(l[2]), int(l[3]), l[6]); order.append(n)
    elif l[0] == 'MNET':
        nets.append((nm(l[1]), l[2], l[3], int(l[4]) / dbu, (int(l[5]) / dbu) if int(l[5]) >= 0 else None, int(l[6])))
def slk(p):
    d = {}
    for l in lines(p):
        if l[0] == 'MSLK': d[(nm(l[1]), l[2])] = l[3]
        if l[0] == 'MALL': d[('ALL', l[1])] = l[2]
    return d
S, H = slk(mx), slk(mn)
with open(out + '/macro_nets.csv', 'w') as f:
    f.write('macro,pin,net,hpwl_um,routed_um,terms\n')
    for m, pin, net, hp, rl, nt in nets: f.write('%s,%s,%s,%.1f,%s,%d\n' % (m, pin, net, hp, '%.1f' % rl if rl is not None else 'NA', nt))
with open(out + '/per_macro.csv', 'w') as f:
    f.write('macro,x_um,y_um,orient,nets,hpwl_um,routed_nets,routed_um,max_net_um,setup_from_ss,setup_to_ss,hold_from_ff,hold_to_ff\n')
    for m in sorted(order):
        e = [n for n in nets if n[0] == m]; r = [n[4] for n in e if n[4] is not None]
        f.write('%s,%d,%d,%s,%d,%d,%d,%d,%d,%s,%s,%s,%s\n' % (m, round(inst[m][0] / dbu), round(inst[m][1] / dbu), inst[m][2], len(e), round(sum(n[3] for n in e)), len(r), round(sum(r)), round(max(r)) if r else 0,
                S.get((m, 'setup_from'), 'NA'), S.get((m, 'setup_to'), 'NA'), H.get((m, 'hold_from'), 'NA'), H.get((m, 'hold_to'), 'NA')))
def grp(pin): return re.sub(r'[0-9]*(\[.*)?$', '', pin)
D = {}
for m, pin, net, hp, rl, nt in nets:
    d = D.setdefault(net, {'hp': round(hp, 1), 'rl': round(rl, 1) if rl is not None else None, 'nt': nt, 'macros': set(), 'groups': set()}); d['macros'].add(m); d['groups'].add(grp(pin))
G = defaultdict(list)
for net, d in D.items(): G['+'.join(sorted(d['groups']))].append((net, d))
tot = sum(d['rl'] or 0 for d in D.values())
s = ['pin-net entries %d (per macro pin); distinct nets %d; nets touching 2+ macros %d (max %d macros); nets touching 2+ pin groups %d' % (len(nets), len(D), sum(1 for d in D.values() if len(d['macros']) > 1), max(len(d['macros']) for d in D.values()), sum(1 for d in D.values() if len(d['groups']) > 1)),
     'distinct-net routed length %d um (HPWL %d um)' % (round(tot), round(sum(d['hp'] for d in D.values())))]
for g, v in sorted(G.items(), key=lambda kv: -sum(d['rl'] or 0 for n, d in kv[1])):
    r = sum(d['rl'] or 0 for n, d in v)
    s.append('group %-12s distinct nets %3d, routed %7d um (%4.1f %%), mean %5d um, max terms %d' % (g, len(v), round(r), 100 * r / tot, round(r / len(v)), max(d['nt'] for n, d in v)))
top = sorted(D.items(), key=lambda kv: -(kv[1]['rl'] or 0))[:4]
s.append('longest distinct nets: ' + '; '.join('%s %d um, %d terms, %d macros, %s' % (n, round(d['rl'] or 0), d['nt'], len(d['macros']), '+'.join(sorted(d['groups']))) for n, d in top))
def worst(T, k): v = [(float(T[(m, k)]), m) for m in order if T.get((m, k), 'none') not in ('none', 'NA')]; return min(v) if v else (float('nan'), '-')
for lab, T, k in (('worst setup from SRAM (max_ss)', S, 'setup_from'), ('worst setup into SRAM (max_ss)', S, 'setup_to'), ('worst hold from SRAM (min_ff)', H, 'hold_from'), ('worst hold into SRAM (min_ff)', H, 'hold_to')):
    v, m = worst(T, k); s.append('%s %.6f ns at %s' % (lab, v, m))
s.append('control: whole-design max_ss setup %s, min_ff hold %s' % (S.get(('ALL', 'setup'), 'NA'), H.get(('ALL', 'hold'), 'NA')))
open(out + '/summary.txt', 'w').write('\n'.join(s) + '\n'); print('\n'.join(s))
PY
echo "== parser check on the committed baseline logs"
python3 $OUT/parse_macro.py $B/max_ss_100C_1v60.log $B/min_ff_n40C_1v95.log $OUT/check > $OUT/check/parse.out 2>&1 || { echo "STOP: parser failed on the baseline logs"; cat $OUT/check/parse.out; exit 1; }
P1=MISMATCH; cmp -s $OUT/check/per_macro.csv $B/per_macro.csv && P1=IDENTICAL; P2=MISMATCH; cmp -s $OUT/check/macro_nets.csv $B/macro_nets.csv && P2=IDENTICAL
echo "   per_macro.csv $P1, macro_nets.csv $P2"; head -n 2 $OUT/check/summary.txt
for k in 'distinct nets 415' 'nets touching 2+ macros 32' 'routed length 88777 um (HPWL 81330 um)'; do grep -qF "$k" $OUT/check/summary.txt && echo "   summary has: $k" || echo "   summary MISSING: $k"; done
[ $P1 = IDENTICAL ] && [ $P2 = IDENTICAL ] || { diff $OUT/check/per_macro.csv $B/per_macro.csv | head -6; diff $OUT/check/macro_nets.csv $B/macro_nets.csv | head -6; echo "STOP: parser does not reproduce the baseline (nothing run)"; exit 1; }
echo "== STA on p63_19ns_eco (nice, one corner at a time)"
for c in max_ss_100C_1v60 min_ff_n40C_1v95; do
  sed -e "s#pnr/openlane/runs/so_ef854d9_eco2/final#$RD#g" -e "s#source .*body.tcl#source $B/body.tcl#" $B/$c.tcl > $OUT/$c.tcl
  grep -q so_ef854d9 $OUT/$c.tcl && { echo "STOP: old run path left in $c.tcl"; exit 1; }
  T0=$(date +%s); ( cd $R && timeout 2400 nice openroad -no_init -no_splash -exit $OUT/$c.tcl < /dev/null > $OUT/$c.log 2>&1 ); echo "   $c rc $? in $(( $(date +%s) - T0 )) s; MINST $(grep -c '^MINST' $OUT/$c.log), MNET $(grep -c '^MNET' $OUT/$c.log), MSLK $(grep -c '^MSLK' $OUT/$c.log)"
done
echo "== tcl vs baseline:"; for c in max_ss_100C_1v60 min_ff_n40C_1v95; do diff $B/$c.tcl $OUT/$c.tcl | grep '^[<>]' | cut -c1-160; done
mkdir -p $OUT/new; python3 $OUT/parse_macro.py $OUT/max_ss_100C_1v60.log $OUT/min_ff_n40C_1v95.log $OUT/new || { echo "STOP: parse of the new logs failed"; exit 1; }
echo "== before (so_ef854d9_eco2, 30 ns, old RTL and floorplan) vs after (p63_19ns_eco, 19 ns): per macro"
python3 - $B/per_macro.csv $OUT/new/per_macro.csv <<'PY' | tee $OUT/compare.txt
import csv, sys
a = {r['macro']: r for r in csv.DictReader(open(sys.argv[1]))}; b = {r['macro']: r for r in csv.DictReader(open(sys.argv[2]))}
print('%-30s %-17s %-17s %-13s %-13s %-21s %-21s %-21s %-21s' % ('macro', 'xy before', 'xy after', 'routed um', 'max net um', 'setup from (ss)', 'setup to (ss)', 'hold from (ff)', 'hold to (ff)'))
for m in sorted(set(a) | set(b)):
    x, y = a.get(m), b.get(m)
    if not x or not y: print('%-30s only in %s' % (m, 'before' if x else 'after')); continue
    print('%-30s %-17s %-17s %-13s %-13s %-21s %-21s %-21s %-21s' % (m, '%s,%s %s' % (x['x_um'], x['y_um'], x['orient']), '%s,%s %s' % (y['x_um'], y['y_um'], y['orient']), '%s>%s' % (x['routed_um'], y['routed_um']), '%s>%s' % (x['max_net_um'], y['max_net_um']),
          '%.3f>%.3f' % (float(x['setup_from_ss']), float(y['setup_from_ss'])), '%.3f>%.3f' % (float(x['setup_to_ss']), float(y['setup_to_ss'])), '%.3f>%.3f' % (float(x['hold_from_ff']), float(y['hold_from_ff'])), '%.3f>%.3f' % (float(x['hold_to_ff']), float(y['hold_to_ff']))))
PY
echo "== END step 1490 (outputs in $OUT; nothing committed)"
