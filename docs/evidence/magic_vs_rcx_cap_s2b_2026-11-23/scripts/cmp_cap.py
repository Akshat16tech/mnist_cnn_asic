"""Per-net total capacitance: Magic ext2spice against the OpenRCX SPEF.
Usage: python3 cmp_cap.py MAGIC_SPICE SPEF"""
import re
import statistics
import sys
from collections import defaultdict

sp, spef = sys.argv[1:3]
unit = {"f": 1e-15, "p": 1e-12, "a": 1e-18, "n": 1e-9}
mg = defaultdict(float)
for line in open(sp, errors="replace"):
    if line[:1] in "Cc":
        t = line.split()
        if len(t) >= 4:
            v = t[3].lower()
            m = re.match(r"([0-9.eE+-]+)([fpan]?)", v)
            if m:
                x = float(m.group(1)) * unit.get(m.group(2), 1.0)
                for n in (t[1], t[2]):
                    mg[n.replace("\\", "")] += x
cu, nmap, caps, sect = 1e-12, {}, {}, None
for line in open(spef):
    if line.startswith("*C_UNIT"):
        a = line.split(); cu = float(a[1]) * {"PF": 1e-12, "FF": 1e-15}[a[2].upper()]
    elif line.startswith("*NAME_MAP"):
        sect = "map"
    elif line.startswith("*D_NET"):
        sect = None; a = line.split(); caps[nmap.get(a[1], a[1]).replace("\\", "")] = float(a[2]) * cu
    elif sect == "map":
        a = line.split()
        if len(a) == 2 and a[0][1:].isdigit():
            nmap[a[0]] = a[1]
both = [n for n in caps if n in mg and caps[n] > 0]
print(f"spef nets {len(caps)} magic nets {len(mg)} matched {len(both)}")
if both:
    r = sorted(mg[n] / caps[n] for n in both)
    q = lambda f: r[min(len(r) - 1, int(f * len(r)))]
    print(f"magic/spef ratio: median {statistics.median(r):.4f} p10 {q(0.1):.4f} p90 {q(0.9):.4f} min {r[0]:.4f} max {r[-1]:.4f}")
    big = sorted(both, key=lambda n: -caps[n])[:200]
    rb = sorted(mg[n] / caps[n] for n in big)
    print(f"largest 200 spef nets: median ratio {statistics.median(rb):.4f} min {rb[0]:.4f} max {rb[-1]:.4f}")
    for n in sorted(both, key=lambda n: -abs(mg[n] / caps[n] - 1))[:10]:
        print(f"  {n} spef {caps[n]*1e15:.2f} fF magic {mg[n]*1e15:.2f} fF ratio {mg[n]/caps[n]:.3f}")
