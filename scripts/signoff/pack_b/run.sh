#!/usr/bin/env bash
# Timing signoff tables on a finished run's final/ database (read-only).
# Usage (from the repo root): scripts/signoff/pack_b/run.sh <run_dir> <base_run_dir> <out_dir>
set -u  # no set -e: the return code of each check is printed and the next one runs
R=${1:?run dir}; B=${2:?base run dir}; O=${3:?out dir}; F=$R/final; H=scripts/signoff/pack_b
mkdir -p "$O"
# Liberty paths come from the committed standalone STA script that reproduced the flow on 2026-09-30.
REF=docs/evidence/signoff_run10_eco_2026-09-30/sta_standalone/so_ef854d9_eco_max.tcl
SSLIB=$(sed -n 1p "$REF" | grep -o '{[^}]*}' | tr -d '{}'); SRAMLIB=$(sed -n 2p "$REF" | grep -o '{[^}]*}' | tr -d '{}')
for f in "$SSLIB" "$SRAMLIB" "$F/odb/mnist_cnn_top.odb"; do test -f "$f" || { echo "error: missing $f" >&2; exit 1; }; done
echo "-- STA tables, clock reports and paths (9 corners)"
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
source {$H/sta_b.tcl}
exit
TCL
  timeout 900 openroad -no_init -exit "$O/sta_$C.tcl" > "$O/sta_$C.log" 2>&1; echo "   $C rc=$?"
 done
done
echo "-- tables"
python3 "$H/tables_b.py" "$R" "$B" "$O"
