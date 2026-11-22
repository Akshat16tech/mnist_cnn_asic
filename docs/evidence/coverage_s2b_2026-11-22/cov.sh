# E13: coverage of the RTL of record, run2 set-up of coverage_2026-10-02 (all tests of test_real_mnist and test_coverage_gaps)
set -u
O=$HOME/s_e13_2026-11-21; cd $HOME/mnist_cnn_asic/tb/test_top
echo "start $(date '+%F %T') head $(git log -1 --format=%h) rtl $(git log -1 --format=%h -- ../../rtl)"
t0=$(date +%s)
EXTRA_ARGS="--coverage --coverage-fsm" PLUSARGS="+verilator+coverage+file+$O/coverage.dat" N_IMAGES=5 COCOTB_RESULTS_FILE=$O/results.xml timeout 7200 make MODULE=test_real_mnist,test_coverage_gaps SIM_BUILD=$O/sim_build > $O/run.log 2>&1
rc=$?; echo "make rc=$rc elapsed_s=$(( $(date +%s) - t0 ))"
grep -cE 'testcase' $O/results.xml; grep -c '<failure' $O/results.xml
ls -l $O/coverage.dat
