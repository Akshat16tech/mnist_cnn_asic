#!/usr/bin/env python3
"""Emit a complete, self-describing OpenLane config for one sweep configuration.

A copy of pnr/openlane/config.json with exactly five keys replaced. No -c
overrides: --override-config splits list values on commas, so DIE_AREA arrives
as '[0'. Each generated file is the exact record of what that configuration ran.
"""
import json, sys, pathlib

REPO  = pathlib.Path(__file__).resolve().parents[2]
SWEEP = REPO / "experiments" / "floorplan_sweep"
BASE  = REPO / "pnr" / "openlane" / "config.json"

CONFIGS = {
    1: (2200, SWEEP / "fp1_die2200_grid700.cfg"),
    2: (2200, SWEEP / "fp2_die2200_v8geom.cfg"),
    4: (2500, SWEEP / "fp4_die2500_grid798.cfg"),
    5: (2200, REPO / "pnr" / "openlane" / "macro_placement_v2.cfg"),
}

n = int(sys.argv[1])
if n not in CONFIGS:
    sys.exit(f"configuration {n} is not defined")
die, mpc = CONFIGS[n]
if not mpc.is_file():
    sys.exit(f"macro placement file missing: {mpc}")

c = json.load(open(BASE))
hi = die - 30
c["DIE_AREA"]              = [0, 0, die, die]
c["CORE_AREA"]             = [30, 30, hi, hi]
c["MACRO_PLACEMENT_CFG"]   = str(mpc)          # bare path, no JSON quoting
c["GRT_ADJUSTMENT"]        = 0.3
c["PL_TARGET_DENSITY_PCT"] = 62

dst = SWEEP / f"config_fpsweep_{n}.json"
json.dump(c, open(dst, "w"), indent=4)
print(f"{dst}")
for k in ("DIE_AREA", "CORE_AREA", "MACRO_PLACEMENT_CFG", "GRT_ADJUSTMENT",
          "GRT_LAYER_ADJUSTMENTS", "PL_TARGET_DENSITY_PCT", "FP_SIZING"):
    print(f"  {k:24s} {c.get(k, '<inherited default>')}")
