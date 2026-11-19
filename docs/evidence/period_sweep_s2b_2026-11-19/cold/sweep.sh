set -u
C=/home/ak_4682/s3cold_2026-11-19; M=/home/ak_4682/mnist_cnn_asic; CC=$M/docs/evidence/corner_checks_s2b_2026-11-18
cd $C
for p in 16.0 16.5 17.0; do
  [ -f n40_$p.log ] && { echo "STOP exists"; exit 1; }
  sed "s/-period 15.5/-period $p/" $M/syn/constraints_t1550.sdc > sdc_$p.sdc
  n=$(diff $M/syn/constraints_t1550.sdc sdc_$p.sdc | grep -c '^>'); [ "$n" = 2 ] || { echo "STOP $n lines differ at $p"; exit 1; }
  sed "s#$M/syn/constraints_t1550.sdc#$C/sdc_$p.sdc#" $CC/ss_n40C.tcl > n40_$p.tcl
  [ "$(grep -c sdc_$p.sdc n40_$p.tcl)" = 1 ] || { echo "STOP sdc path not replaced at $p"; exit 1; }
  prlimit --as=3000000000 timeout 1800 openroad -no_splash -exit n40_$p.tcl < /dev/null > n40_$p.log 2>&1
  echo "period $p rc=$? setup $(grep 'PG all max 1 ' n40_$p.log | awk '{print $5, $6, $7}') hold $(grep 'PG all min 1 ' n40_$p.log | awk '{print $5, $6, $7}')"
done
