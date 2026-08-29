#!/usr/bin/env python3
"""
forensics/run_ledger.py

One CSV row per OpenLane 2 run directory: geometry, cells, timing (worst across
corners, with the corner named), DRC/LVS, wirelength, and why it stopped.

Termination is derived from the presence/absence of state_out.json in the
numbered step directories, NOT from error.log. Rationale: Step.start() writes
state_in.json before run() and state_out.json after, so a step that raised --
including a DeferredStepError from a Checker -- leaves a directory with no
state_out.json. error.log is only reported as corroboration, never used to
decide the failing step.

stop_kind taxonomy
  completed              every started step dir has state_out.json
  hard_stop              highest-index step dir has no state_out.json;
                         the run died in that step
  deferred_only          gaps exist at earlier indices but the highest-index
                         step completed; deferred checker errors, flow ran on
  deferred_then_hard     both of the above
  no_steps               no numbered step dirs at all (config resolution died)

Runs without openlane importable still work; step ids degrade to directory
slugs. Pass --no-openlane to force that.

Usage
  python3 forensics/run_ledger.py runs -o forensics/ledger.csv
  python3 forensics/run_ledger.py runs --dump-metric-names
  python3 forensics/run_ledger.py runs -o l.csv --extra-config PL_TARGET_DENSITY_PCT,RT_MAX_LAYER
"""

from __future__ import annotations

import argparse
import csv
import json
import os
import re
import sys
from decimal import Decimal, InvalidOperation
from typing import Any, Dict, List, Optional, Tuple

STEP_DIR_RE = re.compile(r"^(\d+)-(.+)$")
CORNER_SEP = "__corner:"
MISSING = object()


# --------------------------------------------------------------------------- #
# metric map. Each entry: (column, [candidate metric base names], aggregate)
# aggregate: "min" for slacks (worst = most negative), "max" for counts,
#            "first" for scalars that do not vary by corner.
# Run with --dump-metric-names to see the actual keys your build emits and
# extend these lists rather than guessing.
# --------------------------------------------------------------------------- #

METRIC_MAP: List[Tuple[str, List[str], str]] = [
    ("die_area_um2",        ["design__die__area"],                         "first"),
    ("core_area_um2",       ["design__core__area"],                        "first"),
    ("inst_area_um2",       ["design__instance__area"],                    "first"),
    ("utilization",         ["design__instance__utilization"],             "first"),
    ("inst_count",          ["design__instance__count"],                   "first"),
    ("unmapped_cells",      ["design__instance_unmapped__count"],          "max"),
    ("synth_check_errors",  ["design__synthesis_check_error__count"],      "max"),
    ("setup_ws_ns",         ["timing__setup__ws"],                         "min"),
    ("setup_wns_ns",        ["timing__setup__wns"],                        "min"),
    ("setup_tns_ns",        ["timing__setup__tns"],                        "min"),
    ("hold_ws_ns",          ["timing__hold__ws"],                          "min"),
    ("hold_wns_ns",         ["timing__hold__wns"],                         "min"),
    ("hold_tns_ns",         ["timing__hold__tns"],                         "min"),
    ("setup_vio",           ["timing__setup_vio__count"],                  "max"),
    ("hold_vio",            ["timing__hold_vio__count"],                   "max"),
    ("max_slew_vio",        ["design__max_slew_violation__count"],         "max"),
    ("max_cap_vio",         ["design__max_cap_violation__count"],          "max"),
    ("max_fanout_vio",      ["design__max_fanout_violation__count"],       "max"),
    ("tr_drc",              ["route__drc_errors", "route__drc_errors__iter"], "max"),
    ("magic_drc",           ["magic__drc_error__count"],                   "max"),
    ("klayout_drc",         ["klayout__drc_error__count"],                 "max"),
    ("illegal_overlaps",    ["magic__illegal_overlap__count"],             "max"),
    ("lvs_errors",          ["design__lvs_error__count",
                             "design__lvs_errors__count"],                 "max"),
    ("xor_diff",            ["design__xor_difference__count"],             "max"),
    ("disconnected_pins",   ["design__disconnected_pin__count"],           "max"),
    ("antenna_vio",         ["route__antenna_violation__count",
                             "antenna__violating__nets"],                  "max"),
    ("wirelength_total_um", ["route__wirelength__estimated",
                             "route__wirelength"],                         "max"),
    ("wirelength_max_um",   ["route__wirelength__max"],                    "max"),
    ("route_vias",          ["route__vias"],                               "max"),
    ("power_total_w",       ["power__total"],                              "max"),
    ("clock_skew_ns",       ["clock__skew__worst"],                        "max"),
]

