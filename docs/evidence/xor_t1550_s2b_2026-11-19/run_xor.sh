set -u
cd /home/ak_4682/s329_xor_2026-11-19
while pgrep -f magicdnull > /dev/null; do sleep 30; done
echo "start $(date '+%T')"
R=/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs
prlimit --as=4000000000 ruby /home/ak_4682/.local/lib/python3.10/site-packages/openlane/scripts/klayout/xor.drc --output xor_full.xml --top mnist_cnn_top --threads 1 $R/p119_final_t1550/final/gds/mnist_cnn_top.gds $R/p119_final_t1550_s2b/final/gds/mnist_cnn_top.gds > xor_full.log 2>&1
echo "rc=$? $(date '+%T')"
grep -c "<item>" xor_full.xml; tail -3 xor_full.log
