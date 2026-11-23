set -u
cd $HOME/mnist_cnn_asic
S=$HOME/s_v09rns; L=$S/log_seed1.txt
EXTRA_ARGS="--x-initial unique" COCOTB_PLUSARGS="+verilator+rand+reset+2 +verilator+seed+1" N_IMAGES=1 timeout 3600 make -C tb/test_top MODULE=test_real_mnist SHADOW=0 SIM_BUILD=$S/sim_build COCOTB_RESULTS_FILE=$S/r.xml > $L 2>&1
rc=$?
l=$(grep -E 'TESTS=[0-9]+ PASS=[0-9]+ FAIL=[0-9]+' $L | tail -1 | grep -oE 'TESTS=[0-9]+ PASS=[0-9]+ FAIL=[0-9]+')
echo "V09RNS rc=$rc ${l:-no TESTS line} shadow=$(grep -c 'SHADOW MISMATCH' $L) xinit_lines=$(grep -c -e '--x-initial unique' $L) addr_shadow_lines=$(grep -c -e '-DADDR_SHADOW' $L)"
case "$l" in *"FAIL=0"*) ;; *) exit 1 ;; esac
