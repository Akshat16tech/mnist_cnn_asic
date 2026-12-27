#!/usr/bin/env bash
# Read-only signoff checks on a finished run's final/ database.
# Usage (from the repo root): scripts/signoff/pack_a/run.sh <run_dir> <out_dir>
# Writes one file per check into <out_dir> and prints PASS/FAIL lines (also in <out_dir>/results.txt).
set -u  # no set -e: the return code of each check is printed and the next one runs
R=${1:?run dir}; O=${2:?out dir}; F=$R/final; H=scripts/signoff/pack_a
mkdir -p "$O"
# Liberty paths come from the committed standalone STA script.
REF=docs/evidence/signoff_run10_eco_2026-09-30/sta_standalone/so_ef854d9_eco_max.tcl
SSLIB=$(sed -n 1p "$REF" | grep -o '{[^}]*}' | tr -d '{}'); SRAMLIB=$(sed -n 2p "$REF" | grep -o '{[^}]*}' | tr -d '{}')
for f in "$SSLIB" "$SRAMLIB" "$F/odb/mnist_cnn_top.odb"; do test -f "$f" || { echo "error: missing $f" >&2; exit 1; }; done
sha256sum "$F/odb/mnist_cnn_top.odb" "$F/klayout_gds/mnist_cnn_top.klayout.gds" "$F/nl/mnist_cnn_top.nl.v" "$SSLIB" "$SRAMLIB" > "$O/inputs.sha256" || { echo "error: an input is missing" >&2; exit 1; }
echo "-- STA, DRV, unconstrained endpoints, PDN (9 corners)"
for P in ss_100C_1v60 tt_025C_1v80 ff_n40C_1v95; do
 LIB=${SSLIB/ss_100C_1v60/$P}; test -f "$LIB" || { echo "error: missing $LIB" >&2; exit 1; }
 for RC in min nom max; do
  C=${RC}_${P}
  cat > "$O/sta_$C.tcl" <<TCL
read_liberty {$LIB}
read_liberty {$SRAMLIB}
read_db {$F/odb/mnist_cnn_top.odb}
read_spef {$F/spef/$RC/mnist_cnn_top.$RC.spef}
read_sdc syn/constraints.sdc
set_propagated_clock [all_clocks]
set C {$C}; set O {$O}
source {$H/sta_checks.tcl}
exit
TCL
  timeout 600 openroad -no_init -exit "$O/sta_$C.tcl" > "$O/sta_$C.log" 2>&1; echo "   $C rc=$?"
 done
done
echo "-- yosys ERC on the final netlist"
TTLIB=${SSLIB/ss_100C_1v60/tt_025C_1v80}
timeout 600 yosys -p "read_liberty -lib $TTLIB; read_liberty -lib $SRAMLIB; read_verilog $F/nl/mnist_cnn_top.nl.v; hierarchy -top mnist_cnn_top; check" > "$O/erc_yosys.log" 2>&1; echo "   yosys rc=$?"
echo "-- KLayout GDS hygiene on the deliverable GDS (final/klayout_gds)"
timeout 900 klayout -b -r "$H/gds_check.py" -rd gds="$F/klayout_gds/mnist_cnn_top.klayout.gds" -rd out="$O/gds_check.txt" > "$O/gds_check.log" 2>&1; echo "   klayout rc=$?"
echo "-- database checks and results"
python3 "$H/db_checks.py" "$R" "$O"
# Exits 1 when a check in results.txt says FAIL.
if grep -q "^FAIL" "$O/results.txt"; then exit 1; fi
