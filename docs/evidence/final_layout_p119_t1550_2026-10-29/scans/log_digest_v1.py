#!/usr/bin/env python3
"""
log_digest.py: collapse LibreLane / OpenROAD / Yosys / Netgen logs into unique
warning and error patterns, each with a count, the flow stage, and one example.
Prints a short table, or JSON with one entry per unique message (flow label,
stage, example and count).

Usage:
    python3 log_digest.py PATH [PATH ...] [--json] [--flow "LibreLane on SKY130"]
                          [--allow known_benign.txt] [--max 50] [--top 40]

PATH can be a log or report file, a run directory (every *.log, *.rpt and
*.txt under it is read) or "-" for stdin.

--allow takes a file of regular expressions, one per line (# for comments),
for messages already checked as harmless. Matches are counted but kept out
of the table and the JSON entries.

Standard library only.
"""

import argparse
import json
import re
import sys
from pathlib import Path

OR_RE = re.compile(r"\[(WARNING|ERROR|CRITICAL)\s+([A-Z][A-Z0-9]{1,5})-(\d{2,4})\]\s*(.*)")
YOSYS_RE = re.compile(r"^\s*(Warning|ERROR):\s+(.*)")
GENERIC_ERR_RE = re.compile(r"\b(ERROR|CRITICAL|FATAL|Error)\b\s*[:\]]\s*(.+)")
GENERIC_WARN_RE = re.compile(r"\b(WARNING|Warning)\b\s*[:\]]?\s+(.+)")

# (regex, severity, tool, stage, fixed message)
SIGNALS = [
    (re.compile(r"Netlists do not match"), "ERROR", "NETGEN", "LVS", "LVS: netlists do not match"),
    (re.compile(r"\(VIOLATED\)"), "SIGNAL", "STA", "timing", "timing report line with VIOLATED slack"),
    (re.compile(r"Circuits match uniquely"), "INFO", "NETGEN", "LVS", "LVS: circuits match uniquely"),
]

TOOL_STAGE = {
    "IFP": "floorplan", "PPL": "IO placement", "TAP": "floorplan", "PDN": "power grid",
    "MPL": "macro placement", "GPL": "global placement", "DPL": "detailed placement",
    "DPO": "detailed placement", "RSZ": "resizing / timing repair", "CTS": "clock tree",
    "GRT": "global routing", "DRT": "detailed routing", "ANT": "antenna repair",
    "FIN": "metal fill", "RCX": "parasitic extraction", "EST": "parasitic estimation",
    "STA": "timing", "PSM": "IR drop", "PAD": "pad ring", "ODB": "database / LEF-DEF",
    "ORD": "OpenROAD app", "UTL": "utility", "GUI": "GUI", "PAR": "partitioning",
    "RMP": "restructuring", "DFT": "DFT", "CGT": "clock gating",
}

SEV_RANK = {"ERROR": 0, "SIGNAL": 1, "WARNING": 2, "INFO": 3}


def stage_from_path(path):
    tokens = [t for t in re.split(r"[-_/.\\]", str(path).lower()) if t]
    for t in reversed(tokens):
        if t.startswith("yosys") or t in ("synthesis", "synth"):
            return "synthesis"
        if t.startswith("floorplan"):
            return "floorplan"
        if t in ("generatepdn", "pdn"):
            return "power grid"
        if t.startswith("globalplac"):
            return "global placement"
        if t.startswith("detailedplac"):
            return "detailed placement"
        if t == "cts" or t.startswith("cts"):
            return "clock tree"
        if t.startswith("globalrout"):
            return "global routing"
        if t.startswith("detailedrout"):
            return "detailed routing"
        if "antenna" in t:
            return "antenna"
        if "irdrop" in t:
            return "IR drop"
        if re.fullmatch(r"sta(prepnr|midpnr|postpnr)?", t):
            return "timing"
        if t.startswith("rcx") or t == "spef":
            return "parasitic extraction"
        if t.startswith("magic"):
            return "Magic DRC / GDS"
        if t.startswith("klayout"):
            return "KLayout DRC"
        if t.startswith("netgen") or t == "lvs":
            return "LVS"
    return "unknown"


def normalize(msg):
    s = msg.strip()
    s = re.sub(r"`[^'`]{0,200}'", "<q>", s)                        # yosys `name' quoting
    s = re.sub(r"(['\"`])(?:(?!\1).){0,200}\1", "<q>", s)
    s = re.sub(r"\\[^\s,;:]+", "<id>", s)                         # verilog escaped identifiers
    s = re.sub(r"\$[\w$:.\\/\[\]-]+", "<id>", s)                   # yosys auto names
    s = re.sub(r"(?<![\w.])(?:/[\w.\-+]+)+/?", "<path>", s)        # unix paths
    s = re.sub(r"\b[\w\[\]<>.]+(?:/[\w\[\]<>.]+)+", "<inst>", s)    # hierarchical names
    s = re.sub(r"0x[0-9a-fA-F]+", "<hex>", s)
    s = re.sub(r"[-+]?\d+(?:\.\d+)?(?:[eE][-+]?\d+)?", "<n>", s)
    s = re.sub(r"\s+", " ", s)
    return s[:300]


def iter_files(paths):
    for p in paths:
        if p == "-":
            yield "-", sys.stdin
            continue
        pp = Path(p)
        if pp.is_dir():
            for f in sorted(pp.rglob("*")):
                if f.is_file() and f.suffix.lower() in (".log", ".rpt", ".txt"):
                    yield f, None
        elif pp.is_file():
            yield pp, None
        else:
            print(f"(skipping missing path {p})", file=sys.stderr)


