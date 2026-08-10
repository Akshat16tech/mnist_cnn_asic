#!/bin/bash
set -e

echo "=== TRACK 1: SILICON SIGN-OFF ANALYSIS ==="

# 1. Run Gate-Level Simulation (GLS)
echo "[1/3] Compiling Gate-Level Simulation..."
cd ~/mnist_cnn_asic/sim

# Define paths to Sky130 standard cell models
PDK_ROOT="/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af"
CELL_VERILOG="$PDK_ROOT/sky130A/libs.ref/sky130_fd_sc_hd/verilog/sky130_fd_sc_hd.v"
PRIMITIVES="$PDK_ROOT/sky130A/libs.ref/sky130_fd_sc_hd/verilog/primitives.v"

# Netlist from Golden V1 run
NETLIST="../pnr/openlane/runs/golden_v1/52-openroad-fillinsertion/mnist_cnn_top.pnl.v"

# Compile
iverilog -DUSE_POWER_PINS -DUNIT_DELAY=#0.1 -o gls_sim \
    tb_gls.v $NETLIST $CELL_VERILOG $PRIMITIVES

echo "Running Simulation..."
vvp gls_sim > gls_log.txt
echo "GLS Complete. Check gls_waveforms.vcd in GTKWave."

# 2. Run Crosstalk Analysis
echo "[2/3] Analyzing Crosstalk (SPEF)..."
cd ~/mnist_cnn_asic/scripts
python3 parse_spef.py > crosstalk_report.txt
cat crosstalk_report.txt

# 3. Summary
echo "[3/3] Analysis Complete."
echo "Check 'sim/gls_log.txt' for timing violations."
echo "Check 'scripts/crosstalk_report.txt' for noise risks."
