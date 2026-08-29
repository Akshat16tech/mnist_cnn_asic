#!/usr/bin/env python3
"""
forensics/checker_audit.py

Introspect every MetricChecker step registered in OpenLane 2, intersect it with
the step list of the flow that actually ran, resolve the config variable that
arms each checker, and emit a verdict against a run's resolved.json.

Verdicts
  GATES           Checker raises on ANY nonzero value of its metric.
                  (bool arming var == True, OR numeric threshold <= 0,
                   OR the checker declares no arming variable at all)
  GATES-NARROWLY  Numeric arming var resolved to a threshold > 0. The checker
                  only raises above that value; everything at or below passes.
  REPORTS-ONLY    Arming var resolved to None / False. Step executes, emits its
                  metric, and can never raise.
  NO-CHECKER      No such checker step in this flow's Steps list. Nothing gates
                  that metric in this run at all.

Extra columns that matter more than the verdict:
  reached     did the step actually execute in this run (dir + state_out.json)
  observed    the metric value found in the run's merged metrics
  would_fire  given observed value vs resolved threshold, did/would it raise

`would_fire == no` with `verdict == REPORTS-ONLY` means the run is clean because
the gate was disarmed, not because the design is clean. That distinction is the
whole point of this script.

Must run inside the OpenLane 2 environment (nix shell / venv) because it imports
the openlane package to introspect the step registry.

Usage
  python3 forensics/checker_audit.py runs/RUN_2026-08-20_11-04-33
  python3 forensics/checker_audit.py <run_dir> --csv audit.csv
  python3 forensics/checker_audit.py <run_dir> --flow Classic
  python3 forensics/checker_audit.py <run_dir> --all-registered
"""

from __future__ import annotations

import argparse
import csv
import json
import os
import re
import sys
import typing
from decimal import Decimal, InvalidOperation
from typing import Any, Dict, List, Optional, Tuple

MISSING = object()


# --------------------------------------------------------------------------- #
# openlane introspection
# --------------------------------------------------------------------------- #

def load_openlane():
    try:
        from openlane.steps import Step
        from openlane.flows import Flow
    except Exception as e:  # noqa: BLE001
        sys.exit(
            "FATAL: cannot import openlane (%s).\n"
            "Run this inside the OpenLane 2 environment "
            "(nix-shell / `source venv/bin/activate`)." % e
        )
    MetricChecker = None
    try:
        from openlane.steps.checker import MetricChecker as _MC
        MetricChecker = _MC
    except Exception:  # noqa: BLE001
        pass
    return Step, Flow, MetricChecker


def ol_slugify(s: str) -> str:
    """Reproduce the step-directory slug. Prefer openlane's own implementation."""
    try:
        from openlane.common import slugify as _slugify
        try:
            return _slugify(s, dot_ok=False)
        except TypeError:
            return _slugify(s)
    except Exception:  # noqa: BLE001
        pass
    out = s.lower().replace(".", "-")
    out = re.sub(r"[^a-z0-9\-_]+", "-", out)
    out = re.sub(r"-{2,}", "-", out)
    return out.strip("-")


def collect_checkers(Step, MetricChecker) -> Dict[str, Any]:
    """Every registered step that is a concrete metric checker."""
    found: Dict[str, Any] = {}
    try:
        ids = list(Step.factory.list())
    except Exception as e:  # noqa: BLE001
        sys.exit("FATAL: Step.factory.list() failed: %s" % e)

    for sid in sorted(ids):
        try:
            cls = Step.factory.get(sid)
        except Exception:  # noqa: BLE001
            continue
        if cls is None:
            continue

        is_checker = False
        if MetricChecker is not None:
            try:
                is_checker = issubclass(cls, MetricChecker) and cls is not MetricChecker
            except TypeError:
                is_checker = False
        if not is_checker:
            is_checker = sid.startswith("Checker.")
        if not is_checker:
            continue

        mn = getattr(cls, "metric_name", None)
        if mn is None or mn is NotImplemented or not isinstance(mn, str):
            continue  # abstract intermediate class
        found[sid] = cls
    return found


