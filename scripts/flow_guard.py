#!/usr/bin/env python3
"""
flow_guard.py — pre/post-run integrity gate for OpenLane 2.

CHECK 1 (--check-modules): the RIGHT member of each duplicate module pair is in
    the flow, and there are no other duplicates.

    Original behaviour (2026-08-12: replaced) was "no two files in rtl/ may
    define the same module", which this repo can never satisfy. feature_buffer
    and image_buffer (and weight_rom, until it moved to docs/history on
    2026-09-26) each intentionally have TWO sources -- a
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

CHECK 3 (--check-keys): which config.json keys are deprecated, unknown, or
    trigger a hidden migration -- and what does each one actually resolve to?

    This repo has been bitten three times by keys whose real effect was
    invisible to a grep for the modern name (DEBUG_JOURNAL D-009, D-012):

      * FP_IO_MODE / GLB_RESIZER_TIMING_OPTIMIZATIONS -- deprecated aliases.
        canonical_v2 was configured through them, so deleting those lines during
        a cleanup silently reverted two keys to OpenLane defaults, costing
        ~3.15 ns of setup margin with no visible diff (D-009).
      * VERILATOR_LINT_ARGS -- not a variable in OpenLane 2 at all. Accepted,
        warned about once, then ignored forever.
      * DIODE_INSERTION_STRATEGY -- not a Variable; a migration in
        openlane/config/config.py that FORCE-WRITES three other keys, one of
        which (RUN_ANTENNA_REPAIR) it sets to False, overriding a default of
        True. Antenna repair was therefore off in every run this project has
        ever done, including the taped-out one (D-012 Finding 8).

    The variable table is read from the installed OpenLane, not hardcoded, so
    this cannot drift from the tool. Exits 1 if anything is flagged.

Usage:
    python3 scripts/flow_guard.py --check-modules pnr/openlane/config.json
    python3 scripts/flow_guard.py --check-modules <cfg> --flow sim
    python3 scripts/flow_guard.py --post pnr/openlane/runs/canonical_v2
    python3 scripts/flow_guard.py --check-keys pnr/openlane/config.json
"""
import json, sys, glob, os

# Keys that are NOT OpenLane Variables but are intercepted by migration code in
# openlane/config/config.py, which force-writes other keys. Introspection cannot
# see these, so they are declared here. Value is the human description of what
# the migration actually does.
MIGRATIONS = {
    "DIODE_INSERTION_STRATEGY": (
        "force-writes GRT_REPAIR_ANTENNAS (alias of RUN_ANTENNA_REPAIR, default True), "
        "RUN_HEURISTIC_DIODE_INSERTION and DIODE_ON_PORTS. Strategy 4 leaves "
        "RUN_ANTENNA_REPAIR=False, disabling OpenROAD.RepairAntennas. "
        "Set those three keys explicitly instead."
    ),
}

# Modules that legitimately have two sources. Value is the suffix of the file
# that each flow is REQUIRED to use. Adding an entry here is a deliberate
# statement that the duplication is intended -- do not add one to silence a
# genuine duplicate.
#
# CHANGED 2026-08-26: pnr now requires ".v", not "_bb.v". The blackbox stubs
# belong to the RETIRED canonical line, where the three memories were hand-drawn
# abstracts with no contents. On the sram line the behavioural wrappers are the
# correct pnr source: feature_buffer.v and image_buffer.v instantiate real
# sky130_sram_1kbyte_1rw1r_8x1024_8 macros, and weight_buffer.v
# (since 2026-09-26) adds two more that the host fills with weights over AXI. The *_bb.v files
# remain on disk as history; this check now fails if one enters the flow.
DUAL_SOURCE = {
    "feature_buffer": {"pnr": ".v", "sim": ".v"},
    "image_buffer":   {"pnr": ".v", "sim": ".v"},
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


def _openlane_variables():
    """modern-name -> Variable, and deprecated-alias -> modern-name.

    Read from the installed OpenLane so the table cannot drift from the tool.
    """
    from openlane.flows import Flow
    from openlane.config import universal_flow_config_variables

    flow = Flow.factory.get("Classic")
    modern = {}
    for src in (getattr(flow, "config_vars", []), universal_flow_config_variables):
        for v in src:
            modern[v.name] = v
    for step in flow.Steps:
        for v in getattr(step, "config_vars", []):
            modern[v.name] = v

    deprecated = {}
    for name, v in modern.items():
        for d in (getattr(v, "deprecated_names", None) or []):
            # entries are either "OLD_NAME" or ("OLD_NAME", migration_callable)
            deprecated[d[0] if isinstance(d, tuple) else d] = name
    return modern, deprecated


def check_keys(cfg_path):
    """Flag deprecated / unknown / migration-triggering keys in config.json."""
    try:
        modern, deprecated = _openlane_variables()
    except Exception as e:
        print(f"FAIL: could not introspect OpenLane variables: {e}")
        sys.exit(2)

    cfg = json.load(open(cfg_path))

    dep_hits, unknown_hits, migration_hits = [], [], []
    for k in cfg:
        if k in MIGRATIONS:
            migration_hits.append(k)
        elif k in modern:
            continue
        elif k in deprecated:
            dep_hits.append(k)
        elif k.startswith("//") or k in ("DESIGN_DIR", "meta"):
            continue  # comment / harness keys, not OpenLane variables
        else:
            unknown_hits.append(k)

    total = len(dep_hits) + len(unknown_hits) + len(migration_hits)
    if not total:
        print(f"OK: {len(cfg)} config keys, none deprecated / unknown / migration-triggering "
              f"(checked against {len(modern)} OpenLane variables, {len(deprecated)} aliases)")
        return 0

    if migration_hits:
        print(f"*** {len(migration_hits)} KEY(S) TRIGGERING A HIDDEN MIGRATION ***")
        for k in migration_hits:
            print(f"    {k} = {json.dumps(cfg[k])}")
            print(f"        -> {MIGRATIONS[k]}")
    if dep_hits:
        print(f"*** {len(dep_hits)} DEPRECATED KEY(S) ***")
        for k in dep_hits:
            print(f"    {k} = {json.dumps(cfg[k])}")
            print(f"        -> resolves to {deprecated[k]}; write that name instead")
    if unknown_hits:
        print(f"*** {len(unknown_hits)} UNKNOWN KEY(S) -- ACCEPTED AND IGNORED ***")
        for k in unknown_hits:
            print(f"    {k} = {json.dumps(cfg[k])}")
            print(f"        -> not a variable in this OpenLane; it has NO effect")

    print(f"\nFAIL: {total} config key(s) do not mean what they appear to mean")
    return 1


if __name__ == "__main__":
    if len(sys.argv) < 3:
        print(__doc__)
        sys.exit(2)
    if sys.argv[1] == "--check-keys":
        sys.exit(check_keys(sys.argv[2]))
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
