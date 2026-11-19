set -u
O=/home/ak_4682/s3pv_gds_2026-11-19; F=/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final
cd $O
for k in klayout magic; do [ -e c_$k.txt ] && { echo "STOP c_$k.txt exists"; exit 1; }; done
for p in openroad magic klayout yosys; do if pgrep -x $p > /dev/null; then echo "STOP $p running"; exit 1; fi; done
TV=""; if command -v /usr/bin/time > /dev/null; then TV="/usr/bin/time -v"; fi
$TV prlimit --as=4000000000 klayout -b -r $O/census.rb -rd inp=$F/klayout_gds/mnist_cnn_top.klayout.gds -rd out=$O/c_klayout.txt > k_klayout.log 2>&1; echo "klayout gds rc=$? $(date +%T)"
$TV prlimit --as=4000000000 klayout -b -r $O/census.rb -rd inp=$F/mag_gds/mnist_cnn_top.magic.gds -rd out=$O/c_magic.txt > k_magic.log 2>&1; echo "magic gds rc=$? $(date +%T)"
grep -h 'Maximum resident' k_klayout.log k_magic.log
echo DONE
