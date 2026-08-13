#!/usr/bin/env python3
"""
gen_signoff.py — generate docs/SIGNOFF_MANIFEST.md programmatically from a
single OpenLane run directory, instead of hand-transcribing numbers (see
DEBUG_JOURNAL.md D-005, D-006 for why this exists: two hand-typed accuracy
claims and one transposed power table were previously undetectable as wrong
because nothing in the repo actually produced them).

Usage:
    python3 gen_signoff.py <run_dir> [--out docs/SIGNOFF_MANIFEST.md] [--regression-log PATH]

    <run_dir> is e.g. pnr/openlane/runs/canonical_v2
    It must contain <run_dir>/final/metrics.csv (OpenLane's own aggregated
    metrics -- written by the flow itself, not by this script).

Design intent:
    - Every number in the output manifest is either (a) read directly out of
      final/metrics.csv, or (b) cross-checked against the raw report text
      that produced that metric (LVS netgen report, magic DRC report,
      antenna summary report). If the raw report and metrics.csv disagree,
      the script FAILS LOUDLY instead of picking one silently.
    - If a metric key is missing from metrics.csv, the manifest says
      "NOT FOUND in metrics.csv" instead of omitting the line or guessing --
      an absent number should be visibly absent, not silently dropped.
    - The manifest always records which run_dir and which metrics.csv file
      (with mtime) it was generated from, so a stale run can never be
      confused with a fresh one again (see D-001: git config vs disk config
      provenance gap).
"""

import argparse
import csv
import datetime
import os
import re
import sys


REQUIRED_KEYS = [
    "design__instance__area",
    "design__die__area",
    "design__core__area",
    "design__instance__area__stdcell",
    "design__instance__area__macros",
    "design__instance__utilization",
    "design__instance__utilization__stdcell",
    "power__internal__total",
    "power__switching__total",
    "power__leakage__total",
    "power__total",
    "timing__setup__ws",
    "timing__setup__wns",
    "timing__setup__tns",
    "timing__hold__ws",
    "timing__hold__wns",
    "timing__hold__tns",
    "timing__setup_vio__count",
    "timing__hold_vio__count",
    "design__max_fanout_violation__count",
    "design__max_slew_violation__count",
    "design__max_cap_violation__count",
    "design__disconnected_pin__count",
    "design__critical_disconnected_pin__count",
    "design__power_grid_violation__count",
    "antenna__violating__nets",
    "antenna__violating__pins",
    "route__antenna_violation__count",
    "route__drc_errors",
    "magic__drc_error__count",
    "klayout__drc_error__count",
    "design__lvs_device_difference__count",
    "design__lvs_net_difference__count",
    "design__lvs_property_fail__count",
    "design__lvs_error__count",
    "design__lvs_unmatched_device__count",
    "design__lvs_unmatched_net__count",
    "design__lvs_unmatched_pin__count",
]

CORNER_SUFFIXES = None  # discovered dynamically from the CSV, see load_metrics()


def load_metrics(metrics_csv_path):
    if not os.path.isfile(metrics_csv_path):
        sys.exit(f"FATAL: {metrics_csv_path} does not exist. "
                  f"Cannot generate a signoff manifest without OpenLane's own "
                  f"metrics output -- refusing to guess.")
    metrics = {}
    with open(metrics_csv_path, newline="") as f:
        reader = csv.reader(f)
        header = next(reader, None)
        if header != ["Metric", "Value"]:
            sys.exit(f"FATAL: {metrics_csv_path} header is {header!r}, "
                      f"expected ['Metric', 'Value']. Format may have changed "
                      f"-- refusing to parse blind.")
        for row in reader:
            if len(row) != 2:
                continue
            metrics[row[0]] = row[1]
    return metrics


def get(metrics, key):
    """Return the value for key, or an explicit NOT-FOUND marker."""
    if key not in metrics:
        return "**NOT FOUND in metrics.csv**"
    return metrics[key]