def flow_step_ids(Flow, flow_name: str) -> Optional[List[str]]:
    try:
        fcls = Flow.factory.get(flow_name)
    except Exception:  # noqa: BLE001
        fcls = None
    if fcls is None:
        return None
    steps = getattr(fcls, "Steps", None)
    if not steps:
        return None
    out = []
    for s in steps:
        sid = getattr(s, "id", None)
        if sid:
            out.append(sid)
    return out


def arming_variable(cls):
    """The config Variable that arms this checker, or None if unconditional."""
    cvs = list(getattr(cls, "config_vars", []) or [])
    if not cvs:
        return None
    if len(cvs) == 1:
        return cvs[0]
    for v in cvs:
        n = str(getattr(v, "name", "")).upper()
        if n.startswith("ERROR_ON") or n.startswith("QUIT_ON") or n.endswith("_THRESHOLD"):
            return v
    return cvs[0]


# --------------------------------------------------------------------------- #
# type classification
# --------------------------------------------------------------------------- #

def unwrap_optional(t) -> Tuple[Any, bool]:
    origin = typing.get_origin(t)
    is_union = False
    if origin is typing.Union:
        is_union = True
    else:
        try:
            import types as _types
            if hasattr(_types, "UnionType") and origin is _types.UnionType:
                is_union = True
        except Exception:  # noqa: BLE001
            pass
    if not is_union:
        return t, False
    args = [a for a in typing.get_args(t) if a is not type(None)]  # noqa: E721
    if len(args) == 1:
        return args[0], True
    return t, True


def classify_type(t) -> str:
    if isinstance(t, str):
        low = t.lower()
        if "bool" in low:
            return "bool"
        if "int" in low or "decimal" in low or "float" in low:
            return "numeric"
        return "other"
    base, _ = unwrap_optional(t)
    if base is bool:
        return "bool"
    if base in (int, float, Decimal):
        return "numeric"
    return "other"


def to_decimal(v) -> Optional[Decimal]:
    if v is None or v is MISSING:
        return None
    if isinstance(v, bool):
        return Decimal(1) if v else Decimal(0)
    try:
        return Decimal(str(v))
    except (InvalidOperation, ValueError, TypeError):
        return None


# --------------------------------------------------------------------------- #
# run directory readers
# --------------------------------------------------------------------------- #

STEP_DIR_RE = re.compile(r"^(\d+)-(.+)$")


def read_json(path: str):
    try:
        with open(path, "r", encoding="utf-8") as fh:
            return json.load(fh)
    except Exception:  # noqa: BLE001
        return None


def load_resolved(run_dir: str) -> Dict[str, Any]:
    for cand in ("resolved.json", "config.json"):
        p = os.path.join(run_dir, cand)
        d = read_json(p)
        if isinstance(d, dict):
            d.setdefault("__source_file__", cand)
            return d
    sys.exit("FATAL: no resolved.json or config.json in %s" % run_dir)


def step_dirs(run_dir: str) -> List[Tuple[int, str, str]]:
    """[(index, slug, abspath)] sorted by index."""
    out = []
    try:
        entries = os.listdir(run_dir)
    except OSError as e:
        sys.exit("FATAL: cannot list %s: %s" % (run_dir, e))
    for name in entries:
        m = STEP_DIR_RE.match(name)
        if not m:
            continue
        full = os.path.join(run_dir, name)
        if not os.path.isdir(full):
            continue
        out.append((int(m.group(1)), m.group(2), full))
    out.sort(key=lambda t: t[0])
    return out


def merged_metrics(run_dir: str) -> Dict[str, Any]:
    """Union of metrics from every state_out.json, applied in step order."""
    merged: Dict[str, Any] = {}
    for _idx, _slug, full in step_dirs(run_dir):
        so = read_json(os.path.join(full, "state_out.json"))
        if not isinstance(so, dict):
            continue
        m = so.get("metrics")
        if isinstance(m, dict):
            merged.update(m)
    fin = read_json(os.path.join(run_dir, "final", "metrics.json"))
    if isinstance(fin, dict):
        merged.update(fin.get("metrics", fin))
    return merged


def execution_state(run_dir: str) -> Dict[str, Dict[str, Any]]:
    """slug -> {index, dir, started, completed}"""
    res: Dict[str, Dict[str, Any]] = {}
    for idx, slug, full in step_dirs(run_dir):
        res[slug] = {
            "index": idx,
            "dir": os.path.basename(full),
            "started": True,
            "completed": os.path.exists(os.path.join(full, "state_out.json")),
        }
    return res


