#!/bin/bash
# Unit-delay gate-level simulation over three fixed 16-image lists, one Icarus process per list.
# Usage: tb/test_top/run_gls_subset.sh OUTDIR [NETLIST]
# PDK_ROOT must be the open_pdks version directory that contains sky130A.
# Output: OUTDIR/sub0..2.csv (idx,dut,label,py,sim_ns,wall_s) and logs. A rerun skips images already in a CSV.
set -u  # no set -e: each list logs its own return code and the other two still run
TB=$(cd "$(dirname "$0")" && pwd)
REPO=$(cd "$TB/../.." && pwd)
O=${1:?usage: run_gls_subset.sh OUTDIR [NETLIST]}
NL=${2:-$REPO/pnr/openlane/runs/so_ef854d9_eco2/final/nl/mnist_cnn_top.nl.v}
V=${PDK_ROOT:?set PDK_ROOT}/sky130A/libs.ref/sky130_fd_sc_hd/verilog
mkdir -p "$O"; O=$(cd "$O" && pwd)
LISTS=("5,20,50,83,116,161,194,228,272,306,339,361,395,428,450,473" "7,27,61,94,139,172,205,239,283,317,340,372,406,439,460,484" "16,38,72,105,150,183,217,261,295,328,350,384,417,449,462,495")
cd "$TB" || exit 1
echo "START $(date +%T)"
for s in 0 1 2; do
  ( PYTHONPATH=$TB IMG_LIST=${LISTS[$s]} SHARD_RESULTS=$O/sub$s.csv make -f Makefile.gls MODULE=test_gls_list TESTCASE= VERILOG_SOURCES="$V/primitives.v $V/sky130_fd_sc_hd.v $TB/sram_quiet.v $NL" SIM_BUILD=$O/build$s COCOTB_RESULTS_FILE=$O/sub_results$s.xml > $O/sub$s.log 2>&1; rc=$?; echo "SUB$s END $(date +%T) rc=$rc" )&
  sleep 20
done
wait
echo "ALL END $(date +%T)"
