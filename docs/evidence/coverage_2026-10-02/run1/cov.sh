cd /home/ak_4682/mnist_cnn_asic/tb/test_top
[ -f /home/ak_4682/scratch/coverage/result.csv ] || echo "start,end,elapsed_s,rc" > /home/ak_4682/scratch/coverage/result.csv
t0=$(date +%s); s=$(date '+%F %T')
EXTRA_ARGS="--coverage" PLUSARGS="+verilator+coverage+file+/home/ak_4682/scratch/coverage/coverage.dat" N_IMAGES=5 COCOTB_RESULTS_FILE=/home/ak_4682/scratch/coverage/results.xml timeout 7200 make MODULE=test_real_mnist SIM_BUILD=/home/ak_4682/scratch/coverage/sim_build > /home/ak_4682/scratch/coverage/run.log 2>&1
rc=$?; t1=$(date +%s)
echo "$s,$(date '+%F %T'),$((t1 - t0)),$rc" >> /home/ak_4682/scratch/coverage/result.csv
