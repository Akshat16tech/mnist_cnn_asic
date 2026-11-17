#!/usr/bin/env python3
"""Where the VIOLATED lines of a digest come from (10-28). vbreak_v1.py DIR [DIR ...]
Prints VIOLATED line counts per step folder, then for the last *-openroad-stapostpnr step of each DIR
the violators in checks.rpt per corner and section, split by SRAM address pins / other SRAM pins /
standard-cell pins, with the limit values seen."""
import glob, os, re, sys
from collections import Counter, defaultdict
for d in sys.argv[1:]:
    per = Counter()
    for f in glob.glob(os.path.join(d, "**", "*"), recursive=True):
        if not os.path.isfile(f) or os.path.splitext(f)[1].lower() not in (".log", ".rpt", ".txt"): continue
        rel = os.path.relpath(f, d).split(os.sep)[0]
        with open(f, errors="replace") as h:
            n = sum(1 for l in h if "VIOLATED" in l)
        if n: per[rel] += n
    print(f"== {d}: VIOLATED lines per step folder")
    for k, v in sorted(per.items(), key=lambda t: (int(t[0].split('-')[0]) if t[0].split('-')[0].isdigit() else 999, t[0])): print(f"  {v:7d}  {k}")
    st = sorted(glob.glob(os.path.join(d, "*-openroad-stapostpnr")), key=lambda p: int(os.path.basename(p).split("-")[0]))
    if not st: continue
    print(f"  last signoff STA step {os.path.basename(st[-1])}: checks.rpt violators")
    for r in sorted(glob.glob(os.path.join(st[-1], "*", "checks.rpt"))):
        sec = None; c = Counter(); lims = defaultdict(set)
        for l in open(r, errors="replace"):
            m = re.match(r"(max slew|max capacitance|max fanout|min slew|min capacitance)", l)
            if m: sec = m.group(1); continue
            if "VIOLATED" not in l or sec is None: continue
            f = l.split(); p = f[0].replace("\\", "")
            k = "sram addr" if re.search(r"u_sram/addr[01]\[\d+\]$", p) else ("sram other" if "u_sram/" in p else "std cell")
            c[(sec, k)] += 1; lims[(sec, k)].add(f[1])
        s = ", ".join(f"{a} {b} {n} (limit {'/'.join(sorted(lims[(a, b)]))})" for (a, b), n in sorted(c.items())) or "none"
        print(f"    {os.path.basename(os.path.dirname(r))}: {s}")
