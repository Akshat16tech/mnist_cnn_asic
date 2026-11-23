set -u
cd $HOME/mnist_cnn_asic
S=$HOME/s_v09fix2
for seed in 1 2 3 4 5; do
  L=$S/log_seed${seed}_n20.txt
  PYTHONPATH=$S${PYTHONPATH:+:$PYTHONPATH} EXTRA_ARGS="--x-initial unique" COCOTB_PLUSARGS="+verilator+rand+reset+2 +verilator+seed+$seed" N_IMAGES=20 timeout 3600 make -C tb/test_top MODULE=test_random_init SIM_BUILD=$S/sim_build COCOTB_RESULTS_FILE=$S/r_seed${seed}_n20.xml > $L 2>&1
  rc=$?
  l=$(grep -E 'TESTS=[0-9]+ PASS=[0-9]+ FAIL=[0-9]+' $L | tail -1 | grep -oE 'TESTS=[0-9]+ PASS=[0-9]+ FAIL=[0-9]+')
  echo "$(date '+%F %T') V09FIX2 seed=$seed rc=$rc ${l:-no TESTS line} shadow=$(grep -c 'SHADOW MISMATCH' $L) $(grep -o 'RANDINIT RESULT [0-9]*/[0-9]*' $L) seedarg_lines=$(grep -c "verilator+seed+$seed" $L)"
  case "$l" in *"FAIL=0"*) ;; *) echo "STOP at seed $seed"; exit 1 ;; esac
done
echo "all seeds passed"
