#!/usr/bin/env bash
# Resume detailed routing from sram_v8's post-GRT-resizer state — the same
# initial state drt2_final consumed (0 GRT overflow, 28.38%, 6,167,247 um).

STEP_ID="OpenROAD.DetailedRouting"     # <-- REPLACE from `openlane.steps list` if it differs

cd "$HOME/mnist_cnn_asic/pnr/openlane" || exit 1
TAG="drt_resume_$(date +%F_%H%M)"
LOG="$HOME/mnist_cnn_asic/logs/${TAG}.log"
MEM="$HOME/mnist_cnn_asic/logs/${TAG}.mem"
STATE="$HOME/mnist_cnn_asic/pnr/openlane/runs/drt2_final/01-openroad-detailedrouting/state_in.json"

[ -f "$STATE" ] || { echo "MISSING STATE: $STATE"; exit 2; }

( while :; do
    printf '%s %s\n' "$(date +%T)" \
      "$(free -m | awk '/Mem:/{m=$3;a=$7} /Swap:/{s=$3} END{printf "mem_used=%s avail=%s swap_used=%s", m, a, s}')"
    sleep 30
  done ) > "$MEM" 2>&1 &
SAMPLER=$!

{ echo "START $(date -Is)  tag=$TAG  step=$STEP_ID"
  echo "state: $STATE"; } > "$LOG"

python3 -m openlane ./config.json \
    --design-dir . \
    -f Classic \
    --run-tag "$TAG" \
    -i "$STATE" \
    --only "$STEP_ID" \
    --hide-progress-bar >> "$LOG" 2>&1
RC=$?

echo "END $(date -Is) rc=$RC" >> "$LOG"
kill "$SAMPLER" 2>/dev/null
