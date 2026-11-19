set -u
C=/home/ak_4682/s3cold_2026-11-19; M=/home/ak_4682/mnist_cnn_asic; P=$M/docs/evidence/path_groups_s2b_2026-11-18
cd $C
for f in $P/*_*_*.tcl; do
  c=$(basename $f .tcl); [ -f p17_$c.log ] && { echo "STOP exists"; exit 1; }
  sed "s#$M/syn/constraints_t1550.sdc#$C/sdc_17.0.sdc#" $f > p17_$c.tcl
  [ "$(grep -c sdc_17.0.sdc p17_$c.tcl)" = 1 ] || { echo "STOP sdc path not replaced in $c"; exit 1; }
  prlimit --as=3000000000 timeout 1800 openroad -no_splash -exit p17_$c.tcl < /dev/null > p17_$c.log 2>&1
  r=$P/$c.log
  echo "$c rc=$? setup15.5 $(grep 'PG all max 1 ' $r | awk '{print $5}') setup17 $(grep 'PG all max 1 ' p17_$c.log | awk '{print $5, $6, $7}') hold15.5 $(grep 'PG all min 1 ' $r | awk '{print $5}') hold17 $(grep 'PG all min 1 ' p17_$c.log | awk '{print $5, $6, $7}')"
done
