#!/bin/bash
# PPA sweep: find the closing frequency with honest macro views.
# Baseline v3b = 30ns @ 1500um: setup -0.535ns, hold -0.160ns @ max_ss.
set -e
cd /home/ak_4682/mnist_cnn_asic

run () {  # $1=tag  $2=period  $3=die  $4=density
    echo "=== $1 : ${2}ns, ${3}um, ${4}% ==="
    python3 - "$2" "$3" "$4" <<'PY'
import json,sys
per,die,den = float(sys.argv[1]), int(sys.argv[2]), int(sys.argv[3])
c=json.load(open('pnr/openlane/config.json'))
c["CLOCK_PERIOD"]=per
c["DIE_AREA"]=f"0 0 {die} {die}"
c["CORE_AREA"]=f"10 10 {die-10} {die-10}"
c["PL_TARGET_DENSITY_PCT"]=den
json.dump(c,open('pnr/openlane/config.json','w'),indent=4)
PY
    sed -i "s/^create_clock .*/create_clock -name clk -period $2 [get_ports clk]/" syn/constraints.sdc
    python3 scripts/preflight.py
    ( cd pnr/openlane && python3 -m openlane ./config.json --design-dir . --run-tag "$1" ) \
        > logs/run_$1.log 2>&1 || echo "  ($1 exited nonzero - check log)"
    echo "  done: $1"
}

run sweep_32ns   32  1500 45     # A: modest relax
run sweep_35ns   35  1500 45     # A: full relax
run sweep_30_tight 30 1400 50    # B: tighter floorplan, same clock
