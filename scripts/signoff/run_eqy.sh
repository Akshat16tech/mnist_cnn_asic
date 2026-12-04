#!/usr/bin/env bash
# Usage: scripts/signoff/run_eqy.sh RUN_TAG NAME [eqy args, e.g. -m | -j 4]
# RTL (gold) vs the run's synthesized netlist (gate). Inputs come from the run's
# resolved 06-yosys-synthesis/config.json. GATE_NETLIST=<file> overrides the gate (mutation control).
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
TAG=${1:?usage: scripts/signoff/run_eqy.sh RUN_TAG NAME [eqy args]}; NAME=${2:?usage}; shift 2
die() { echo "run_eqy.sh: $*" >&2; exit 2; }
S=$ROOT/pnr/openlane/runs/$TAG/06-yosys-synthesis; W=$ROOT/pnr/openlane/runs/$TAG/eqy_$NAME
GATE=${GATE_NETLIST:-$S/mnist_cnn_top.nl.v}
[ -f "$S/config.json" ] || die "missing $S/config.json"; [ -f "$GATE" ] || die "missing gate $GATE"
[ -e "$W" ] && die "exists: $W"
git -C "$ROOT" diff --quiet HEAD -- rtl || die "rtl/ has uncommitted changes"
mkdir -p "$W"; git -C "$ROOT" rev-parse HEAD > "$W/head.txt"; sha256sum "$GATE" > "$W/gate.sha256"
python3 - "$S/config.json" "$W" "$GATE" <<'PY'
import json, subprocess, sys
cfg, w, gate = sys.argv[1:4]; c = json.load(open(cfg)); pdk = w + "/formal_pdk.v"
subprocess.check_call(["eqy.formal_pdk_proc", "--output", pdk] + c["CELL_VERILOG_MODELS"])
top = c["DESIGN_NAME"]
defs = c["VERILOG_DEFINES"] + ["PDK_" + c["PDK"], "SCL_" + c["STD_CELL_LIBRARY"], "__openlane__", "__pnr__"]
L = ["[script]"] + ["verilog_defines -D" + d for d in defs]
L += ["read_liberty -lib -ignore_miss_dir -setattr blackbox " + f for f in c["EXTRA_LIBS"]]
L += ["read_verilog -sv -lib " + f for f in c["EXTRA_VERILOG_MODELS"]] + ["blackbox"]
L += ["[gold]", "read_verilog -formal -sv " + pdk, "read_verilog -formal -sv " + " ".join(c["VERILOG_FILES"])]
L += ["[gate]", "read_verilog -formal -sv " + pdk, "read_verilog -formal -sv " + gate]
L += ["[script]", "hierarchy -top " + top, "proc", "prep -top %s -flatten" % top, "memory_map", "opt -full", "async2sync"]
L += ["[strategy sat]", "use sat", "depth 10", "[strategy sby]", "use sby", "depth 5", "engine smtbmc z3"]
open(w + "/mnist.eqy", "w").write("\n".join(L) + "\n")
PY
cd "$W" && exec eqy -d "$W/eqy" "$@" mnist.eqy
