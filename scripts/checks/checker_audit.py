#!/usr/bin/env python3
"""
scripts/checks/checker_audit.py

Introspect every MetricChecker step registered in OpenLane 2, resolve the
threshold each one actually uses, and emit a verdict against a run's
resolved.json plus the metrics on disk.

WHY v2 EXISTS
-------------
v1 inferred thresholds from the type of a checker's single config_var. That was
wrong twice, and the tool caught both:

  1. Checker.WireLength declares config_vars = [ERROR_ON_LONG_WIRE] (bool) but
     OVERRIDES get_threshold() to return the PDK variable WIRE_LENGTH_THRESHOLD,
     which is not in config_vars at all. v1 assumed bool -> threshold 0 and
     reported would_fire=YES on a run that legitimately passed.

  2. The timing checkers declare config_vars = [TIMING_VIOLATION_CORNERS], a
     List[str] of corner globs. v1 did not recognise the type and fell through
     to REPORTS-ONLY -- a default that looks like a measurement and is not.

v2 does not infer. It calls MetricChecker.get_threshold() through a config shim
backed by the run's own resolved.json, and reports UNKNOWN when that fails.
A forensics tool that silently defaults to "disarmed" is the exact failure class
it exists to detect.

SOURCE FACTS THIS RELIES ON (openlane/steps/checker.py, 2.3.10)
---------------------------------------------------------------
  line  99  MetricChecker.get_threshold(self) -> Optional[Decimal]
  line 106  threshold = self.get_threshold()
  line 108  if threshold is None:              -> check is skipped
  line 113  metric_value = state_in.metrics.get(self.metric_name)
  line 115  if metric_value > threshold:       -> STRICTLY greater
  line  79  deferred: ClassVar[bool] = True    -> default is deferred
  line 271  WireLength.get_threshold reads config["WIRE_LENGTH_THRESHOLD"]

  NOTE: the generated docstring at line 92 says ">=" while the code at line 115
  says ">". They disagree. This script follows the CODE.

VERDICTS
--------
  GATES                threshold resolved <= 0, no corner scoping. Any value
                       above it fires. (threshold 0 + strict > means >= 1.)
  GATES-NARROWLY       threshold resolved > 0. Fires only above that value.
  GATES-CORNER-SCOPED  armed, but a List[str] corner glob restricts which
                       corners are counted. See masked / worst_out_scope.
  REPORTS-ONLY         get_threshold() returned None. Check is skipped
                       (checker.py line 108). This is a real disarm.
  NO-CHECKER           step is not in this flow's Steps list.
  UNKNOWN              threshold could not be resolved. NOT a claim that the
                       checker is disarmed. See the note column.

KEY COLUMNS
-----------
  masked      YES  the worst OUT-OF-SCOPE corner exceeds the threshold while
                   the worst IN-SCOPE corner does not. The run passed because
                   the violating corner was excluded by the glob, not because
                   the design is clean. This is the column to read.
  would_fire  computed from the scoped value when a glob applies, else from
                   the bare metric.

Requires the OpenLane 2 environment (it imports openlane).

Usage
  python3 scripts/checks/checker_audit.py <run_dir>
  python3 scripts/checks/checker_audit.py <run_dir> --wide
  python3 scripts/checks/checker_audit.py <run_dir> --csv audit.csv
  python3 scripts/checks/checker_audit.py <run_dir> --only-gaps
  python3 scripts/checks/checker_audit.py <run_dir> --source Checker.HoldViolations
"""

from __future__ import annotations

import argparse
import csv
import fnmatch
import inspect
import json
import os
import re
import sys
import typing
from collections.abc import Mapping
from decimal import Decimal, InvalidOperation
from typing import Any, Dict, List, Optional, Tuple

MISSING = object()
CORNER_SEP = "__corner:"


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
            "Run this inside the OpenLane 2 environment." % e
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
    """-> bool | numeric | strlist | other"""
    if isinstance(t, str):
        low = t.lower()
        if "bool" in low:
            return "bool"
        if "list" in low and "str" in low:
            return "strlist"
        if "int" in low or "decimal" in low or "float" in low:
            return "numeric"
        return "other"
    base, _ = unwrap_optional(t)
    if base is bool:
        return "bool"
    if base in (int, float, Decimal):
        return "numeric"
    origin = typing.get_origin(base)
    if origin in (list, set, tuple):
        args = typing.get_args(base)
        if args and args[0] is str:
            return "strlist"
        return "other"
    if base is list:
        return "strlist"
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