def metric_lookup(metrics: Dict[str, Any], name: str):
    """Exact hit, else worst across __corner: / __iter: suffixed variants."""
    if name in metrics:
        return metrics[name], name
    variants = [(k, v) for k, v in metrics.items() if k.startswith(name + "__")]
    if not variants:
        return MISSING, ""
    best_k, best_v, best_d = "", MISSING, None
    for k, v in variants:
        d = to_decimal(v)
        if d is None:
            continue
        if best_d is None or d > best_d:
            best_k, best_v, best_d = k, v, d
    if best_v is MISSING:
        return variants[0][1], variants[0][0]
    return best_v, best_k


# --------------------------------------------------------------------------- #
# verdict
# --------------------------------------------------------------------------- #

def compute_verdict(cls, var, in_flow: bool, resolved: Dict[str, Any]):
    """-> (verdict, threshold_or_None, var_name, resolved_repr, value_source, note)"""
    if not in_flow:
        return ("NO-CHECKER", None,
                getattr(var, "name", "") if var else "",
                "", "n/a", "step not in flow Steps list")

    if var is None:
        return ("GATES", Decimal(0), "", "", "hardcoded",
                "no config_vars; unconditional")

    vname = str(getattr(var, "name", ""))
    vtype = getattr(var, "type", None)
    kind = classify_type(vtype)

    raw = resolved.get(vname, MISSING)
    if raw is MISSING:
        raw = getattr(var, "default", None)
        source = "variable default (ABSENT from resolved.json)"
    else:
        source = "resolved.json"
    rep = "null" if raw is None else repr(raw)

    if kind == "bool":
        truthy = bool(raw) if raw is not None else False
        if truthy:
            return ("GATES", Decimal(0), vname, rep, source, "bool arming var")
        return ("REPORTS-ONLY", None, vname, rep, source, "bool arming var false/null")

    if kind == "numeric":
        if raw is None:
            return ("REPORTS-ONLY", None, vname, rep, source,
                    "threshold null -> check skipped")
        d = to_decimal(raw)
        if d is None:
            return ("REPORTS-ONLY", None, vname, rep, source,
                    "threshold unparseable")
        if d <= 0:
            return ("GATES", d, vname, rep, source, "threshold <= 0")
        return ("GATES-NARROWLY", d, vname, rep, source,
                "fires only above %s" % d)

    return ("REPORTS-ONLY", None, vname, rep, source,
            "unrecognised arming var type %r" % (vtype,))


def compute_would_fire(verdict, threshold, observed):
    if verdict == "NO-CHECKER":
        return "n/a"
    if verdict == "REPORTS-ONLY":
        return "no (disarmed)"
    if observed is MISSING:
        return "unknown (metric absent)"
    d = to_decimal(observed)
    if d is None:
        return "unknown (unparseable)"
    if threshold is None:
        threshold = Decimal(0)
    return "YES" if d > threshold else "no"


# --------------------------------------------------------------------------- #
# output
# --------------------------------------------------------------------------- #

COLUMNS = [
    "step_id", "verdict", "would_fire", "reached", "deferred",
    "arming_var", "resolved_value", "threshold", "value_source",
    "metric_name", "metric_key_used", "observed", "note",
]


def print_table(rows: List[Dict[str, Any]]) -> None:
    widths = {c: len(c) for c in COLUMNS}
    for r in rows:
        for c in COLUMNS:
            widths[c] = max(widths[c], len(str(r.get(c, ""))))
    line = "  ".join(c.ljust(widths[c]) for c in COLUMNS)
    print(line)
    print("  ".join("-" * widths[c] for c in COLUMNS))
    for r in rows:
        print("  ".join(str(r.get(c, "")).ljust(widths[c]) for c in COLUMNS))


