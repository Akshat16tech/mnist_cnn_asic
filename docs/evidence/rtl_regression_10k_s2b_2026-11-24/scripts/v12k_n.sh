set -u
cd $HOME/mnist_cnn_asic/tb/test_top; O=$HOME/s_v12k_2026-11-20; G=$HOME/mnist_cnn_asic/scripts/run
N=$(( $(nproc) - 2 )); if [ $N -lt 1 ]; then N=1; fi
echo "start $(date '+%F %T') head $(git log -1 --format=%h) shards $N"
IMG_LIST=500 SHARD_RESULTS=$O/build.csv $G/run_guarded.sh v12k_build $HOME/runlogs $G/power_watch.sh -- make MODULE=test_gls_list COCOTB_RESULTS_FILE=$O/build.xml
if [ -x sim_build/Vtop ]; then echo "build ok"; else echo "build FAIL"; exit 1; fi
TOT=9500; PER=$(( (TOT + N - 1) / N )); k=0
while [ $k -lt $N ]; do
  a=$(( 500 + k * PER )); b=$(( a + PER - 1 )); if [ $b -gt 9999 ]; then b=9999; fi
  L=$(seq -s, $a $b)
  IMG_LIST=$L SHARD_RESULTS=$O/shard_$k.csv $G/run_guarded.sh v12k_$k $HOME/runlogs $G/power_watch.sh -- make MODULE=test_gls_list COCOTB_RESULTS_FILE=$O/shard_$k.xml &
  echo "shard $k images $a to $b"
  k=$((k+1)); sleep 20
done
wait
echo "end $(date '+%F %T')"; wc -l $O/shard_*.csv
