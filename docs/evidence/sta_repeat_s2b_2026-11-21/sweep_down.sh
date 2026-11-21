# downward period sweep of s2b at 9 corners: SDC of record with only the two -period lines changed
set -u
C=$HOME/s_sweepdown_2026-11-21; M=$HOME/mnist_cnn_asic; P=$M/docs/evidence/path_groups_s2b_2026-11-18
cd "$C"
for p in 14.5 14.0 13.5; do
  sed "s/-period 15.5/-period $p/" "$M/syn/constraints_t1550.sdc" > "sdc_$p.sdc"
  n=$(diff "$M/syn/constraints_t1550.sdc" "sdc_$p.sdc" | grep -c '^>')
  if [ "$n" = 2 ]; then :; else echo "STOP $n lines differ at $p"; exit 1; fi
  for f in "$P"/*_*_*.tcl; do
    c=$(basename "$f" .tcl); o=p${p}_$c
    if [ -f "$o.log" ]; then echo "STOP $o exists"; exit 1; fi
    sed "s#$M/syn/constraints_t1550.sdc#$C/sdc_$p.sdc#" "$f" > "$o.tcl"
    if [ "$(grep -c "sdc_$p.sdc" "$o.tcl")" = 1 ]; then :; else echo "STOP sdc path not replaced in $o"; exit 1; fi
    t0=$(date +%s)
    prlimit --as=3000000000 timeout 1800 openroad -no_splash -exit "$o.tcl" < /dev/null > "$o.log" 2>&1; rc=$?
    echo "$p $c rc=$rc s=$(( $(date +%s) - t0 )) setup $(grep 'PG all max 1 ' "$o.log" | awk '{print $5, $6, $7}') hold $(grep 'PG all min 1 ' "$o.log" | awk '{print $5, $6, $7}')"
  done
done
echo "sweep_down done"