TIMING_COLS = {
    "setup_ws_ns", "setup_wns_ns", "setup_tns_ns",
    "hold_ws_ns", "hold_wns_ns", "hold_tns_ns",
    "setup_vio", "hold_vio", "max_slew_vio", "max_cap_vio", "max_fanout_vio",
}

CONFIG_COLS = [
    ("design",            "DESIGN_NAME"),
    ("pdk",               "PDK"),
    ("scl",               "STD_CELL_LIBRARY"),
    ("clock_port",        "CLOCK_PORT"),
    ("clock_period_ns",   "CLOCK_PERIOD"),
    ("fp_sizing",         "FP_SIZING"),
    ("fp_core_util",      "FP_CORE_UTIL"),
    ("pl_target_density", "PL_TARGET_DENSITY_PCT"),
    ("die_area_cfg",      "DIE_AREA"),
    ("core_area_cfg",     "CORE_AREA"),
    ("max_layer",         "RT_MAX_LAYER"),
]


# --------------------------------------------------------------------------- #
# helpers
# --------------------------------------------------------------------------- #

def read_json(path: str):
    try:
        with open(path, "r", encoding="utf-8") as fh:
            return json.load(fh)
    except Exception:  # noqa: BLE001
        return None


def to_decimal(v) -> Optional[Decimal]:
    if v is None or v is MISSING or isinstance(v, bool):
        return None
    try:
        return Decimal(str(v))
    except (InvalidOperation, ValueError, TypeError):
        return None


def fmt(v) -> str:
    if v is None or v is MISSING:
        return ""
    if isinstance(v, Decimal):
        return format(v.normalize(), "f")
    return str(v)


def ol_slug_to_id_map(flow_name: str) -> Dict[str, str]:
    """slug -> canonical step id, via the flow's static Steps list."""
    try:
        from openlane.flows import Flow
    except Exception:  # noqa: BLE001
        return {}
    try:
        from openlane.common import slugify as _slugify
    except Exception:  # noqa: BLE001
        _slugify = None

    def slug(s: str) -> str:
        if _slugify is not None:
            try:
                return _slugify(s, dot_ok=False)
            except TypeError:
                return _slugify(s)
        out = re.sub(r"[^a-z0-9\-_]+", "-", s.lower().replace(".", "-"))
        return re.sub(r"-{2,}", "-", out).strip("-")

    try:
        fcls = Flow.factory.get(flow_name)
    except Exception:  # noqa: BLE001
        return {}
    if fcls is None:
        return {}
    steps = getattr(fcls, "Steps", None) or []
    m = {}
    for s in steps:
        sid = getattr(s, "id", None)
        if sid:
            m[slug(sid)] = sid
    return m


# --------------------------------------------------------------------------- #
# run scanning
# --------------------------------------------------------------------------- #

def is_run_dir(path: str) -> bool:
    return os.path.isdir(path) and (
        os.path.exists(os.path.join(path, "resolved.json"))
        or os.path.exists(os.path.join(path, "config.json"))
    )


def find_runs(root: str) -> List[str]:
    root = os.path.abspath(root)
    if is_run_dir(root):
        return [root]
    out = []
    for name in sorted(os.listdir(root)):
        p = os.path.join(root, name)
        if is_run_dir(p):
            out.append(p)
    return out


