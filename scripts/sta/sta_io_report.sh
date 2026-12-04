#!/usr/bin/env bash
# Report I/O port timing margins for a finished OpenLane run.
#
# OpenLane's signoff STA reports the worst 1000 paths over all endpoints, which in
# this design are entirely flip-flop endpoints -- output-port margins never appear.
# This fills that gap without touching the vendored OpenLane scripts. See
# scripts/sta/sta_io_report.tcl and docs/journal/DEBUG_JOURNAL.md D-012.
#
# Usage:
#   ./scripts/sta/sta_io_report.sh <run-tag> [corner]
#
# Default corner is max_ss_100C_1v60, the binding setup corner for this design.
# Output goes to <run>/sta_io_report.<corner>.rpt and to stdout.

set -euo pipefail

REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
RUNS_DIR="$REPO_ROOT/pnr/openlane/runs"

if [ $# -lt 1 ]; then
    echo "usage: $0 <run-tag> [corner]" >&2
    echo "available runs:" >&2
    ls -1 "$RUNS_DIR" 2>/dev/null | sed 's/^/  /' >&2
    exit 1
fi

RUN_TAG="$1"
CORNER="${2:-max_ss_100C_1v60}"
RUN_DIR="$RUNS_DIR/$RUN_TAG"

if [ ! -d "$RUN_DIR" ]; then
    echo "ERROR: no such run: $RUN_DIR" >&2
    exit 1
fi

if ! command -v sta >/dev/null 2>&1; then
    echo "ERROR: 'sta' not found on PATH" >&2
    exit 1
fi

OUT="$RUN_DIR/sta_io_report.$CORNER.rpt"

# The per-corner _env_*.tcl does not carry SCRIPTS_DIR, but OpenLane's io.tcl
# loader needs it. Derive it from the installed package rather than hardcoding a
# path that would rot on reinstall.
if [ -z "${SCRIPTS_DIR:-}" ]; then
    SCRIPTS_DIR="$(python3 -c 'import openlane,os;print(os.path.join(os.path.dirname(openlane.__file__),"scripts"))')"
fi
if [ ! -d "$SCRIPTS_DIR" ]; then
    echo "ERROR: could not locate OpenLane scripts dir (got '$SCRIPTS_DIR')" >&2
    exit 1
fi

# Use the SDC the run actually consumed, recorded in the STA step's state_in.json
# -- NOT the working-tree syn/constraints.sdc, which may have moved on since. A
# report that measures an old netlist against new constraints is worse than none.
STA_DIR="$(ls -d "$RUN_DIR"/*stapostpnr* 2>/dev/null | sort | tail -1)"
if [ -z "$STA_DIR" ]; then
    echo "ERROR: no *stapostpnr* step under $RUN_DIR -- did the run reach signoff STA?" >&2
    exit 1
fi
SDC_FILE="$(python3 -c "
import json,sys
d=json.load(open('$STA_DIR/state_in.json'))
sdc=d.get('sdc')
print(sdc if isinstance(sdc,str) else '')
")"
if [ -z "$SDC_FILE" ] || [ ! -f "$SDC_FILE" ]; then
    echo "ERROR: could not resolve the run's SDC from $STA_DIR/state_in.json" >&2
    exit 1
fi
echo "run SDC: $SDC_FILE"

export RUN_DIR CORNER SCRIPTS_DIR SDC_FILE
sta -no_splash -exit "$REPO_ROOT/scripts/sta/sta_io_report.tcl" | tee "$OUT"

echo
echo "written: $OUT"
