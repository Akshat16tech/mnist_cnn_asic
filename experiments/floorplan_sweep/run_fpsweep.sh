#!/usr/bin/env bash
# Floorplan sweep, GLOBAL ROUTING ONLY. One configuration per invocation.
# Each configuration runs a complete generated config file. No -c overrides:
# --override-config splits list values on commas and corrupts DIE_AREA.
set -u

N="${1:?usage: run_fpsweep.sh <1|2|4|5>}"
REPO="$HOME/mnist_cnn_asic"
SWEEP="$REPO/experiments/floorplan_sweep"
DESIGN_DIR="$REPO/pnr/openlane"
INIT="$REPO/pnr/openlane/runs/RUN_2026-08-27_13-18-13/12-openroad-staprepnr/state_out.json"
CFG="$SWEEP/config_fpsweep_${N}.json"

case "$N" in
  1) TAG=fpsweep_1_die2200_grid700   ;;
  2) TAG=fpsweep_2_die2200_v8geom    ;;
  3) echo "configuration 3 (GRT_LAYER_ADJUSTMENTS) not yet defined" >&2 ; exit 4 ;;
  4) TAG=fpsweep_4_die2500_grid798   ;;
  5) TAG=fpsweep_5_die2200_perimeter ;;
  *) echo "bad configuration index: $N" >&2 ; exit 2 ;;
esac

LOG="$SWEEP/${TAG}.wrapper.log"
for f in "$CFG" "$INIT"; do
  [ -f "$f" ] || { echo "MISSING: $f" | tee -a "$LOG" ; exit 3 ; }
done
MPC=$(python3 -c "import json;print(json.load(open('$CFG'))['MACRO_PLACEMENT_CFG'])")
[ -f "$MPC" ] || { echo "MISSING macro placement: $MPC" | tee -a "$LOG" ; exit 3 ; }

{
  echo "=== START $(date -Is) configuration $N tag $TAG"
  echo "    config     $CFG"
  echo "    design-dir $DESIGN_DIR"
  echo "    init state $INIT"
  python3 -c "
import json
c = json.load(open('$CFG'))
for k in ('DIE_AREA','CORE_AREA','MACRO_PLACEMENT_CFG','GRT_ADJUSTMENT',
          'GRT_LAYER_ADJUSTMENTS','PL_TARGET_DENSITY_PCT','FP_SIZING'):
    print(f'    {k:24s} ' + str(c.get(k, '<inherited default>')))"
} | tee -a "$LOG"

( while true; do
    printf '%s  ' "$(date -Is)" >> "$SWEEP/${TAG}.mem.log"
    ps -eo rss,comm --sort=-rss | head -3 | tr '\n' '|' >> "$SWEEP/${TAG}.mem.log"
    free -m | awk '/Swap/{printf " swap_used=%s\n", $3}' >> "$SWEEP/${TAG}.mem.log"
    sleep 30
  done ) &
SAMPLER=$!

cd "$REPO"
python3 -m openlane \
  --run-tag "$TAG" \
  --hide-progress-bar \
  --design-dir "$DESIGN_DIR" \
  -i "$INIT" \
  -F OpenROAD.Floorplan \
  -T OpenROAD.GlobalRouting \
  "$CFG" >> "$LOG" 2>&1
RC=$?

kill "$SAMPLER" 2>/dev/null
echo "=== END $(date -Is) rc=$RC" | tee -a "$LOG"
