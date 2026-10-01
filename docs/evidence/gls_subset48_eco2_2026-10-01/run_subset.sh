cd /home/ak_4682/mnist_cnn_asic/tb/test_top || exit 1
O=/home/ak_4682/scratch/gls_shards/gls500
V=/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/verilog
NL=/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/so_ef854d9_eco2/final/nl/mnist_cnn_top.nl.v
LISTS=("5,20,50,83,116,161,194,228,272,306,339,361,395,428,450,473" "7,27,61,94,139,172,205,239,283,317,340,372,406,439,460,484" "16,38,72,105,150,183,217,261,295,328,350,384,417,449,462,495")
echo "START $(date +%T)"
for s in 0 1 2; do
  ( PYTHONPATH=/home/ak_4682/scratch/gls_shards:/home/ak_4682/mnist_cnn_asic/tb/test_top IMG_LIST=${LISTS[$s]} SHARD_RESULTS=$O/sub$s.csv make -f Makefile.gls MODULE=test_gls_list TESTCASE= VERILOG_SOURCES="$V/primitives.v $V/sky130_fd_sc_hd.v $O/sram_quiet.v $NL" SIM_BUILD=$O/build$s COCOTB_RESULTS_FILE=$O/sub_results$s.xml > $O/sub$s.log 2>&1; rc=$?; echo "SUB$s END $(date +%T) rc=$rc" ) &
  sleep 20
done
wait
echo "ALL END $(date +%T)"
