#!/bin/bash
# r23_nc2_cmp.sh: read-only compare of runs/r23n_post2 (resume from KLayout.DRC) against the record p119_final_t1550_s2b.
set -u
R=/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs; A=$R/p119_final_t1550_s2b; B=$R/r23n_post2; T=/home/ak_4682/s_231/r23_nc2_cmp
[ -s $B/final/metrics.json ] || { echo "STOP no $B/final/metrics.json"; exit 2; }
[ -e $T ] && { echo "STOP $T exists"; exit 2; }; mkdir -p $T
echo "== steps"; diff <(ls $A | grep '^[0-9]' | tail -n 11 | sed 's/^[0-9]*-//') <(ls $B | grep '^[0-9]' | sed 's/^[0-9]*-//') && echo "step names equal to record steps 19-29"
echo "== final files"; s=0; d=0; m=0; : > $T/differ.txt
while read -r x; do
  if [ ! -f "$B/final/$x" ]; then m=$((m+1)); echo "missing $x" >> $T/differ.txt
  elif cmp -s "$A/final/$x" "$B/final/$x"; then s=$((s+1))
  else d=$((d+1)); case $x in *.gds) n=binary;; *) n=$(diff "$A/final/$x" "$B/final/$x" | grep '^[<>]' | grep -vciE 'date');; esac; echo "differ $x non-date lines $n" >> $T/differ.txt; fi
done < <(cd $A/final && find . -type f | sort)
echo "same $s differ $d missing $m; new final files $(cd $B/final && find . -type f | wc -l)"; cat $T/differ.txt
echo "== netlist new $(sha256sum $B/final/nl/mnist_cnn_top.nl.v | cut -c1-16) record $(sha256sum $A/final/nl/mnist_cnn_top.nl.v | cut -c1-16)"
for g in gds/mnist_cnn_top.gds klayout_gds/mnist_cnn_top.klayout.gds mag_gds/mnist_cnn_top.magic.gds; do echo "-- $g"; python3 -I /home/ak_4682/s_231/gds_cmp_noprefix3.py $A/final/$g $B/final/$g 2>&1 | tail -n 3; done
python3 -I - $A/final/metrics.json $B/final/metrics.json <<'EOF'
import json, re, sys
a, b = (json.load(open(p)) for p in sys.argv[1:3])
ks = sorted(set(a) | set(b)); dk = [k for k in ks if a.get(k) != b.get(k)]
print('== metrics', len(ks), 'differ', len(dk))
for k in dk:
    print('  DIFF', k, 'rec', a.get(k, 'absent'), 'new', b.get(k, 'absent'))
pat = re.compile(r'lvs|drc_error|antenna__violating|illegal_overlap|xor|timing__(setup|hold)__(ws|tns)|max_slew|max_cap|power__total')
for x in ks:
    if pat.search(x):
        print('%-5s %s rec=%s new=%s' % ('same' if a.get(x) == b.get(x) else 'DIFF', x, a.get(x, 'absent'), b.get(x, 'absent')))
EOF