def find_corners(metrics):
    """Discover which STA corners actually exist in this run's metrics.csv,
    from keys like timing__setup__wns__corner:nom_tt_025C_1v80."""
    corners = set()
    pat = re.compile(r"__corner:([A-Za-z0-9_]+)$")
    for k in metrics:
        m = pat.search(k)
        if m:
            corners.add(m.group(1))
    return sorted(corners)


def cross_check_lvs(run_dir, metrics):
    """Find the actual netgen LVS report under run_dir and confirm its
    verdict text agrees with metrics.csv's lvs_error__count. Returns a
    (verdict_text, ok) tuple. Does not swallow disagreement -- if metrics
    say clean but the report doesn't say 'match uniquely', that is surfaced,
    not resolved."""
    candidates = []
    for root, _, files in os.walk(run_dir):
        for fn in files:
            if fn == "lvs.netgen.rpt":
                candidates.append(os.path.join(root, fn))
    if not candidates:
        return ("NO LVS REPORT FOUND on disk", False)
    # Use the most recently modified one if multiple exist (e.g. retries).
    report_path = max(candidates, key=os.path.getmtime)
    with open(report_path, errors="replace") as f:
        text = f.read()
    metrics_say_clean = get(metrics, "design__lvs_error__count") == "0"
    report_says_match = "match uniquely" in text.lower() or "circuits match" in text.lower()
    if metrics_say_clean != report_says_match:
        return (f"MISMATCH between metrics.csv (lvs_error__count="
                 f"{get(metrics, 'design__lvs_error__count')}) and report text "
                 f"at {report_path} (contains 'match uniquely': {report_says_match}). "
                 f"NOT resolving automatically -- verify manually.", False)
    verdict = "Circuits match uniquely (netgen LVS clean)" if report_says_match \
        else f"LVS reports mismatches -- see {report_path}"
    return (verdict, True)


def cross_check_drc(run_dir, metrics):
    candidates = []
    for root, _, files in os.walk(run_dir):
        for fn in files:
            if fn == "drc_violations.magic.rpt":
                candidates.append(os.path.join(root, fn))
    if not candidates:
        return ("NO MAGIC DRC REPORT FOUND on disk", False)
    report_path = max(candidates, key=os.path.getmtime)
    with open(report_path, errors="replace") as f:
        text = f.read()
    m = re.search(r"COUNT:\s*(\d+)", text)
    report_count = m.group(1) if m else None
    metrics_count = get(metrics, "magic__drc_error__count")
    if report_count is None:
        return (f"Could not parse a COUNT from {report_path}", False)
    if report_count != metrics_count:
        return (f"MISMATCH: {report_path} says COUNT: {report_count}, "
                 f"metrics.csv says magic__drc_error__count={metrics_count}. "
                 f"NOT resolving automatically -- verify manually.", False)
    return (f"{report_count} magic DRC violations (report and metrics.csv agree)", True)


def cross_check_antenna(run_dir, metrics):
    candidates = []
    for root, _, files in os.walk(run_dir):
        for fn in files:
            if fn == "antenna_summary.rpt":
                candidates.append(os.path.join(root, fn))
    if not candidates:
        return ("NO ANTENNA SUMMARY REPORT FOUND on disk", False)
    report_path = max(candidates, key=os.path.getmtime)
    with open(report_path, errors="replace") as f:
        text = f.read()
    # Count violation table rows: lines that start with a pipe-delimited
    # numeric partial/required pair, e.g. "│ 1.80  │ 719.69  │ 400.00 ..."
    row_count = len(re.findall(r"│\s*[\d.]+\s*│\s*[\d.]+\s*│\s*[\d.]+", text))
    metrics_count = get(metrics, "antenna__violating__nets")
    if str(row_count) != str(metrics_count):
        return (f"MISMATCH: {report_path} table has {row_count} violation "
                 f"row(s), metrics.csv says antenna__violating__nets="
                 f"{metrics_count}. NOT resolving automatically -- verify "
                 f"which is stale.", False)
    return (f"{row_count} antenna violation(s) (report table and metrics.csv agree)", True)