def step_dirs(run_dir: str) -> List[Tuple[int, str, str]]:
    out = []
    for name in os.listdir(run_dir):
        m = STEP_DIR_RE.match(name)
        if not m:
            continue
        full = os.path.join(run_dir, name)
        if os.path.isdir(full):
            out.append((int(m.group(1)), m.group(2), full))
    out.sort(key=lambda t: t[0])
    return out


def collect_metrics(run_dir: str) -> Tuple[Dict[str, Any], List[Tuple[int, str, str, bool]]]:
    """
    Walk step dirs in index order. Returns (merged_metrics, step_records)
    where step_records = [(index, slug, dirname, completed)].
    """
    merged: Dict[str, Any] = {}
    recs: List[Tuple[int, str, str, bool]] = []
    for idx, slug, full in step_dirs(run_dir):
        so = read_json(os.path.join(full, "state_out.json"))
        completed = so is not None
        if completed and isinstance(so, dict):
            m = so.get("metrics")
            if isinstance(m, dict):
                merged.update(m)
        recs.append((idx, slug, os.path.basename(full), completed))

    fin = read_json(os.path.join(run_dir, "final", "metrics.json"))
    if isinstance(fin, dict):
        merged.update(fin.get("metrics", fin))
    return merged, recs


def classify_stop(recs: List[Tuple[int, str, str, bool]]):
    """
    -> (stop_kind, stop_slug, stop_dir, deferred_slugs,
        last_completed_slug, n_started, n_completed)
    """
    if not recs:
        return ("no_steps", "", "", [], "", 0, 0)

    n_started = len(recs)
    n_completed = sum(1 for r in recs if r[3])
    gaps = [r for r in recs if not r[3]]
    last_idx = recs[-1][0]

    terminal = None
    for r in gaps:
        if r[0] == last_idx:
            terminal = r
            break

    deferred = [r[1] for r in gaps if terminal is None or r[0] != terminal[0]]
    last_completed = ""
    for r in recs:
        if r[3]:
            last_completed = r[1]

    if terminal is not None and deferred:
        kind = "deferred_then_hard"
    elif terminal is not None:
        kind = "hard_stop"
    elif deferred:
        kind = "deferred_only"
    else:
        kind = "completed"

    if terminal is not None:
        stop_slug, stop_dir = terminal[1], terminal[2]
    elif deferred:
        first = next(r for r in gaps)
        stop_slug, stop_dir = first[1], first[2]
    else:
        stop_slug, stop_dir = "", ""

    return (kind, stop_slug, stop_dir, deferred,
            last_completed, n_started, n_completed)


def aggregate_metric(metrics: Dict[str, Any], bases: List[str], how: str):
    """
    -> (value, corner_or_key, all_keys_matched)
    Handles bare keys, __corner:<name> suffixes and __iter:<n> suffixes.
    """
    hits: List[Tuple[str, Any]] = []
    for base in bases:
        if base in metrics:
            hits.append((base, metrics[base]))
        for k, v in metrics.items():
            if k.startswith(base + CORNER_SEP) or k.startswith(base + "__iter:"):
                hits.append((k, v))
    if not hits:
        return (MISSING, "", [])

    keys = [k for k, _ in hits]

    bare = [(k, v) for k, v in hits if k in bases]
    if how == "first" and bare:
        return (to_decimal(bare[0][1]) if to_decimal(bare[0][1]) is not None
                else bare[0][1], bare[0][0], keys)

    numeric = [(k, to_decimal(v)) for k, v in hits]
    numeric = [(k, d) for k, d in numeric if d is not None]
    if not numeric:
        return (hits[0][1], hits[0][0], keys)

    if how == "min":
        k, d = min(numeric, key=lambda t: t[1])
    else:
        k, d = max(numeric, key=lambda t: t[1])

    corner = k.split(CORNER_SEP, 1)[1] if CORNER_SEP in k else ""
    return (d, corner or k, keys)


