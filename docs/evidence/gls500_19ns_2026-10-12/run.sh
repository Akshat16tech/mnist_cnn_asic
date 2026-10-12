echo $$ > /home/ak_4682/scratch/s1454/sid
cd /home/ak_4682/mnist_cnn_asic/tb/test_top || exit 1
echo "START $(date '+%F %T')"
for s in 0 1 2; do
  ( PYTHONPATH=/home/ak_4682/mnist_cnn_asic/tb/test_top IMG_LIST=$(cat /home/ak_4682/scratch/s1454/list$s.txt) SHARD_RESULTS=/home/ak_4682/scratch/s1454/sub$s.csv make -f Makefile.gls MODULE=test_gls_list TESTCASE= VERILOG_SOURCES="/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/verilog/primitives.v /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/verilog/sky130_fd_sc_hd.v /home/ak_4682/mnist_cnn_asic/tb/test_top/sram_quiet.v /home/ak_4682/scratch/s1454/mnist_cnn_top.nl.v" SIM_BUILD=/home/ak_4682/scratch/s1454/build$s COCOTB_RESULTS_FILE=/home/ak_4682/scratch/s1454/res$s.xml < /dev/null >> /home/ak_4682/scratch/s1454/sub$s.log 2>&1; rc=$?; echo "SUB$s END $(date '+%F %T') rc=$rc" )&
  sleep 20
done
wait
echo "ALL END $(date '+%F %T')"