def parse_regression_log(log_path):
    """Optional: fold in a functional regression result if a log path is
    given. Uses the same MATCH/MISMATCH counting mistake fixed earlier this
    session (grep -c 'MATCH' counts MISMATCH lines too, since MISMATCH
    contains the substring MATCH -- must subtract, not just grep -c)."""
    if not log_path or not os.path.isfile(log_path):
        return None
    match_count = 0
    mismatch_count = 0
    with open(log_path, errors="replace") as f:
        for line in f:
            if "MISMATCH" in line:
                mismatch_count += 1
            elif "MATCH" in line:
                match_count += 1
    total = match_count + mismatch_count
    return {
        "match": match_count,
        "mismatch": mismatch_count,
        "total": total,
    }


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("run_dir", help="e.g. pnr/openlane/runs/canonical_v2")
    ap.add_argument("--out", default="docs/SIGNOFF_MANIFEST.md")
    ap.add_argument("--regression-log", default=None,
                     help="optional path to a cocotb regression log to fold "
                          "in a MATCH/MISMATCH functional tally")
    args = ap.parse_args()

    run_dir = args.run_dir.rstrip("/")
    metrics_csv_path = os.path.join(run_dir, "final", "metrics.csv")
    metrics = load_metrics(metrics_csv_path)

    missing = [k for k in REQUIRED_KEYS if k not in metrics]
    if missing:
        print(f"WARNING: {len(missing)} expected metric keys are missing "
              f"from {metrics_csv_path}:", file=sys.stderr)
        for k in missing:
            print(f"  - {k}", file=sys.stderr)
        print("These will be rendered as 'NOT FOUND in metrics.csv' rather "
              "than silently omitted.", file=sys.stderr)

    lvs_verdict, lvs_ok = cross_check_lvs(run_dir, metrics)
    drc_verdict, drc_ok = cross_check_drc(run_dir, metrics)
    antenna_verdict, antenna_ok = cross_check_antenna(run_dir, metrics)

    corners = find_corners(metrics)

    regression = None
    if args.regression_log:
        regression = parse_regression_log(args.regression_log)

    mtime = datetime.datetime.fromtimestamp(
        os.path.getmtime(metrics_csv_path)
    ).strftime("%Y-%m-%d %H:%M:%S")
    generated = datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S")

    lines = []
    lines.append("# Signoff Manifest")
    lines.append("")
    lines.append("**This file is generated by `scripts/gen_signoff.py`. "
                  "Do not hand-edit — regenerate it instead.**")
    lines.append("")
    lines.append(f"- Source run directory: `{run_dir}`")
    lines.append(f"- Source metrics file: `{metrics_csv_path}` "
                  f"(modified {mtime})")
    lines.append(f"- Manifest generated: {generated}")
    lines.append("")

    lines.append("## Cross-check status")
    lines.append("")
    lines.append(f"- LVS: {'OK' if lvs_ok else 'FLAGGED'} — {lvs_verdict}")
    lines.append(f"- Magic DRC: {'OK' if drc_ok else 'FLAGGED'} — {drc_verdict}")
    lines.append(f"- Antenna: {'OK' if antenna_ok else 'FLAGGED'} — {antenna_verdict}")
    if not (lvs_ok and drc_ok and antenna_ok):
        lines.append("")
        lines.append("> **At least one cross-check above disagrees between "
                      "metrics.csv and the raw tool report. Resolve this "
                      "before treating this manifest as signoff-clean.**")
    lines.append("")

    lines.append("## Area / utilization")
    lines.append("")
    lines.append(f"- Die area: {get(metrics, 'design__die__area')} um^2")
    lines.append(f"- Core area: {get(metrics, 'design__core__area')} um^2")
    lines.append(f"- Instance area (total): {get(metrics, 'design__instance__area')} um^2")
    lines.append(f"- Instance area (stdcell): {get(metrics, 'design__instance__area__stdcell')} um^2")
    lines.append(f"- Instance area (macros): {get(metrics, 'design__instance__area__macros')} um^2")
    lines.append(f"- Utilization: {get(metrics, 'design__instance__utilization')}")
    lines.append(f"- Utilization (stdcell only): {get(metrics, 'design__instance__utilization__stdcell')}")
    lines.append("")

    lines.append("## Power")
    lines.append("")
    lines.append(f"- Internal: {get(metrics, 'power__internal__total')} W")
    lines.append(f"- Switching: {get(metrics, 'power__switching__total')} W")
    lines.append(f"- Leakage: {get(metrics, 'power__leakage__total')} W")
    lines.append(f"- Total: {get(metrics, 'power__total')} W")
    lines.append("")

    lines.append("## Static timing")
    lines.append("")
    lines.append(f"- Setup worst slack (WS, actual margin): {get(metrics, 'timing__setup__ws')} ns")
    lines.append(f"- Setup WNS (worst *negative* slack): {get(metrics, 'timing__setup__wns')} ns")
    lines.append(f"- Setup TNS (worst across corners): {get(metrics, 'timing__setup__tns')} ns")
    lines.append(f"- Hold worst slack (WS, actual margin): {get(metrics, 'timing__hold__ws')} ns")
    lines.append(f"- Hold WNS (worst *negative* slack): {get(metrics, 'timing__hold__wns')} ns")
    lines.append(f"- Hold TNS (worst across corners): {get(metrics, 'timing__hold__tns')} ns")
    lines.append(f"- Setup violating paths (all corners): {get(metrics, 'timing__setup_vio__count')}")
    lines.append(f"- Hold violating paths (all corners): {get(metrics, 'timing__hold_vio__count')}")
    lines.append("")
    lines.append("> **WNS vs WS.** OpenLane's `__wns` is worst *negative* slack and is "
                 "clamped to `0.0` when nothing is negative — so a WNS of 0.0 means "
                 "\"no violations\", NOT \"zero margin\". The actual margin is `__ws`. "
                 "Quote WS when reporting how much headroom the design has, and WNS only "
                 "when reporting how far it is in violation. Earlier versions of this "
                 "manifest printed WNS alone, which made +4.72 ns of setup margin read as "
                 "0.0.")
    if corners:
        lines.append("")
        lines.append("| Corner | Setup WS | Setup TNS | Setup vio | Hold WS | Hold TNS | Hold vio |")
        lines.append("|---|---|---|---|---|---|---|")
        for c in corners:
            sw = get(metrics, f"timing__setup__ws__corner:{c}")
            st = get(metrics, f"timing__setup__tns__corner:{c}")
            sv = get(metrics, f"timing__setup_vio__count__corner:{c}")
            hw = get(metrics, f"timing__hold__ws__corner:{c}")
            ht = get(metrics, f"timing__hold__tns__corner:{c}")
            hv = get(metrics, f"timing__hold_vio__count__corner:{c}")
            lines.append(f"| {c} | {sw} | {st} | {sv} | {hw} | {ht} | {hv} |")
    lines.append("")
    lines.append("> **Read the per-corner columns, not the flow's exit code.** OpenLane's "
                 "violation checkers gate only on corners matching "
                 "`TIMING_VIOLATION_CORNERS`; violations at any other corner are emitted as "
                 "a WARNING and the flow still exits 0 "
                 "(`openlane/steps/checker.py`, err_violating_corner vs "
                 "warn_violating_corner). `canonical_v4_restore` exited 0 with "
                 "**55 hold violating paths** for exactly this reason — every one was in an "
                 "`ss` corner while the sky130 default filter was `[\"*tt*\"]`. "
                 "A zero exit code is therefore NOT evidence of timing closure at any "
                 "corner this manifest does not show. See DEBUG_JOURNAL D-013-B.")
    lines.append("")

    lines.append("## Design rule violations (DRV)")
    lines.append("")
    lines.append(f"- Max fanout violations: {get(metrics, 'design__max_fanout_violation__count')}")
    lines.append(f"- Max slew violations: {get(metrics, 'design__max_slew_violation__count')}")
    lines.append(f"- Max cap violations: {get(metrics, 'design__max_cap_violation__count')}")
    lines.append(f"- Disconnected pins: {get(metrics, 'design__disconnected_pin__count')}")
    lines.append(f"- Disconnected pins (critical): {get(metrics, 'design__critical_disconnected_pin__count')}")
    if corners:
        lines.append("")
        lines.append("| Corner | Max fanout vio | Max slew vio | Max cap vio |")
        lines.append("|---|---|---|---|")
        for c in corners:
            fo = get(metrics, f"design__max_fanout_violation__count__corner:{c}")
            sl = get(metrics, f"design__max_slew_violation__count__corner:{c}")
            cp = get(metrics, f"design__max_cap_violation__count__corner:{c}")
            lines.append(f"| {c} | {fo} | {sl} | {cp} |")
    lines.append("")
    lines.append("> The aggregate figures above are the **worst across corners**, not a sum. "
                 "Max-slew and max-cap checkers declare `corner_override = [\"\"]` "
                 "(match-none) in `openlane/steps/checker.py`, so they **never gate** "
                 "regardless of `TIMING_VIOLATION_CORNERS` — they are reported here and "
                 "nowhere enforced.")
    lines.append("")

    lines.append("## Power grid")
    lines.append("")
    lines.append(f"- Grid violations: {get(metrics, 'design__power_grid_violation__count')}")
    lines.append("")

    lines.append("## Physical verification")
    lines.append("")
    lines.append(f"- Magic DRC error count: {get(metrics, 'magic__drc_error__count')}")
    lines.append(f"- KLayout DRC error count: {get(metrics, 'klayout__drc_error__count')}")
    lines.append(f"- Route DRC errors (final): {get(metrics, 'route__drc_errors')}")
    lines.append(f"- Antenna violating nets: {get(metrics, 'antenna__violating__nets')}")
    lines.append(f"- Antenna violating pins: {get(metrics, 'antenna__violating__pins')}")
    lines.append(f"- Antenna violations (route metric): {get(metrics, 'route__antenna_violation__count')}")
    lines.append("")
    lines.append(f"- LVS device difference count: {get(metrics, 'design__lvs_device_difference__count')}")
    lines.append(f"- LVS net difference count: {get(metrics, 'design__lvs_net_difference__count')}")
    lines.append(f"- LVS property fail count: {get(metrics, 'design__lvs_property_fail__count')}")
    lines.append(f"- LVS error count: {get(metrics, 'design__lvs_error__count')}")
    lines.append(f"- LVS unmatched devices: {get(metrics, 'design__lvs_unmatched_device__count')}")
    lines.append(f"- LVS unmatched nets: {get(metrics, 'design__lvs_unmatched_net__count')}")
    lines.append(f"- LVS unmatched pins: {get(metrics, 'design__lvs_unmatched_pin__count')}")
    lines.append("")

    lines.append("## Functional regression")
    lines.append("")
    if regression is None:
        lines.append("Not provided to this run of the generator "
                      "(`--regression-log` was not passed, or the file "
                      "did not exist). **Do not hand-fill this section — "
                      "regenerate with `--regression-log` once the "
                      "regression log path is known.**")
    else:
        lines.append(f"- Source log: `{args.regression_log}`")
        lines.append(f"- MATCH: {regression['match']}")
        lines.append(f"- MISMATCH: {regression['mismatch']}")
        lines.append(f"- Total counted: {regression['total']}")
        if regression['total'] < 500:
            lines.append("")
            lines.append(f"> Regression appears incomplete ({regression['total']}/500 "
                          f"counted so far). Do not cite this as a final result.")
    lines.append("")

    os.makedirs(os.path.dirname(args.out) or ".", exist_ok=True)
    with open(args.out, "w") as f:
        f.write("\n".join(lines) + "\n")

    print(f"Wrote {args.out}", file=sys.stderr)
    if not (lvs_ok and drc_ok and antenna_ok):
        print("Exiting nonzero: at least one cross-check is FLAGGED. "
              "See the manifest's 'Cross-check status' section.", file=sys.stderr)
        sys.exit(1)


if __name__ == "__main__":
    main()