def log_summary(run_dir: str) -> Tuple[str, str, str]:
    """-> (present_logs, error_log_bytes, error_log_tail)"""
    present, size, tail = [], "", ""
    for name in sorted(os.listdir(run_dir)):
        if name.endswith(".log") and os.path.isfile(os.path.join(run_dir, name)):
            present.append(name)
    ep = os.path.join(run_dir, "error.log")
    if os.path.isfile(ep):
        try:
            size = str(os.path.getsize(ep))
            with open(ep, "r", encoding="utf-8", errors="replace") as fh:
                lines = [ln.strip() for ln in fh if ln.strip()]
            tail = " | ".join(lines[-3:])[:400]
        except OSError:
            pass
    return (";".join(present), size, tail)


def wall_seconds(run_dir: str, recs) -> str:
    """Approximate wall time from mtimes. Not authoritative."""
    times = []
    for cand in ("resolved.json", "config.json"):
        p = os.path.join(run_dir, cand)
        if os.path.exists(p):
            times.append(os.path.getmtime(p))
    latest = None
    for _idx, _slug, dirname, _c in recs:
        d = os.path.join(run_dir, dirname)
        for f in ("state_out.json", "state_in.json"):
            p = os.path.join(d, f)
            if os.path.exists(p):
                t = os.path.getmtime(p)
                latest = t if latest is None else max(latest, t)
    if not times or latest is None:
        return ""
    return "%.0f" % max(0.0, latest - min(times))


# --------------------------------------------------------------------------- #
# row build
# --------------------------------------------------------------------------- #

def build_header(extra_config: List[str]) -> List[str]:
    cols = ["run", "run_path", "openlane_version", "flow"]
    cols += [c for c, _ in CONFIG_COLS]
    cols += list(extra_config)
    for col, _bases, how in METRIC_MAP:
        cols.append(col)
        if col in TIMING_COLS:
            cols.append(col + "_corner")
    cols += [
        "status", "stop_kind", "stop_step", "stop_step_dir",
        "deferred_gap_steps", "last_completed_step",
        "steps_started", "steps_completed", "final_dir",
        "wall_s_approx", "logs_present", "error_log_bytes", "error_log_tail",
        "metrics_missing",
    ]
    return cols


def build_row(run_dir: str, extra_config: List[str], use_openlane: bool,
              slug_cache: Dict[str, Dict[str, str]]) -> Dict[str, str]:
    cfg = read_json(os.path.join(run_dir, "resolved.json")) or \
          read_json(os.path.join(run_dir, "config.json")) or {}
    meta = cfg.get("meta") or {}
    flow_name = meta.get("flow") or "Classic"

    metrics, recs = collect_metrics(run_dir)
    (stop_kind, stop_slug, stop_dir, deferred,
     last_completed, n_started, n_completed) = classify_stop(recs)

    slug_map: Dict[str, str] = {}
    if use_openlane:
        if flow_name not in slug_cache:
            slug_cache[flow_name] = ol_slug_to_id_map(flow_name)
        slug_map = slug_cache[flow_name]

    def name_of(slug: str) -> str:
        return slug_map.get(slug, slug)

    row: Dict[str, str] = {
        "run": os.path.basename(run_dir),
        "run_path": run_dir,
        "openlane_version": str(meta.get("openlane_version") or ""),
        "flow": flow_name,
    }
    for col, key in CONFIG_COLS:
        row[col] = fmt(cfg.get(key))
    for key in extra_config:
        row[key] = fmt(cfg.get(key))

    missing: List[str] = []
    for col, bases, how in METRIC_MAP:
        val, corner, _keys = aggregate_metric(metrics, bases, how)
        if val is MISSING:
            missing.append(bases[0])
            row[col] = ""
            if col in TIMING_COLS:
                row[col + "_corner"] = ""
            continue
        row[col] = fmt(val)
        if col in TIMING_COLS:
            row[col + "_corner"] = corner

    final_dir = os.path.isdir(os.path.join(run_dir, "final"))
    logs, elog_size, elog_tail = log_summary(run_dir)

    if stop_kind == "completed" and final_dir:
        status = "PASS"
    elif stop_kind == "completed":
        status = "COMPLETE_NO_FINAL"
    elif stop_kind == "deferred_only":
        status = "FAIL_DEFERRED"
    else:
        status = "FAIL_HARD"

    row.update({
        "status": status,
        "stop_kind": stop_kind,
        "stop_step": name_of(stop_slug) if stop_slug else "",
        "stop_step_dir": stop_dir,
        "deferred_gap_steps": ";".join(name_of(s) for s in deferred),
        "last_completed_step": name_of(last_completed) if last_completed else "",
        "steps_started": str(n_started),
        "steps_completed": str(n_completed),
        "final_dir": "yes" if final_dir else "no",
        "wall_s_approx": wall_seconds(run_dir, recs),
        "logs_present": logs,
        "error_log_bytes": elog_size,
        "error_log_tail": elog_tail,
        "metrics_missing": ";".join(missing),
    })
    return row