def classify_vars(cls) -> Dict[str, Any]:
    """
    Split a checker's config_vars by role instead of collapsing to one.
      arming  : bool ERROR_ON_* / QUIT_ON_*
      scope   : List[str] corner globs
      thresh  : numeric *_THRESHOLD
      other   : everything else
    """
    roles: Dict[str, Any] = {"arming": None, "scope": None, "thresh": None, "other": []}
    for v in list(getattr(cls, "config_vars", []) or []):
        name = str(getattr(v, "name", ""))
        kind = classify_type(getattr(v, "type", None))
        up = name.upper()
        if kind == "bool" and (up.startswith("ERROR_ON") or up.startswith("QUIT_ON")):
            roles["arming"] = roles["arming"] or v
        elif kind == "strlist":
            roles["scope"] = roles["scope"] or v
        elif kind == "numeric" and up.endswith("THRESHOLD"):
            roles["thresh"] = roles["thresh"] or v
        elif kind == "bool" and roles["arming"] is None:
            roles["arming"] = v
        else:
            roles["other"].append(v)
    return roles


def source_config_keys(cls) -> List[str]:
    """Every self.config["KEY"] literal in this class's own source."""
    try:
        src = inspect.getsource(cls)
    except Exception:  # noqa: BLE001
        return []
    keys = re.findall(r'self\.config\[\s*["\']([A-Z0-9_]+)["\']\s*\]', src)
    seen, out = set(), []
    for k in keys:
        if k not in seen:
            seen.add(k)
            out.append(k)
    return out


# --------------------------------------------------------------------------- #
# config shim: call the checker's own get_threshold()
# --------------------------------------------------------------------------- #

class ResolvedConfig(Mapping):
    """
    Duck-types openlane's Config for the narrow purpose of calling
    MetricChecker.get_threshold(). Numeric scalars are handed back as Decimal
    because WireLength.get_threshold asserts isinstance(threshold, Decimal).
    """

    def __init__(self, d: Dict[str, Any]):
        self._d = dict(d)

    @staticmethod
    def _coerce(v):
        if v is None or isinstance(v, bool):
            return v
        if isinstance(v, (int, float)):
            return Decimal(str(v))
        if isinstance(v, str):
            s = v.strip()
            if re.fullmatch(r"[-+]?(\d+\.?\d*|\.\d+)([eE][-+]?\d+)?", s):
                try:
                    return Decimal(s)
                except InvalidOperation:
                    return v
            return v
        return v

    def __getitem__(self, k):
        if k not in self._d:
            raise KeyError(k)
        return self._coerce(self._d[k])

    def get(self, k, default=None):
        if k not in self._d:
            return default
        return self._coerce(self._d[k])

    def __iter__(self):
        return iter(self._d)

    def __len__(self):
        return len(self._d)

    def __contains__(self, k):
        return k in self._d


def resolve_threshold(cls, resolved: Dict[str, Any]):
    """
    Call the checker's real get_threshold() with a shimmed config.

    -> (status, threshold, detail)
       status: "ok"      threshold is a Decimal or None, authoritative
               "failed"  could not call it; threshold meaningless
    """
    cfg = ResolvedConfig(resolved)
    try:
        Shim = type("Shim_%s" % cls.__name__, (cls,), {"config": cfg})
    except Exception as e:  # noqa: BLE001
        return ("failed", None, "cannot subclass: %s" % e)

    try:
        inst = object.__new__(Shim)
    except Exception as e:  # noqa: BLE001
        return ("failed", None, "cannot allocate: %s" % e)

    try:
        t = Shim.get_threshold(inst)
    except KeyError as e:
        return ("failed", None, "get_threshold needs config key %s (absent)" % e)
    except Exception as e:  # noqa: BLE001
        return ("failed", None, "get_threshold raised %s: %s" % (type(e).__name__, e))

    if t is None:
        return ("ok", None, "get_threshold() returned None -> check skipped")
    d = to_decimal(t)
    if d is None:
        return ("failed", None, "get_threshold returned non-numeric %r" % (t,))
    return ("ok", d, "get_threshold() via config shim")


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
    res: Dict[str, Dict[str, Any]] = {}
    for idx, slug, full in step_dirs(run_dir):
        res[slug] = {
            "index": idx,
            "dir": os.path.basename(full),
            "completed": os.path.exists(os.path.join(full, "state_out.json")),
        }
    return res


