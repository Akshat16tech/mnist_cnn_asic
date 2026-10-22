#!/usr/bin/env bash
# OpenLane 2 Classic run for mnist_cnn_top. Supplies the hex-path defines
# (same paths as tb/hex_paths.mk) and refuses anything that reuses a run dir.
# Usage: scripts/run_flow.sh RUN_TAG [extra openlane args, e.g. --to Yosys.Synthesis]
. "$(dirname "$0")/magic_pin.sh" || exit 1
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
TAG=${1:?usage: scripts/run_flow.sh RUN_TAG [openlane args]}; shift
RUN_DIR=$ROOT/pnr/openlane/runs/$TAG
die() { echo "run_flow.sh: $*" >&2; exit 2; }
for a in "$@"; do
  case $a in --overwrite|--last-run|--run-tag|--run-tag=*) die "refusing $a (reuses or overwrites a run dir)";; esac
done
case $ROOT in *[,\ ]*) die "repo path has a comma or space: $ROOT";; esac
[ -e "$RUN_DIR" ] && die "run tag exists: $RUN_DIR (OpenLane would append to it)"
W=$ROOT/weights/hex/weights_all.hex; B=$ROOT/weights/hex
[ -f "$W" ] || die "missing $W"
[ -d "$B" ] || die "missing $B"
CFG=${RUN_FLOW_CONFIG:-$ROOT/pnr/openlane/config.json}
# Pre-route layer RC calibrated to extraction (DECISIONS.md LIM-19). OpenLane reads
# LAYERS_RC and VIAS_RC from the environment; reproduce_19ns.sh loads the same file.
RC=$ROOT/pnr/openlane/rc_calibration.env
[ -f "$RC" ] || die "missing $RC"
set -a; . "$RC"; set +a
# ioplace_parser 0.4.0 ships an ANTLR 4.10.1 parser but declares runtime <4.10, which breaks
# Odb.CustomIOPlacement (DECISIONS.md, known tool issues). Same fix as reproduce_19ns.sh:
# antlr4-python3-runtime 4.13.2 from its own folder, first on PYTHONPATH for this run only.
PF=${MNIST_PYFIX:-$HOME/.local/share/mnist_cnn_asic/pyfix}
[ -d "$PF/antlr4" ] || python3 -m pip install -q --target "$PF" antlr4-python3-runtime==4.13.2 || die "pip install antlr4-python3-runtime 4.13.2 into $PF"
V=$(PYTHONPATH=$PF python3 -c "import importlib.metadata as m; print(m.version('antlr4-python3-runtime'))" 2>/dev/null || true)
[ "$V" = 4.13.2 ] || die "antlr4 from $PF is '$V', want 4.13.2"
export PYTHONPATH=$PF${PYTHONPATH:+:$PYTHONPATH}
[ -f "$CFG" ] || die "missing $CFG"
exec openlane "$CFG" --run-tag "$TAG" \
  -c "VERILOG_DEFINES=WEIGHT_HEX_PATH=\"$W\",BIAS_HEX_DIR=\"$B\"" "$@"
