set -u
O=/home/ak_4682/s316_sweep_2026-11-19; M=/home/ak_4682/mnist_cnn_asic; P=$M/docs/evidence/path_groups_s2b_2026-11-18
cd $O
n=$(ls $P/*_*_*.tcl | wc -l); [ "$n" = 9 ] || { echo "STOP $n corner tcl"; exit 1; }
for p in 14.5 14.0 13.5; do
  sed "s/-period 15.5/-period $p/" $M/syn/constraints_t1550.sdc > sdc_$p.sdc
  d=$(diff $M/syn/constraints_t1550.sdc sdc_$p.sdc | grep -c '^>'); [ "$d" = 2 ] || { echo "STOP $d lines differ at $p"; exit 1; }
  for f in $P/*_*_*.tcl; do
    c=$(basename $f .tcl); t=p${p}_$c
    [ -e $t.log ] && { echo "STOP $t.log exists"; exit 1; }
    sed -e "s#$M/syn/constraints_t1550.sdc#$O/sdc_$p.sdc#" -e 's#^exit$#report_checks -path_delay max -digits 4\nreport_checks -path_delay min -digits 4\nexit#' $f > $t.tcl
    [ "$(grep -c sdc_$p.sdc $t.tcl)" = 1 ] && [ "$(grep -c '^report_checks' $t.tcl)" = 2 ] || { echo "STOP tcl edit failed $t"; exit 1; }
    s=$(date +%s); prlimit --as=3000000000 timeout 1800 openroad -no_splash -exit $t.tcl < /dev/null > $t.log 2>&1; r=$?
    echo "$p $c rc=$r sec $(( $(date +%s) - s )) setup $(grep 'PG all max 1 ' $t.log | awk '{print $5}') hold $(grep 'PG all min 1 ' $t.log | awk '{print $5}')" | tee -a summary.txt
  done
done
echo DONE | tee -a summary.txt