def metric_lookup(metrics: Dict[str, Any], name: str):
    """The bare metric, which is what MetricChecker.check() reads (line 113)."""
    if name in metrics:
        return metrics[name], name
    return MISSING, ""


def corner_variants(metrics: Dict[str, Any], name: str) -> List[Tuple[str, Optional[Decimal]]]:
    """[(corner_name, value)] for every __corner: variant of this metric."""
    out = []
    pre = name + CORNER_SEP
    for k, v in metrics.items():
        if k.startswith(pre):
            out.append((k[len(pre):], to_decimal(v)))
    out.sort(key=lambda t: t[0])
    return out


def glob_split(variants: List[Tuple[str, Optional[Decimal]]], globs: List[str]):
    """
    Split per-corner values by glob match.
    -> (inside, outside) as lists of (corner, value)
    """
    inside, outside = [], []
    for corner, val in variants:
        hit = any(fnmatch.fnmatchcase(corner, g) for g in globs) if globs else True
        (inside if hit else outside).append((corner, val))
    return inside, outside


def worst_of(pairs: List[Tuple[str, Optional[Decimal]]]):
    """
    Worst = maximum. Every MetricChecker compares `metric_value > threshold`
    (checker.py line 115), so larger is always worse regardless of metric.
    """
    numeric = [(c, v) for c, v in pairs if v is not None]
    if not numeric:
        return ("", None)
    c, v = max(numeric, key=lambda t: t[1])
    return (c, v)


# --------------------------------------------------------------------------- #
# row construction
# --------------------------------------------------------------------------- #

