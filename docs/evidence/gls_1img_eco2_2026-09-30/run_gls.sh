#!/bin/bash
cd /home/ak_4682/mnist_cnn_asic/tb/test_top || exit 1
s=$(date +%s); echo "START $(date +%T)"
N_IMAGES=1 /usr/bin/time -v make -f Makefile.gls NETLIST=/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/so_ef854d9_eco2/final/nl/mnist_cnn_top.nl.v CELLS="/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/verilog/primitives.v /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/verilog/sky130_fd_sc_hd.v" N_IMAGES=1 COCOTB_TEST_FILTER=test_real_mnist_images SIM_BUILD=/home/ak_4682/scratch/gls1_762/sim_build COCOTB_RESULTS_FILE=/home/ak_4682/scratch/gls1_762/results.xml > /home/ak_4682/scratch/gls1_762/gls1.log 2> /home/ak_4682/scratch/gls1_762/time.txt
rc=$?; echo "END $(date +%T) rc=$rc elapsed_s=$(( $(date +%s) - s ))"
