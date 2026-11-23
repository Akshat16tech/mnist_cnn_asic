set -u
cd $HOME/mnist_cnn_asic
S=$HOME/s_v09fix2; seed=${SEED:-1}; L=$S/log_seed$seed.txt
PYTHONPATH=$S${PYTHONPATH:+:$PYTHONPATH} EXTRA_ARGS="--x-initial unique" COCOTB_PLUSARGS="+verilator+rand+reset+2 +verilator+seed+$seed" N_IMAGES=${NI:-1} timeout 3600 make -C tb/test_top MODULE=test_random_init SIM_BUILD=$S/sim_build COCOTB_RESULTS_FILE=$S/r_seed$seed.xml > $L 2>&1
rc=$?
l=$(grep -E 'TESTS=[0-9]+ PASS=[0-9]+ FAIL=[0-9]+' $L | tail -1 | grep -oE 'TESTS=[0-9]+ PASS=[0-9]+ FAIL=[0-9]+')
echo "V09FIX2 seed=$seed rc=$rc ${l:-no TESTS line} shadow=$(grep -c 'SHADOW MISMATCH' $L) addr_shadow_lines=$(grep -c -e '-DADDR_SHADOW' $L) xinit_lines=$(grep -c -e '--x-initial unique' $L) randinit_lines=$(grep -c 'RANDINIT image=' $L)"
case "$l" in *"FAIL=0"*) ;; *) exit 1 ;; esac
