# 500-image RTL regression, RTL of record, in 3 shards: one build run on image 0, then shards a, b, c in parallel.
set -u
cd $HOME/mnist_cnn_asic/tb/test_top; O=$HOME/s_v12_2026-11-20; G=$HOME/mnist_cnn_asic/scripts/run
echo "start $(date) head $(git log -1 --format=%h)"
IMG_LIST=0 SHARD_RESULTS=$O/shard_a.csv $G/run_guarded.sh v12_build $HOME/runlogs $G/power_watch.sh -- make MODULE=test_gls_list COCOTB_RESULTS_FILE=$O/build.xml
ls -la sim_build/Vtop || exit 1
for s in a b c; do
  case $s in a) L=$(seq -s, 0 166);; b) L=$(seq -s, 167 333);; c) L=$(seq -s, 334 499);; esac
  IMG_LIST=$L SHARD_RESULTS=$O/shard_$s.csv $G/run_guarded.sh v12_$s $HOME/runlogs $G/power_watch.sh -- make MODULE=test_gls_list COCOTB_RESULTS_FILE=$O/shard_$s.xml &
  sleep 20
done
wait
echo "end $(date)"; wc -l $O/shard_*.csv