def main() -> int:
    ap = argparse.ArgumentParser(
        description="One CSV row per OpenLane 2 run directory.")
    ap.add_argument("root", help="runs/ directory, or a single run directory")
    ap.add_argument("-o", "--out", default=None, help="CSV output path")
    ap.add_argument("--extra-config", default="",
                    help="Comma-separated extra resolved.json keys to add as columns")
    ap.add_argument("--no-openlane", action="store_true",
                    help="Do not import openlane; step ids stay as dir slugs")
    ap.add_argument("--dump-metric-names", action="store_true",
                    help="Print the union of metric keys across all runs and exit")
    args = ap.parse_args()

    runs = find_runs(args.root)
    if not runs:
        sys.exit("FATAL: no run directories (containing resolved.json) under %s"
                 % args.root)

    if args.dump_metric_names:
        union: Dict[str, int] = {}
        for r in runs:
            m, _ = collect_metrics(r)
            for k in m:
                union[k] = union.get(k, 0) + 1
        for k in sorted(union):
            print("%4d/%d  %s" % (union[k], len(runs), k))
        return 0

    extra = [k.strip() for k in args.extra_config.split(",") if k.strip()]
    use_ol = not args.no_openlane
    slug_cache: Dict[str, Dict[str, str]] = {}

    header = build_header(extra)
    rows = [build_row(r, extra, use_ol, slug_cache) for r in runs]

    if args.out:
        os.makedirs(os.path.dirname(os.path.abspath(args.out)) or ".", exist_ok=True)
        with open(args.out, "w", newline="", encoding="utf-8") as fh:
            w = csv.DictWriter(fh, fieldnames=header, extrasaction="ignore")
            w.writeheader()
            for r in rows:
                w.writerow(r)
        print("wrote %s  (%d runs, %d columns)" % (args.out, len(rows), len(header)))
    else:
        w = csv.DictWriter(sys.stdout, fieldnames=header, extrasaction="ignore")
        w.writeheader()
        for r in rows:
            w.writerow(r)

    brief = [("run", 34), ("status", 18), ("stop_kind", 20), ("stop_step", 34),
             ("setup_ws_ns", 13), ("hold_ws_ns", 12), ("tr_drc", 8), ("lvs_errors", 11)]
    sys.stderr.write("\n" + "  ".join(c.ljust(w_) for c, w_ in brief) + "\n")
    for r in rows:
        sys.stderr.write("  ".join(str(r.get(c, ""))[:w_].ljust(w_) for c, w_ in brief) + "\n")

    miss = sorted({m for r in rows for m in r["metrics_missing"].split(";") if m})
    if miss:
        sys.stderr.write("\nmetrics never found in any run (fix METRIC_MAP): %s\n"
                         % ", ".join(miss))
        sys.stderr.write("run with --dump-metric-names to see the real keys.\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
