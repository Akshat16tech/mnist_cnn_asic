"""Split an OpenROAD GRT congestion report by macro proximity. Usage: congestion_split.py REPORT MACROS_TXT"""
import re, sys, collections as C
t = open(sys.argv[1]).read()
E = re.findall(r'violation type: (\w+) congestion\s+srcs:([^\n]*)\n\s+congestion information: capacity:(\d+) usage:(\d+) overflow:(\d+)\s+bbox = \( ([\d.]+), ([\d.]+) \) - \( ([\d.]+), ([\d.]+)\)', t)
B = [tuple(map(float, l.split()[2:6])) for l in open(sys.argv[2]) if not l.startswith('DIE')]
ov = lambda s: sum(int(e[4]) for e in s)
print("blocks", t.count("violation type"), "parsed", len(E), "overflow_sum", ov(E))
print("by_type", dict(C.Counter(e[0] for e in E)))
print("cap0 entries", sum(e[2] == "0" for e in E), "overflow", ov([e for e in E if e[2] == "0"]))
def near(e, h):
    cx, cy = (float(e[5]) + float(e[7])) / 2, (float(e[6]) + float(e[8])) / 2
    return any(x0 - h <= cx <= x1 + h and y0 - h <= cy <= y1 + h for x0, y0, x1, y1 in B)
for h in (0, 10, 30):
    s = [e for e in E if near(e, h)]
    print(f"halo {h}um entries {len(s)} overflow {ov(s)} cap0_overflow {ov([e for e in s if e[2] == '0'])}")
b = C.Counter()
for e in E: b[(int(float(e[5]) // 100) * 100, int(float(e[6]) // 100) * 100)] += int(e[4])
print("top_bins_100um", b.most_common(8))
n = C.Counter(s for e in E for s in e[1].split())
print("nets", len(n), "top", n.most_common(5))
