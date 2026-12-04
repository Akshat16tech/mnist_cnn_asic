"""Count each pattern of scripts/checks/known_benign.txt in a run's logs and compare with recorded counts.

Usage: python3 scripts/checks/check_benign_counts.py RUN_DIR --write FILE
       python3 scripts/checks/check_benign_counts.py RUN_DIR --expect FILE
--write records the number of logs and the count of every pattern. --expect exits 1 if the
number of logs or any pattern's count differs: a waived message that appears more often than
recorded is a new instance and needs a look before it is allowed. Patterns with a recorded
count of 0 are listed as unused on that run."""
import argparse
import glob
import os
import re
import sys

here = os.path.dirname(os.path.abspath(__file__))
ap = argparse.ArgumentParser()
ap.add_argument("run")
ap.add_argument("--write")
ap.add_argument("--expect")
a = ap.parse_args()
pats = [l.rstrip("\n") for l in open(os.path.join(here, "known_benign.txt")) if l.strip() and not l.startswith("#")]
logs = sorted(glob.glob(os.path.join(a.run, "**", "*.log"), recursive=True))
rx = [(p, re.compile(p)) for p in pats]
cnt = {p: 0 for p in pats}
for f in logs:
    for line in open(f, errors="replace"):
        for p, r in rx:
            if r.search(line):
                cnt[p] += 1
if a.write:
    with open(a.write, "w") as o:
        o.write(f"# logs\t{len(logs)}\n")
        for p in pats:
            o.write(f"{cnt[p]}\t{p}\n")
    print(f"wrote {a.write}: {len(logs)} logs, {len(pats)} patterns, {sum(1 for p in pats if cnt[p] == 0)} unused")
if a.expect:
    exp, nlogs = {}, None
    for l in open(a.expect):
        k, v = l.rstrip("\n").split("\t", 1)
        if k == "# logs":
            nlogs = int(v)
        else:
            exp[v] = int(k)
    bad = []
    if nlogs is not None and not nlogs == len(logs):
        bad.append(f"logs: recorded {nlogs}, found {len(logs)}")
    for p in pats:
        if p not in exp:
            bad.append(f"no recorded count: {p}")
        elif not exp[p] == cnt[p]:
            bad.append(f"count {cnt[p]}, recorded {exp[p]}: {p}")
    unused = [p for p in pats if exp.get(p) == 0]
    print(f"checked {len(logs)} logs, {len(pats)} patterns; differences {len(bad)}; unused on this run {len(unused)}")
    for b in bad:
        print("DIFF " + b)
    sys.exit(1 if bad else 0)