def main() -> int:
    ap = argparse.ArgumentParser(description="Audit OpenLane 2 metric checkers against a run.")
    ap.add_argument("run_dir")
    ap.add_argument("--flow", default=None,
                    help="Flow name. Default: meta.flow from resolved.json, else Classic.")
    ap.add_argument("--all-registered", action="store_true",
                    help="Include checkers not in the flow (they report NO-CHECKER).")
    ap.add_argument("--csv", default=None)
    ap.add_argument("--only-gaps", action="store_true",
                    help="Show only rows that are not GATES.")
    args = ap.parse_args()

    run_dir = os.path.abspath(args.run_dir)
    if not os.path.isdir(run_dir):
        sys.exit("FATAL: %s is not a directory" % run_dir)

    Step, Flow, MetricChecker = load_openlane()
    resolved = load_resolved(run_dir)
    meta = resolved.get("meta") or {}
    flow_name = args.flow or meta.get("flow") or "Classic"

    fsteps = flow_step_ids(Flow, flow_name)
    if fsteps is None:
        print("WARNING: flow %r has no static Steps list; treating every "
              "registered checker as in-flow." % flow_name, file=sys.stderr)
        fsteps = []
        in_flow_known = False
    else:
        in_flow_known = True
    flow_set = set(fsteps)

    checkers = collect_checkers(Step, MetricChecker)
    if not checkers:
        sys.exit("FATAL: no MetricChecker subclasses found in Step.factory.")

    metrics = merged_metrics(run_dir)
    exec_state = execution_state(run_dir)

    rows: List[Dict[str, Any]] = []
    for sid, cls in checkers.items():
        in_flow = (sid in flow_set) if in_flow_known else True
        if not in_flow and not args.all_registered:
            continue

        var = arming_variable(cls)
        verdict, threshold, vname, rep, source, note = compute_verdict(
            cls, var, in_flow, resolved
        )

        mname = getattr(cls, "metric_name", "")
        observed, key_used = metric_lookup(metrics, mname)

        slug = ol_slugify(sid)
        st = exec_state.get(slug)
        if st is None:
            reached = "no"
        elif st["completed"]:
            reached = "yes"
        else:
            reached = "started-no-output"

        rows.append({
            "step_id": sid,
            "verdict": verdict,
            "would_fire": compute_would_fire(verdict, threshold, observed),
            "reached": reached,
            "deferred": str(bool(getattr(cls, "deferred", False))).lower(),
            "arming_var": vname or "-",
            "resolved_value": rep or "-",
            "threshold": "-" if threshold is None else str(threshold),
            "value_source": source,
            "metric_name": mname,
            "metric_key_used": key_used or "-",
            "observed": "-" if observed is MISSING else str(observed),
            "note": note,
        })

    order = {"GATES": 0, "GATES-NARROWLY": 1, "REPORTS-ONLY": 2, "NO-CHECKER": 3}
    rows.sort(key=lambda r: (order.get(r["verdict"], 9), r["step_id"]))
    if args.only_gaps:
        rows = [r for r in rows if r["verdict"] != "GATES"]

    print("run        : %s" % run_dir)
    print("config     : %s" % resolved.get("__source_file__", "?"))
    print("flow       : %s%s" % (flow_name, "" if in_flow_known else "  (no static Steps list)"))
    print("openlane   : %s" % (meta.get("openlane_version") or "unknown"))
    print("design     : %s" % (resolved.get("DESIGN_NAME") or "?"))
    print("checkers   : %d registered, %d shown" % (len(checkers), len(rows)))
    print("metrics    : %d keys merged from state_out.json chain" % len(metrics))
    print()
    print_table(rows)

    counts: Dict[str, int] = {}
    for r in rows:
        counts[r["verdict"]] = counts.get(r["verdict"], 0) + 1
    print()
    print("verdict counts: " + ", ".join("%s=%d" % (k, counts[k]) for k in sorted(counts)))
    fired = [r["step_id"] for r in rows if r["would_fire"] == "YES"]
    if fired:
        print("would_fire=YES: " + ", ".join(fired))
    silent = [r["step_id"] for r in rows
              if r["verdict"] in ("REPORTS-ONLY", "NO-CHECKER") and r["observed"] not in ("-", "0", "0.0")]
    if silent:
        print("NONZERO METRIC BEHIND A DISARMED/ABSENT GATE: " + ", ".join(silent))

    if args.csv:
        os.makedirs(os.path.dirname(os.path.abspath(args.csv)) or ".", exist_ok=True)
        with open(args.csv, "w", newline="", encoding="utf-8") as fh:
            w = csv.DictWriter(fh, fieldnames=COLUMNS)
            w.writeheader()
            w.writerows(rows)
        print("\nwrote %s" % args.csv)

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