def classify(line, path):
    m = OR_RE.search(line)
    if m:
        sev, tool, code, msg = m.groups()
        sev = "ERROR" if sev in ("ERROR", "CRITICAL") else "WARNING"
        return sev, tool, f"{tool}-{code}", TOOL_STAGE.get(tool, stage_from_path(path)), msg
    m = YOSYS_RE.match(line)
    if m and ("yosys" in str(path).lower() or "synth" in str(path).lower() or path == "-"):
        sev = "ERROR" if m.group(1) == "ERROR" else "WARNING"
        return sev, "YOSYS", "yosys", "synthesis", m.group(2)
    for rx, sev, tool, stage, fixed in SIGNALS:
        if rx.search(line):
            return sev, tool, tool.lower(), stage, fixed
    m = GENERIC_ERR_RE.search(line)
    if m:
        return "ERROR", "FLOW", "generic", stage_from_path(path), m.group(2)
    m = GENERIC_WARN_RE.search(line)
    if m:
        return "WARNING", "FLOW", "generic", stage_from_path(path), m.group(2)
    return None


def main():
    ap = argparse.ArgumentParser(description="Digest flow logs into unique issues.")
    ap.add_argument("paths", nargs="+")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--flow", default="open-source RTL-to-GDS flow",
                    help="flow label stored in each JSON entry, e.g. 'LibreLane on SKY130'")
    ap.add_argument("--allow", help="file of regexes for user-verified benign messages")
    ap.add_argument("--max", type=int, default=50, help="max entries in the JSON output")
    ap.add_argument("--top", type=int, default=40, help="rows to print in the table")
    args = ap.parse_args()

    allow = []
    if args.allow:
        for ln in Path(args.allow).read_text().splitlines():
            ln = ln.strip()
            if ln and not ln.startswith("#"):
                allow.append(re.compile(ln))

    groups, files, lines = {}, 0, 0
    for path, stream in iter_files(args.paths):
        files += 1
        fh = stream if stream is not None else open(path, errors="replace")
        try:
            for line in fh:
                lines += 1
                hit = classify(line, path)
                if not hit:
                    continue
                sev, tool, code, stage, msg = hit
                pattern = normalize(msg)
                # OpenROAD codes identify one message template, so group by code alone;
                # everything else groups by its normalized text.
                key = (sev, code) if re.fullmatch(r"[A-Z][A-Z0-9]{1,5}-\d{2,4}", code) else (sev, code, pattern)
                g = groups.get(key)
                if g is None:
                    g = groups[key] = {"severity": sev, "tool": tool, "code": code, "stage": stage,
                                       "count": 0, "example": msg.strip()[:400],
                                       "pattern": pattern, "files": set(), "variants": set()}
                g["count"] += 1
                g["files"].add(str(path))
                if len(g["variants"]) < 3:
                    g["variants"].add(msg.strip()[:200])
        finally:
            if stream is None:
                fh.close()

    items, benign, info = [], [], []
    for g in groups.values():
        g["files"] = sorted(g["files"])[:5]
        g["variants"] = sorted(v for v in g["variants"] if v != g["example"])[:2]
        if g["severity"] == "INFO":
            info.append(g)
        elif any(rx.search(g["example"]) or rx.search(g["pattern"]) for rx in allow):
            benign.append(g)
        else:
            items.append(g)
    items.sort(key=lambda g: (SEV_RANK[g["severity"]], -g["count"]))
    for i, g in enumerate(items, 1):
        g["id"] = i

    total = sum(g["count"] for g in items)
    queue = []
    for g in items[:args.max]:
        state = {"flow": args.flow, "stage": g["stage"], "message": g["example"], "occurrences": g["count"]}
        if g["variants"]:
            state["other_examples"] = g["variants"]
        queue.append({"id": g["id"], "state": state})
    summary = {"files": files, "lines": lines, "issue_lines": total, "unique_issues": len(items),
               "errors": sum(1 for g in items if g["severity"] == "ERROR"),
               "signals": sum(1 for g in items if g["severity"] == "SIGNAL"),
               "warnings": sum(1 for g in items if g["severity"] == "WARNING"),
               "user_verified_benign": len(benign),
               "positive_signals": [f"{g['example']} (x{g['count']})" for g in info]}

    if args.json:
        print(json.dumps({"summary": summary, "items": items, "benign": benign, "entries": queue},
                         indent=2))
        return

    print(f"Log digest: {files} file(s), {lines:,} lines, {total:,} issue lines in "
          f"{len(items)} unique patterns ({summary['errors']} error, {summary['signals']} signal, "
          f"{summary['warnings']} warning)")
    if benign:
        print(f"{len(benign)} user-verified benign pattern(s) hidden by --allow")
    for p in summary["positive_signals"]:
        print(f"Seen: {p}")
    print()
    print(f"{'#':>3}  {'sev':<7} {'count':>6}  {'stage':<24} {'source':<10} example")
    for g in items[:args.top]:
        ex = g["example"] if len(g["example"]) <= 110 else g["example"][:107] + "..."
        print(f"{g['id']:>3}  {g['severity']:<7} {g['count']:>6}  {g['stage'][:24]:<24} {g['code'][:10]:<10} {ex}")
    if len(items) > args.top:
        print(f"... {len(items) - args.top} more (use --top or --json)")


if __name__ == "__main__":
    try:
        main()
    except BrokenPipeError:  # output piped into head, etc.
        sys.stderr.close()
