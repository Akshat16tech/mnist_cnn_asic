#!/usr/bin/env python3
"""
flow_guard.py — pre/post-run integrity gate for OpenLane 2.

CHECK 1 (--check-modules): no two files in rtl/ may define the same module.
    The defect that broke this design was feature_buffer.v and
    feature_buffer_bb.v both declaring `module feature_buffer`, with only
    the empty stub listed in VERILOG_FILES. Scanning VERILOG_FILES alone
    would not have caught it, so this scans the whole rtl/ tree.

CHECK 2 (--post): which config.json keys did OpenLane silently drop?
    Any key present in config.json but absent from the run's resolved.json
    had no effect. OpenLane accepts unknown keys without warning.

Usage:
    python3 scripts/flow_guard.py --check-modules pnr/openlane/config.json
    python3 scripts/flow_guard.py --post pnr/openlane/runs/canonical_v2
"""
import json, sys, glob


def check_duplicate_modules(cfg_path, scan_tree=True):
    cfg = json.load(open(cfg_path))
    files = sorted(glob.glob("rtl/**/*.v", recursive=True)) if scan_tree \
            else cfg["VERILOG_FILES"]
    in_flow = set(cfg["VERILOG_FILES"])
    seen = {}
    bad = False

    for f in files:
        for line in open(f):
            s = line.strip()
            if s.startswith("module "):
                n = s.split()[1].split("(")[0].split("#")[0]
                if n in seen:
                    a, b = seen[n], f
                    ai = "IN FLOW " if any(a in x for x in in_flow) else "not used"
                    bi = "IN FLOW " if any(b in x for x in in_flow) else "not used"
                    print(f"DUPLICATE MODULE '{n}':")
                    print(f"    [{ai}] {a}")
                    print(f"    [{bi}] {b}")
                    bad = True
                seen[n] = f

    if bad:
        print("\nFAIL: duplicate module definitions across rtl/")
        sys.exit(1)
    print(f"OK: {len(seen)} modules across {len(files)} files, no duplicates")


def check_dropped_keys(run_dir):
    resolved = json.load(open(f"{run_dir}/resolved.json"))
    cfg      = json.load(open("pnr/openlane/config.json"))
    dropped  = [k for k in cfg if k not in resolved]

    if dropped:
        print(f"*** {len(dropped)} CONFIG KEYS SILENTLY DROPPED ***")
        for k in dropped:
            print(f"    {k} = {cfg[k]}")
    else:
        print("OK: all config keys survived into resolved.json")
    return dropped


if __name__ == "__main__":
    if len(sys.argv) < 3:
        print(__doc__)
        sys.exit(2)
    if sys.argv[1] == "--check-modules":
        check_duplicate_modules(sys.argv[2])
    elif sys.argv[1] == "--post":
        check_dropped_keys(sys.argv[2])
    else:
        print(__doc__)
        sys.exit(2)
