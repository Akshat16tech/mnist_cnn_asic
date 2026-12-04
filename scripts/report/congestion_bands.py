"""Overflow over SRAM footprints by depth from the nearest macro edge. Usage: congestion_bands.py REPORT MACROS_TXT"""
import re, sys, collections as C
t = open(sys.argv[1]).read()
E = re.findall(r'violation type: (\w+) congestion\s+srcs:([^\n]*)\n\s+congestion information: capacity:(\d+) usage:(\d+) overflow:(\d+)\s+bbox = \( ([\d.]+), ([\d.]+) \) - \( ([\d.]+), ([\d.]+)\)', t)
M = [(l.split()[0], *map(float, l.split()[2:6])) for l in open(sys.argv[2]) if not l.startswith('DIE')]
tot = sum(int(e[4]) for e in E); band = C.Counter(); per = C.Counter()
for e in E:
    cx, cy, o = (float(e[5]) + float(e[7])) / 2, (float(e[6]) + float(e[8])) / 2, int(e[4])
    for n, x0, y0, x1, y1 in M:
        if x0 <= cx <= x1 and y0 <= cy <= y1:
            d = min(cx - x0, x1 - cx, cy - y0, y1 - cy)
            band['1 within 15 um of an edge' if d < 15 else '2 15 to 60 um' if d <= 60 else '3 deeper than 60 um'] += o; per[n] += o; break
print("entries", len(E), "macros", len(M), "overflow", tot, "over_macros", sum(per.values()), "outside", tot - sum(per.values()))
for k in sorted(band): print("depth", k[2:], band[k])
for n, v in per.most_common(): print("macro", n, v)
