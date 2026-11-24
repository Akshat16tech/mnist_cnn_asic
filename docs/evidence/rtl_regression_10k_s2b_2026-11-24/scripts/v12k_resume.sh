set -u
cd $HOME/mnist_cnn_asic/tb/test_top; O=$HOME/s_v12k_2026-11-20; G=$HOME/mnist_cnn_asic/scripts/run
N=2; TOT=9500; PER=$(( (TOT + N - 1) / N )); k=0
while [ $k -lt $N ]; do
  a=$(( 500 + k * PER )); b=$(( a + PER - 1 )); if [ $b -gt 9999 ]; then b=9999; fi
  L=$(seq -s, $a $b)
  IMG_LIST=$L SHARD_RESULTS=$O/shard_$k.csv GUARD_MAX_S=172800 GUARD_MAX_MB=500 $G/run_guarded.sh v12k_${k}r $HOME/runlogs $G/power_watch.sh -- make MODULE=test_gls_list COCOTB_RESULTS_FILE=$O/shard_${k}r.xml &
  echo "shard $k images $a to $b"; k=$((k+1)); sleep 20
done
wait