def compute_row(sid, cls, in_flow, resolved, metrics, exec_state) -> Dict[str, Any]:
    roles = classify_vars(cls)
    mname = getattr(cls, "metric_name", "")

    arming = roles["arming"]
    scope = roles["scope"]

    arming_name = str(getattr(arming, "name", "")) if arming else ""
    scope_name = str(getattr(scope, "name", "")) if scope else ""

    def resolved_repr(vname, var):
        if not vname:
            return "-", ""
        if vname in resolved:
            return repr(resolved[vname]), "resolved.json"
        return (repr(getattr(var, "default", None)),
                "variable default (ABSENT from resolved.json)")

    arming_val, arming_src = resolved_repr(arming_name, arming)
    scope_val, scope_src = resolved_repr(scope_name, scope)

    # Corner scoping. checker.py TimingViolations.get_corner_wildcards():
    #     self.config.get(<PER_CHECKER>) or self.config.get(TIMING_VIOLATION_CORNERS)
    # The per-checker name comes from get_corner_variable() (line 474), which
    # rewrites TIMING_VIOLATION_CORNERS -> <TYPE>_VIOLATION_CORNERS. Guessing
    # which List[str] in config_vars is the right one picks the wrong variable:
    # MAX_SLEW_VIOLATION_CORNERS = [''] does NOT fall through to ['*tt*'],
    # because [''] is truthy. [''] is documented (line 447) as the wildcard
    # matching NO corners -- the gate is off at every corner, not narrowed.
    globs: List[str] = []
    glob_var = ""
    glob_note = ""

    def _as_globs(raw):
        if isinstance(raw, str):
            return [raw]
        if isinstance(raw, (list, tuple)):
            return [str(x) for x in raw]
        return None

    per_name = ""
    getcv = getattr(cls, "get_corner_variable", None)
    if getcv is not None:
        try:
            per_name = str(getattr(getcv(), "name", ""))
        except Exception:  # noqa: BLE001
            per_name = ""

    base_name = str(getattr(cls, "base_corner_var_name", "") or "")

    for cand in [n for n in (per_name, base_name, scope_name) if n]:
        if cand not in resolved:
            continue
        g = _as_globs(resolved[cand])
        if g:                      # truthy list stops the fallback chain
            globs, glob_var = g, cand
            break

    if globs and all(x == "" for x in globs):
        glob_note = "%s=[''] matches NO corners (checker.py:447) -> gate off everywhere" % glob_var
    elif glob_var:
        glob_note = "wildcards from %s" % glob_var

    tstat, threshold, tdetail = resolve_threshold(cls, resolved)

    observed, key_used = metric_lookup(metrics, mname)
    variants = corner_variants(metrics, mname)
    inside, outside = glob_split(variants, globs)
    c_in, v_in = worst_of(inside)
    c_out, v_out = worst_of(outside)

    # A bool ERROR_ON_* var resolved False disarms the checker regardless of
    # what get_threshold() returns. checker.py's base get_threshold() yields 0
    # for these, so consulting the threshold alone reports GATES on a disarmed
    # checker. v1 had the mirror-image bug: it defaulted unrecognised types to
    # REPORTS-ONLY. Both are the tool asserting what it did not measure.
    arming_off = False
    if arming is not None:
        raw_arm = resolved.get(arming_name, getattr(arming, "default", None))
        arming_off = (raw_arm is None) or (raw_arm is False)

    if not in_flow:
        verdict, note = "NO-CHECKER", "step not in flow Steps list"
    elif tstat == "failed":
        verdict, note = "UNKNOWN", tdetail
    elif arming_off:
        verdict, note = ("REPORTS-ONLY",
                         "%s resolved %r -> checker disarmed" % (arming_name, raw_arm))
    elif threshold is None:
        verdict, note = "REPORTS-ONLY", tdetail
    elif globs and all(x == "" for x in globs):
        verdict, note = "REPORTS-ONLY", glob_note
    elif globs and variants:
        verdict = "GATES-CORNER-SCOPED"
        note = "%s: %s -> %d of %d corners" % (
            glob_var, globs, len(inside), len(variants))
    elif threshold <= 0:
        verdict, note = "GATES", "threshold %s, strict > (checker.py:115)" % threshold
    else:
        verdict, note = "GATES-NARROWLY", "fires only above %s" % threshold

    # would_fire: scoped value when a glob applies, else the bare metric
    if verdict in ("NO-CHECKER", "REPORTS-ONLY"):
        would = "n/a" if verdict == "NO-CHECKER" else "no (threshold None)"
    elif verdict == "UNKNOWN":
        would = "unknown"
    else:
        cand = v_in if (globs and inside) else to_decimal(observed)
        if cand is None:
            would = "unknown (metric absent)"
        else:
            would = "YES" if cand > threshold else "no"

    masked = "-"
    if verdict == "GATES-CORNER-SCOPED" and threshold is not None:
        if v_out is not None and v_out > threshold and (v_in is None or v_in <= threshold):
            masked = "YES"
        elif v_out is not None:
            masked = "no"

    slug = ol_slugify(sid)
    st = exec_state.get(slug)
    if st is None:
        reached = "no"
    elif st["completed"]:
        reached = "yes"
    else:
        reached = "started-no-output"

    return {
        "step_id": sid,
        "verdict": verdict,
        "would_fire": would,
        "masked": masked,
        "reached": reached,
        "deferred": str(bool(getattr(cls, "deferred", False))).lower(),
        "arming_var": arming_name or "-",
        "arming_value": arming_val,
        "arming_src": arming_src or "-",
        "scope_var": glob_var or scope_name or "-",
        "scope_globs": ";".join(globs) if globs else "-",
        "scope_src": scope_src or "-",
        "threshold": "-" if threshold is None else str(threshold),
        "threshold_src": tdetail,
        "metric_name": mname,
        "observed_bare": "-" if observed is MISSING else str(observed),
        "n_corners": str(len(variants)),
        "worst_in_scope": "-" if v_in is None else str(v_in),
        "corner_in": c_in or "-",
        "worst_out_scope": "-" if v_out is None else str(v_out),
        "corner_out": c_out or "-",
        "config_keys_read": ";".join(source_config_keys(cls)) or "-",
        "note": note,
    }


CSV_COLUMNS = [
    "step_id", "verdict", "would_fire", "masked", "reached", "deferred",
    "arming_var", "arming_value", "arming_src",
    "scope_var", "scope_globs", "scope_src",
    "threshold", "threshold_src",
    "metric_name", "observed_bare", "n_corners",
    "worst_in_scope", "corner_in", "worst_out_scope", "corner_out",
    "config_keys_read", "note",
]

NARROW_COLUMNS = [
    "step_id", "verdict", "would_fire", "masked", "reached",
    "arming_var", "arming_value", "scope_globs", "threshold",
    "observed_bare", "worst_in_scope", "worst_out_scope", "corner_out", "note",
]


def print_table(rows: List[Dict[str, Any]], columns: List[str]) -> None:
    widths = {c: len(c) for c in columns}
    for r in rows:
        for c in columns:
            widths[c] = max(widths[c], len(str(r.get(c, ""))))
    print("  ".join(c.ljust(widths[c]) for c in columns))
    print("  ".join("-" * widths[c] for c in columns))
    for r in rows:
        print("  ".join(str(r.get(c, "")).ljust(widths[c]) for c in columns))


