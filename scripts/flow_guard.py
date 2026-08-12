#!/usr/bin/env python3
"""
flow_guard.py — pre/post-run integrity gate for OpenLane 2.

CHECK 1 (--check-modules): the RIGHT member of each duplicate module pair is in
    the flow, and there are no other duplicates.

    Original behaviour (2026-08-12: replaced) was "no two files in rtl/ may
    define the same module", which this repo can never satisfy. weight_rom,
    feature_buffer and image_buffer each intentionally have TWO sources -- a
    real behavioural .v for simulation and a same-named _bb.v blackbox for
    OpenLane macro hookup -- and both files exist on disk permanently. The
    check therefore failed on every invocation regardless of the design's
    state, which makes it useless as a gate: an alarm that is always ringing
    gets ignored, and the day it means something nobody notices.

    What actually matters is not whether a module is defined twice, but
    whether the flow picked the correct one:
        PnR  -> the _bb.v blackbox (behavioural memories once synthesised as
                ~900k flip-flops, the golden_v1 defect)
        sim  -> the behavioural .v (the blackbox simulates as empty memory)
    Anything else -- a duplicate that is not a known dual-source pair, both
    members in the flow, neither member in the flow, or the wrong member in
    the flow -- is a real fault and exits 1.

CHECK 2 (--post): which config.json keys did OpenLane silently drop?
    Any key present in config.json but absent from the run's resolved.json
    had no effect. OpenLane accepts unknown keys without warning.

Usage:
    python3 scripts/flow_guard.py --check-modules pnr/openlane/config.json
    python3 scripts/flow_guard.py --check-modules <cfg> --flow sim
    python3 scripts/flow_guard.py --post pnr/openlane/runs/canonical_v2
"""
import json, sys, glob, os

# Modules that legitimately have two sources. Value is the suffix of the file
# that each flow is REQUIRED to use. Adding an entry here is a deliberate
# statement that the duplication is intended -- do not add one to silence a
# genuine duplicate.
DUAL_SOURCE = {
    "weight_rom":     {"pnr": "_bb.v", "sim": ".v"},
    "feature_buffer": {"pnr": "_bb.v", "sim": ".v"},
    "image_buffer":   {"pnr": "_bb.v", "sim": ".v"},
}


def check_duplicate_modules(cfg_path, flow="pnr"):
    """Exit 0 iff every duplicate pair is a known dual-source pair with exactly
    the flow's expected member in VERILOG_FILES. Exit 1 on anything else."""
    if flow not in ("pnr", "sim"):
        print(f"FAIL: unknown flow '{flow}' (expected 'pnr' or 'sim')")
        sys.exit(2)

    cfg = json.load(open(cfg_path))
    files = sorted(glob.glob("rtl/**/*.v", recursive=True))
    in_flow = set(cfg["VERILOG_FILES"])

    # Map module name -> list of files defining it.
    defs = {}
    for f in files:
        for line in open(f):
            s = line.strip()
            if s.startswith("module "):
                n = s.split()[1].split("(")[0].split("#")[0]
                defs.setdefault(n, []).append(f)

    def used(path):
        return any(os.path.basename(path) == os.path.basename(x) for x in in_flow)

    faults, notes = [], []
    for name, paths in sorted(defs.items()):
        if len(paths) == 1:
            continue

        chosen = [p for p in paths if used(p)]

        if name not in DUAL_SOURCE:
            faults.append(f"DUPLICATE MODULE '{name}' is not a known dual-source pair:\n" +
                          "\n".join(f"    [{'IN FLOW ' if used(p) else 'not used'}] {p}"
                                    for p in paths))
            continue

        want_suffix = DUAL_SOURCE[name][flow]
        # The behavioural file is the one NOT ending in _bb.v, so match the
        # longest suffix first to stop ".v" matching "_bb.v".
        expected = [p for p in paths
                    if (p.endswith("_bb.v") if want_suffix == "_bb.v"
                        else p.endswith(".v") and not p.endswith("_bb.v"))]

        if len(chosen) != 1:
            faults.append(
                f"'{name}': expected exactly ONE member in the {flow} flow, found {len(chosen)}:\n" +
                "\n".join(f"    [{'IN FLOW ' if used(p) else 'not used'}] {p}" for p in paths))
        elif not expected:
            faults.append(f"'{name}': no file matching the expected '{want_suffix}' form for flow={flow}")
        elif os.path.basename(chosen[0]) != os.path.basename(expected[0]):
            faults.append(
                f"'{name}': WRONG MEMBER in the {flow} flow\n"
                f"    in flow : {chosen[0]}\n"
                f"    expected: {expected[0]}")
        else:
            notes.append(f"    ok: {name} -> {os.path.basename(chosen[0])} (flow={flow})")

    if faults:
        for x in faults:
            print(x)
        print(f"\nFAIL: module/flow mismatch ({len(faults)} problem(s))")
        sys.exit(1)

    print(f"OK: {len(defs)} modules across {len(files)} files; "
          f"{len(notes)} dual-source pair(s) correctly resolved for flow={flow}")
    for n in notes:
        print(n)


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
        flow = "pnr"
        if "--flow" in sys.argv:
            flow = sys.argv[sys.argv.index("--flow") + 1]
        check_duplicate_modules(sys.argv[2], flow=flow)
    elif sys.argv[1] == "--post":
        check_dropped_keys(sys.argv[2])
    else:
        print(__doc__)
        sys.exit(2)
