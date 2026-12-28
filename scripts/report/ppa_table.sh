# Area, timing and power of one finished OpenLane 2 run, each number with its metrics.json key.
# Usage: bash scripts/report/ppa_table.sh RUN_DIR   reads only, prints NA where a key is missing, exits 2 without a metrics.json
# After an ECO outside the flow, metrics.json can carry counts of the parent run (W-ECOMET in docs/WAIVERS.md).
set -u  # no set -e: a missing key is printed as NA
r=${1:?usage: bash scripts/report/ppa_table.sh RUN_DIR}; m=$r/final/metrics.json; s=$r/11-openroad-stapostpnr
[ -f "$m" ] || { echo "ppa_table.sh: no $m" >&2; exit 2; }
row() { v=$(grep -m1 "\"$1\":" "$m" | sed -E 's/^[[:space:]]*"[^"]*":[[:space:]]*//; s/,[[:space:]]*$//; s/"//g'); printf '%-58s %-22s %s\n' "$1" "${v:-NA}" "$2"; }
echo "run $(basename "$r"), odb $(sha256sum "$r/final/odb/mnist_cnn_top.odb" | cut -c1-16), gds $(sha256sum "$r/final/gds/mnist_cnn_top.gds" | cut -c1-16)"
row design__die__area um2; row design__core__area um2
row design__instance__area "um2, without fill and decap"
row design__instance__area__stdcell "um2, taps and diodes included"; row design__instance__area__macros "um2, the SRAMs"
row design__instance__utilization "share of the core"; row design__instance__count "without fill and decap"
for k in sequential_cell multi_input_combinational_cell timing_repair_buffer clock_buffer tap_cell antenna_cell; do row "design__instance__count__class:$k" cells; done
for p in tt_025C_1v80 ss_100C_1v60 ff_n40C_1v95; do for c in nom min max; do row "timing__setup__ws__corner:${c}_$p" ns; row "timing__hold__ws__corner:${c}_$p" ns; done; done
for p in tt_025C_1v80 ss_100C_1v60 ff_n40C_1v95; do for c in nom min max; do awk -v c="${c}_$p" '/^Total/ {printf "Total %-22s %.4f mW: internal %.4f, switching %.4f, leakage %.4f, %s\n", c, 1000*$5, 1000*$2, 1000*$3, 1000*$4, $6}' "$s/${c}_$p/power.rpt"; done; done