def main() -> int:
    ap = argparse.ArgumentParser(
        description="Audit OpenLane 2 metric checkers against a run.")
    ap.add_argument("run_dir")
    ap.add_argument("--flow", default=None,
                    help="Flow name. Default: meta.flow from resolved.json, else Classic.")
    ap.add_argument("--all-registered", action="store_true",
                    help="Include checkers not in the flow (they report NO-CHECKER).")
    ap.add_argument("--csv", default=None)
    ap.add_argument("--wide", action="store_true", help="Print every column.")
    ap.add_argument("--only-gaps", action="store_true",
                    help="Hide plain GATES rows.")
    ap.add_argument("--source", default=None, metavar="STEP_ID",
                    help="Dump the source of one checker class and exit.")
    args = ap.parse_args()

    Step, Flow, MetricChecker = load_openlane()

    if args.source:
        try:
            cls = Step.factory.get(args.source)
        except Exception as e:  # noqa: BLE001
            sys.exit("FATAL: %s" % e)
        if cls is None:
            sys.exit("FATAL: no step %r" % args.source)
        try:
            print(inspect.getsource(cls))
        except Exception as e:  # noqa: BLE001
            sys.exit("FATAL: cannot read source: %s" % e)
        return 0

    run_dir = os.path.abspath(args.run_dir)
    if not os.path.isdir(run_dir):
        sys.exit("FATAL: %s is not a directory" % run_dir)

    resolved = load_resolved(run_dir)
    meta = resolved.get("meta") or {}
    flow_name = args.flow or meta.get("flow") or "Classic"

    fsteps = flow_step_ids(Flow, flow_name)
    if fsteps is None:
        print("WARNING: flow %r has no static Steps list; treating every "
              "registered checker as in-flow." % flow_name, file=sys.stderr)
        fsteps, in_flow_known = [], False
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
        rows.append(compute_row(sid, cls, in_flow, resolved, metrics, exec_state))

    order = {"GATES": 0, "GATES-NARROWLY": 1, "GATES-CORNER-SCOPED": 2,
             "REPORTS-ONLY": 3, "UNKNOWN": 4, "NO-CHECKER": 5}
    rows.sort(key=lambda r: (order.get(r["verdict"], 9), r["step_id"]))
    shown = [r for r in rows if r["verdict"] != "GATES"] if args.only_gaps else rows

    print("run        : %s" % run_dir)
    print("config     : %s" % resolved.get("__source_file__", "?"))
    print("flow       : %s%s" % (flow_name, "" if in_flow_known else "  (no static Steps list)"))
    print("openlane   : %s" % (meta.get("openlane_version") or "unknown"))
    print("design     : %s" % (resolved.get("DESIGN_NAME") or "?"))
    print("checkers   : %d registered, %d shown" % (len(checkers), len(shown)))
    print("metrics    : %d keys merged from state_out.json chain" % len(metrics))
    print()
    print_table(shown, CSV_COLUMNS if args.wide else NARROW_COLUMNS)

    counts: Dict[str, int] = {}
    for r in rows:
        counts[r["verdict"]] = counts.get(r["verdict"], 0) + 1
    print()
    print("verdict counts: " + ", ".join("%s=%d" % (k, counts[k]) for k in sorted(counts)))

    fired = [r["step_id"] for r in rows if r["would_fire"] == "YES"]
    if fired:
        print("would_fire=YES        : " + ", ".join(fired))

    maskd = [r["step_id"] for r in rows if r["masked"] == "YES"]
    if maskd:
        print("MASKED BY CORNER GLOB : " + ", ".join(maskd))
        print("  -> a corner outside the glob exceeds the threshold; the run")
        print("     passed on corner selection, not on the design.")

    unk = [r["step_id"] for r in rows if r["verdict"] == "UNKNOWN"]
    if unk:
        print("UNKNOWN (not a pass)  : " + ", ".join(unk))

    silent = [r["step_id"] for r in rows
              if r["verdict"] == "REPORTS-ONLY"
              and r["observed_bare"] not in ("-", "0", "0.0")]
    if silent:
        print("NONZERO BEHIND A REAL DISARM: " + ", ".join(silent))

    if args.csv:
        os.makedirs(os.path.dirname(os.path.abspath(args.csv)) or ".", exist_ok=True)
        with open(args.csv, "w", newline="", encoding="utf-8") as fh:
            w = csv.DictWriter(fh, fieldnames=CSV_COLUMNS)
            w.writeheader()
            w.writerows(rows)
        print("\nwrote %s" % args.csv)

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
