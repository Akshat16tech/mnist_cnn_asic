#!/bin/bash
# Hybrid Magic DRC: standard cells from full .mag views, SRAMs from LEF.
# usage: scripts/signoff/magic_drc_hybrid.sh RUN_DIR OUT_DIR [--env-only]
. "$(dirname "$0")/../magic_pin.sh" || exit 1
set -eu
RUN=$(readlink -f "$1"); OUT=$(readlink -f -m "$2"); ROOT=$(cd "$(dirname "$0")/../.." && pwd)
P=$(python3 -c "import openlane,os;print(os.path.dirname(openlane.__file__))")
[ -e "$OUT" ] && { echo "refusing: $OUT exists"; exit 2; }; mkdir -p "$OUT/reports"
python3 - "$RUN" "$OUT" "$P" <<'PY'
import json, sys, glob, os
run, out, p = sys.argv[1:]; c = json.load(open(f"{run}/resolved.json"))
d = glob.glob(f"{run}/final/def/*.def") or [json.load(open(sorted(glob.glob(f"{run}/*-magic-streamout/state_in.json"))[-1]))['def']]
tl = c['TECH_LEFS']; tl = tl.get('nom_*') or list(tl.values())[0]
ml = []; [ml.extend(v['lef'] if isinstance(v['lef'], list) else [v['lef']]) for v in c['MACROS'].values()]
env = {'DESIGN_NAME': c['DESIGN_NAME'], 'CURRENT_DEF': d[0], 'TECH_LEF': tl, 'MACRO_LEFS': ' '.join(ml), 'MAGIC_DRC_USE_GDS': 0,
       'MAGIC_DEF_LABELS': int(bool(c.get('MAGIC_DEF_LABELS'))), 'MAGIC_DEF_NO_BLOCKAGES': int(bool(c.get('MAGIC_DEF_NO_BLOCKAGES'))), 'STEP_DIR': out, 'SCRIPTS_DIR': f"{p}/scripts"}
open(f"{out}/_env.tcl", 'w').write(''.join(f'set ::env({k}) "{v}"\n' for k, v in env.items()))
PY
[ "${3:-}" = "--env-only" ] && exit 0
PR=$(python3 -c "import json;print(json.load(open('$RUN/resolved.json'))['PDK_ROOT'])")
sha256sum "$RUN/resolved.json" "$ROOT/scripts/signoff/drc_hybrid.tcl" "$ROOT/pnr/openlane/sky130A.magicrc" "$PR/sky130A/libs.tech/magic/sky130A.tech" "$(sed -n 's/^set ::env(CURRENT_DEF) "\(.*\)"$/\1/p' "$OUT/_env.tcl")" > "$OUT/inputs.sha256"
( cd "$OUT" && env MAGTYPE=mag PDK_ROOT="$PR" STEP_DIR="$OUT" SCRIPTS_DIR="$P/scripts" _TCL_ENV_IN="$OUT/_env.tcl" _MAGIC_SCRIPT="$ROOT/scripts/signoff/drc_hybrid.tcl" \
  EXTRA_LEFS= EXTRA_GDS_FILES= __MACRO_GDS= magic -dnull -noconsole -rcfile "$ROOT/pnr/openlane/sky130A.magicrc" "$P/scripts/magic/wrapper.tcl" < /dev/null > "$OUT/magic.log" 2>&1 )
TAP=$(grep -B1 '^HYBRID tap view' "$OUT/magic.log" | head -1); CNT=$(grep -oE 'COUNT: [0-9]+' "$OUT/reports/drc_violations.magic.rpt" | head -1)
case "$TAP" in */sky130_fd_sc_hd/mag) echo "control: tap cell from full mag view";; *) echo "INVALID: tap view '$TAP'"; exit 3;; esac
echo "result: $CNT"
N=${CNT#COUNT: }
if [ -z "$N" ] || [ "$N" -gt 0 ]; then exit 4; fi
