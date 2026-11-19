set -u
cd /home/ak_4682/s328_coupling_2026-11-19
P=/home/ak_4682/mnist_cnn_asic/docs/evidence/path_groups_s2b_2026-11-18
S=/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/spef/max/mnist_cnn_top.max.spef
for f in 0.0 2.0; do [ -f max_data$f.spef ] && { echo "STOP exists"; exit 1; }; python3 si_scale2.py $S max_data$f.spef $f; done
for cf in max_ss_100C_1v60:2.0 max_ff_n40C_1v95:0.0 max_ss_100C_1v60:0.0 max_ff_n40C_1v95:2.0; do
  c=${cf%%:*}; f=${cf##*:}
  sed "s#$S#/home/ak_4682/s328_coupling_2026-11-19/max_data$f.spef#" $P/$c.tcl > sid_${c}_$f.tcl
  prlimit --as=3000000000 timeout 1800 openroad -no_splash -exit sid_${c}_$f.tcl < /dev/null > sid_${c}_$f.log 2>&1
  echo "$c data cc x$f rc=$? setup $(grep 'PG all max 1 ' sid_${c}_$f.log | awk '{print $5, $6, $7}') hold $(grep 'PG all min 1 ' sid_${c}_$f.log | awk '{print $5, $6, $7}')"
done
