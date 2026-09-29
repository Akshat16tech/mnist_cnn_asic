#!/bin/bash
# usage: scripts/eco/antenna_post_route.sh RUN_DIR OUT_DIR   (runs the ECO on a copy of RUN_DIR's detailed-routing input; writes OUT_DIR/state_eco.json)
set -eu
RUN=$(readlink -f "$1"); OUT=$(readlink -f -m "$2"); ROOT=$(cd "$(dirname "$0")/../.." && pwd)
[ -e "$OUT" ] && { echo "refusing: $OUT exists"; exit 2; }
D=$(ls -d "$RUN"/*-openroad-detailedrouting | head -1); [ -f "$D/state_in.json" ] || { echo "no detailed-routing step in $RUN"; exit 2; }
IN=$(python3 -c "import json;print(json.load(open('$D/state_in.json'))['odb'])")
read DIODE MARGIN < <(python3 -c "import json;c=json.load(open('$RUN/resolved.json'));print(c['DIODE_CELL'].split('/')[0], c['GRT_ANTENNA_MARGIN'])")
mkdir -p "$OUT"; cp "$IN" "$OUT/in.odb"; sha256sum "$IN" | cut -c1-16 > "$OUT/orig.sha"
echo "input $IN (sha $(cat $OUT/orig.sha)); diode $DIODE; margin $MARGIN"
ECO_DIR="$OUT" ECO_THREADS=${ECO_THREADS:-4} ECO_DIODE=$DIODE ECO_MARGIN=$MARGIN ECO_LOOPS=${ECO_LOOPS:-3} \
  openroad -no_init -no_splash -exit "$ROOT/scripts/eco/antenna_post_route.tcl" > "$OUT/eco.log" 2>&1 < /dev/null || true
grep '^ECO:' "$OUT/eco.log"
grep -q '^ECO: done antenna 0$' "$OUT/eco.log" || { echo "ECO did not reach antenna 0; no state written"; exit 3; }
python3 - "$D/state_out.json" "$OUT" <<'PY'
import json, sys
st = json.load(open(sys.argv[1])); o = sys.argv[2]
st.update({'odb': f"{o}/eco.odb", 'def': f"{o}/eco.def", 'nl': f"{o}/eco.nl.v", 'pnl': f"{o}/eco.pnl.v"})
json.dump(st, open(f"{o}/state_eco.json", 'w'), indent=1); print("state:", f"{o}/state_eco.json")
PY
echo "next: scripts/run_flow.sh <tag> --from Odb.RemoveRoutingObstructions -i $OUT/state_eco.json   (with rc_calibration.env loaded)"
