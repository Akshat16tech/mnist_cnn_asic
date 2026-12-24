#!/usr/bin/env bash
# verify_replay.sh: compares a rebuilt s2b layout with the hashes of the layout of record. Reads only.
# usage: bash scripts/eco/p119_t1550/verify_replay.sh NEW_RUN_DIR [ECO_OUT_DIR]
#   NEW_RUN_DIR  run folder of the resumed signoff, the one that holds final/
#   ECO_OUT_DIR  output folder of replay_s2b.sh; without it eco.odb is not compared
# The hashes come from docs/evidence/layout_record_s2b_2026-12-24/SHA256SUMS.
# exit 0: netlists, DEF and databases match; 1: at least one differs; 2: usage, or a file or hash is missing
set -u  # no set -e: every file is reported before the exit status

if [ $# -lt 1 ] || [ $# -gt 2 ]; then echo "usage: verify_replay.sh NEW_RUN_DIR [ECO_OUT_DIR]" >&2; exit 2; fi
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd) || exit 2
SUMS=$ROOT/docs/evidence/layout_record_s2b_2026-12-24/SHA256SUMS
T=mnist_cnn_top
[ -s "$SUMS" ] || { echo "verify_replay.sh: no $SUMS" >&2; exit 2; }

# These files were byte-identical in the checked rebuild (rebuild_compare_s2b_2026-11-18).
MUST=("nl/$T.nl.v" "pnl/$T.pnl.v" "def/$T.def" "odb/$T.odb")
# These change on every rebuild: dates, and the cell-name prefix Magic writes for the SRAM sub-cells.
MAY=("spef/nom/$T.nom.spef" "spef/min/$T.min.spef" "spef/max/$T.max.spef" "gds/$T.gds" "klayout_gds/$T.klayout.gds")

names=(); paths=(); keys=(); kinds=()
add() { names+=("$1"); paths+=("$2"); keys+=("$3"); kinds+=("$4"); }
[ $# -eq 2 ] && add eco.odb "$2/eco.odb" eco_p119_t1550_s2b/eco.odb must
for f in "${MUST[@]}"; do add "final/$f" "$1/final/$f" "p119_final_t1550_s2b/final/$f" must; done
for f in "${MAY[@]}"; do add "final/$f" "$1/final/$f" "p119_final_t1550_s2b/final/$f" may; done

missing=0; bytes=0
for i in "${!paths[@]}"; do
  if [ -s "${paths[$i]}" ]; then bytes=$((bytes + $(stat -c %s "${paths[$i]}")))
  else echo "missing  ${paths[$i]}"; missing=1; fi
done
[ $missing -eq 0 ] || exit 2
mb=$((bytes / 1000000))
echo "reads ${#paths[@]} files, $mb MB: about $((mb / 100 + 1)) s at 100 MB/s, under 50 MB of memory, writes nothing"

bad=0
for i in "${!paths[@]}"; do
  want=$(awk -v k="${keys[$i]}" 'length($2) >= length(k) && substr($2, length($2) - length(k) + 1) == k {print $1}' "$SUMS")
  [[ $want =~ ^[0-9a-f]{64}$ ]] || { echo "verify_replay.sh: no single hash for ${keys[$i]} in SHA256SUMS" >&2; exit 2; }
  got=$(sha256sum "${paths[$i]}" | cut -c1-64)
  if [ "$got" = "$want" ]; then echo "same     ${names[$i]}  ${got:0:16}"
  elif [ "${kinds[$i]}" = may ]; then echo "differs  ${names[$i]}  ${got:0:16}, record ${want:0:16} (expected on a rebuild)"
  else echo "DIFFERS  ${names[$i]}  ${got:0:16}, record ${want:0:16}"; bad=$((bad + 1)); fi
done
if [ $bad -eq 0 ]; then echo "RESULT match"; exit 0; fi
echo "RESULT no match, $bad file(s) differ"; exit 1
