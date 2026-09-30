import re, sys, collections
dp, out, vdd = sys.argv[1], sys.argv[2], float(sys.argv[3])
txt = open(dp).read()
x0, y0, x1, y1 = (int(v) for v in re.search(r"DIEAREA \( (-?\d+) (-?\d+) \) \( (-?\d+) (-?\d+) \)", txt).groups())
units = int(re.search(r"UNITS DISTANCE MICRONS (\d+)", txt).group(1))
ps = txt[txt.index("\nPINS "):txt.index("\nEND PINS")]
def rot(o, x, y):
    return {"N": (x, y), "S": (-x, -y), "W": (-y, x), "E": (y, -x), "FN": (-x, y), "FS": (x, -y), "FW": (y, x), "FE": (-y, -x)}[o]
res = {}
for b in re.split(r"\n\s*- ", ps)[1:]:
    name = b.split()[0]
    if name not in ("VDD", "VSS"): continue
    rects = collections.defaultdict(list)
    for port in re.split(r"\+ PORT", b)[1:]:
        pl = re.search(r"\+ (?:PLACED|FIXED|COVER) \( (-?\d+) (-?\d+) \) (\w+)", port)
        if not pl: continue
        px, py, o = int(pl.group(1)), int(pl.group(2)), pl.group(3)
        for r in re.finditer(r"\+ LAYER (\S+) (?:\+ \S+ \d+ )?\( (-?\d+) (-?\d+) \) \( (-?\d+) (-?\d+) \)", port):
            ax, ay = rot(o, int(r.group(2)), int(r.group(3))); bx, by = rot(o, int(r.group(4)), int(r.group(5)))
            rects[r.group(1)].append((px + min(ax, bx), py + min(ay, by), px + max(ax, bx), py + max(ay, by)))
    res[name] = rects
for net in ("VDD", "VSS"):
    m5 = res[net].get("met5", []); m4 = res[net].get("met4", [])
    pts = []
    for (lx, ly, hx, hy) in m5:
        w = min(hx - lx, hy - ly); yc = (ly + hy) / 2; xc = (lx + hx) / 2
        if hx - lx >= hy - ly:
            pts += [(lx + w / 2, yc, w), (hx - w / 2, yc, w)]
        else:
            pts += [(xc, ly + w / 2, w), (xc, hy - w / 2, w)]
    v = vdd if net == "VDD" else 0.0
    with open("%s/vsrc_edge_%s.loc" % (out, net), "w") as f:
        for x, y, w in pts:
            f.write("%.3f,%.3f,%.3f,%.3f\n" % (x / units, y / units, w / units, v))
    yc = sorted(set(round((r[1] + r[3]) / 2 / units, 3) for r in m5 if r[2] - r[0] >= r[3] - r[1]))
    xc = sorted(set(round((r[0] + r[2]) / 2 / units, 3) for r in m4 if r[3] - r[1] > r[2] - r[0]))
    dy = sorted(set(round(b - a, 3) for a, b in zip(yc, yc[1:]))); dx = sorted(set(round(b - a, 3) for a, b in zip(xc, xc[1:])))
    ext5 = [(r[2] - r[0]) / units for r in m5]
    print("   %s: met5 ports %d (horizontal %d), met4 ports %d; edge sources %d; met5 strap y pitch values %s; met4 strap x pitch values %s; met5 strap length min/max %.1f/%.1f um; strap ends reach die edge: %d of %d" % (
        net, len(m5), len(yc), len(m4), len(pts), dy[:4], dx[:4], min(ext5) if ext5 else 0, max(ext5) if ext5 else 0,
        sum(1 for r in m5 if r[0] <= x0 or r[2] >= x1), len(m5)))
