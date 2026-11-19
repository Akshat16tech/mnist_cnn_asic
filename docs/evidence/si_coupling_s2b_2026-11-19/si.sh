set -u
cd /home/ak_4682/s328_coupling_2026-11-19
P=/home/ak_4682/mnist_cnn_asic/docs/evidence/path_groups_s2b_2026-11-18
echo 'help read_spef' > h.tcl; openroad -exit -no_splash h.tcl > h.log 2>&1
grep -q coupling_reduction_factor h.log || { echo "STOP option missing"; head -5 h.log; exit 1; }
grep -m1 read_spef h.log
for c in max_ss_100C_1v60 max_ff_n40C_1v95; do for f in 0.0 2.0; do
  [ -f si_${c}_$f.log ] && { echo "STOP exists"; exit 1; }
  sed "s#^read_spef #read_spef -coupling_reduction_factor $f #" $P/$c.tcl > si_${c}_$f.tcl
  prlimit --as=3000000000 timeout 1800 openroad -no_splash -exit si_${c}_$f.tcl < /dev/null > si_${c}_$f.log 2>&1
  echo "$c factor $f rc=$? setup $(grep 'PG all max 1 ' si_${c}_$f.log | awk '{print $5, $6, $7}') hold $(grep 'PG all min 1 ' si_${c}_$f.log | awk '{print $5, $6, $7}')"
done; done
