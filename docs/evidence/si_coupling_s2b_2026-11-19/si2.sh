set -u
cd /home/ak_4682/s328_coupling_2026-11-19
R=/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b; P=/home/ak_4682/mnist_cnn_asic/docs/evidence/path_groups_s2b_2026-11-18
S=$R/final/spef/max/mnist_cnn_top.max.spef
for f in 0.0 2.0; do [ -f max_cc$f.spef ] && { echo "STOP exists"; exit 1; }; python3 si_scale.py $S max_cc$f.spef $f; done
for c in max_ss_100C_1v60 max_ff_n40C_1v95; do for f in 0.0 2.0; do
  sed "s#$S#/home/ak_4682/s328_coupling_2026-11-19/max_cc$f.spef#" $P/$c.tcl > si_${c}_$f.tcl
  grep -c "max_cc$f.spef" si_${c}_$f.tcl > /dev/null || { echo "STOP spef path not replaced in $c"; exit 1; }
  prlimit --as=3000000000 timeout 1800 openroad -no_splash -exit si_${c}_$f.tcl < /dev/null > si_${c}_$f.log 2>&1
  echo "$c cc x$f rc=$? setup $(grep 'PG all max 1 ' si_${c}_$f.log | awk '{print $5, $6, $7}') hold $(grep 'PG all min 1 ' si_${c}_$f.log | awk '{print $5, $6, $7}')"
done; done
