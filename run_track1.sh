#!/bin/bash

# --- A3 gates (2026-08-26). Both were written and never wired: preflight.py
# --- appeared only in scripts/run_sweep.sh:20, flow_guard.py nowhere at all.
python3 scripts/preflight.py || exit 1
python3 scripts/flow_guard.py --check-keys pnr/openlane/config.json || exit 1
set -e

# Resolve the repo root BEFORE any cd -- BASH_SOURCE is relative when the script
# is invoked as ./run_track1.sh, so computing this later (after the cd into
# sim/) resolved every path one directory too deep.
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RUNS="$REPO/pnr/openlane/runs"

echo "=== TRACK 1: SILICON SIGN-OFF ANALYSIS ==="

# 1. Run Gate-Level Simulation (GLS)
echo "[1/3] Compiling Gate-Level Simulation..."
cd "$REPO/sim"

# Define paths to Sky130 standard cell models
PDK_ROOT="/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af"
CELL_VERILOG="$PDK_ROOT/sky130A/libs.ref/sky130_fd_sc_hd/verilog/sky130_fd_sc_hd.v"
PRIMITIVES="$PDK_ROOT/sky130A/libs.ref/sky130_fd_sc_hd/verilog/primitives.v"

# ---------------------------------------------------------------------------
# Netlist selection (roadmap-v3 item 0E, fixed 2026-08-12).
#
# This used to hardcode:
#     ../pnr/openlane/runs/golden_v1/52-openroad-fillinsertion/mnist_cnn_top.pnl.v
# That path does not exist. golden_v1 is the congestion-failure run and has NO
# step directories at all -- only flow.log, resolved.json, tmp and warning.log --
# so this script could never have run as written. Two further traps in the old
# form: the fill-insertion step number is not stable across runs (canonical_v2
# has 52-, baseline_v3b has 51-), and hardcoding any single run means the script
# silently goes stale the moment a newer one exists.
#
# Now: pass the run tag as $1, the step directory is globbed, and every path is
# checked before use.
# ---------------------------------------------------------------------------
usage_and_die() {
    echo "usage: $0 <run-tag>" >&2
    echo "" >&2
    echo "run tags under $RUNS that contain a fill-insertion netlist:" >&2
    local found=0
    for d in "$RUNS"/*/; do
        for step in "$d"*-openroad-fillinsertion; do
            [ -f "$step/mnist_cnn_top.pnl.v" ] || continue
            echo "    $(basename "$d")   ($(basename "$step"))" >&2
            found=1
        done
    done
    [ "$found" -eq 1 ] || echo "    (none -- no completed run has one)" >&2
    exit 1
}

[ $# -eq 1 ] || usage_and_die
RUN_TAG="$1"
[ -d "$RUNS/$RUN_TAG" ] || { echo "no such run: $RUNS/$RUN_TAG" >&2; usage_and_die; }

NETLIST=""
for step in "$RUNS/$RUN_TAG"/*-openroad-fillinsertion; do
    [ -f "$step/mnist_cnn_top.pnl.v" ] && NETLIST="$step/mnist_cnn_top.pnl.v"
done
[ -n "$NETLIST" ] || {
    echo "run '$RUN_TAG' has no *-openroad-fillinsertion/mnist_cnn_top.pnl.v" >&2
    echo "(did it complete? check $RUNS/$RUN_TAG/flow.log)" >&2
    exit 1
}

for f in "$CELL_VERILOG" "$PRIMITIVES"; do
    [ -f "$f" ] || { echo "PDK file missing: $f" >&2; exit 1; }
done

echo "  run tag: $RUN_TAG"
echo "  netlist: $NETLIST"

# PROVENANCE WARNING: no PnR run in this repo postdates dabdae9 (the fc_layer
# capture fix). Any GLS result from an existing run describes RTL that no longer
# exists. Re-run PnR before citing anything produced here. See DEBUG_JOURNAL D-008.
echo "  WARNING: verify this run postdates dabdae9 before citing its results."

# NOTE (not fixed here -- roadmap-v3 6B): the iverilog line below uses
# -DUNIT_DELAY with no \$sdf_annotate, so this GLS cannot detect timing
# failures despite the summary text at the end claiming to check for them.
#
# KNOWN BLOCKER, surfaced by testing this fix (2026-08-12, roadmap-v3 6B):
# with the netlist now resolving correctly, iverilog gets as far as elaboration
# and fails with exit 4:
#     error: Unknown module type: feature_buffer / image_buffer / weight_rom
#     *** These modules were missing: feature_buffer, image_buffer, weight_rom
# The routed netlist instantiates the three macros as blackboxes and nothing
# here supplies a model for them. Adding the behavioural sources --
#     $REPO/rtl/memory/feature_buffer.v image_buffer.v weight_rom.v
# (the REAL files, never the _bb.v stubs) -- to the iverilog line below is the
# likely fix, but it changes what this GLS actually proves, so it is a 6B
# decision and is deliberately NOT made here. This script therefore still does
# not complete; the 0E fix was to stop it pointing at a run that does not exist.

# Compile
iverilog -DUSE_POWER_PINS -DUNIT_DELAY=#0.1 -o gls_sim \
    tb_gls.v $NETLIST $CELL_VERILOG $PRIMITIVES

echo "Running Simulation..."
vvp gls_sim > gls_log.txt
echo "GLS Complete. Check gls_waveforms.vcd in GTKWave."

# 2. Run Crosstalk Analysis
echo "[2/3] Analyzing Crosstalk (SPEF)..."
cd ~/mnist_cnn_asic/scripts
python3 parse_spef.py > crosstalk_report.txt
cat crosstalk_report.txt

# 3. Summary
echo "[3/3] Analysis Complete."
echo "Check 'sim/gls_log.txt' for timing violations."
echo "Check 'scripts/crosstalk_report.txt' for noise risks."
