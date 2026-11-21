import sys, re, resource
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle

defp, lefp, outd, wl_ref = sys.argv[1], sys.argv[2], sys.argv[3], float(sys.argv[4])
TILE = 25.0
LAYERS = ["li1", "met1", "met2", "met3", "met4", "met5"]

size = {}
cur = None
for ln in open(lefp):
    t = ln.split()
    if len(t) >= 2 and t[0] == "MACRO":
        cur = t[1]
    if len(t) >= 4 and t[0] == "SIZE" and cur:
        size[cur] = (float(t[1]), float(t[3]))

dbu = 1000.0
die = None
macros, rows = [], []
step = {}
wl = {l: 0.0 for l in LAYERS}
grid = None
nets = 0
sec = None
layer = None
prev = None

def add(l, x1, y1, x2, y2):
    L = abs(x2 - x1) + abs(y2 - y1)
    if L == 0 or l not in wl:
        return
    wl[l] += L
    g = grid[l]
    n = max(1, int(L // (TILE / 4)) + 1)
    for k in range(n):
        a = (k + 0.5) / n
        x = x1 + (x2 - x1) * a
        y = y1 + (y2 - y1) * a
        i = min(int(x // TILE), g.shape[1] - 1)
        j = min(int(y // TILE), g.shape[0] - 1)
        g[j, i] += L / n

ptre = re.compile(r"\(\s*([-\d*]+)\s+([-\d*]+)(?:\s+[-\d]+)?\s*\)")

def walk(text):
    global layer, prev
    toks = re.split(r"(\(\s*[^)]*\))", text)
    skip_rect = False
    for tk in toks:
        s = tk.strip()
        if not s:
            continue
        if s.startswith("("):
            if skip_rect:
                skip_rect = False
                continue
            m = ptre.match(s)
            if not m:
                continue
            x = prev[0] if m.group(1) == "*" else float(m.group(1)) / dbu
            y = prev[1] if m.group(2) == "*" else float(m.group(2)) / dbu
            if prev is not None and layer is not None:
                add(layer, prev[0], prev[1], x, y)
            prev = (x, y)
        else:
            w = s.split()
            for q, word in enumerate(w):
                if word in ("ROUTED", "NEW", "FIXED", "COVER", "NOSHIELD"):
                    if q + 1 < len(w):
                        layer = w[q + 1]
                        prev = None
                elif word == "VIRTUAL":
                    prev = None
                elif word == "RECT":
                    skip_rect = True
                elif word == ";":
                    prev = None
                    layer = None

for ln in open(defp):
    t = ln.split()
    if not t:
        continue
    if t[0] == "DIEAREA":
        v = [float(x) / dbu for x in re.findall(r"-?\d+", ln)]
        die = (v[2], v[3])
        nx, ny = int(die[0] // TILE) + 1, int(die[1] // TILE) + 1
        grid = {l: np.zeros((ny, nx)) for l in LAYERS}
    elif t[0] == "TRACKS" and "LAYER" in t:
        l = t[t.index("LAYER") + 1]
        s = float(t[t.index("STEP") + 1]) / dbu
        step[l] = min(step.get(l, s), s)
    elif t[0] == "ROW":
        x, y = float(t[3]) / dbu, float(t[4]) / dbu
        nxr, sx = int(t[7]), float(t[11]) / dbu
        rows.append((x, y, x + nxr * sx))
    if t[0] in ("COMPONENTS", "NETS", "SPECIALNETS") and len(t) > 1:
        sec = t[0]
        continue
    if t[0] == "END" and len(t) > 1 and t[1] in ("COMPONENTS", "NETS", "SPECIALNETS"):
        sec = None
        continue
    if sec == "COMPONENTS" and t[0] == "-" and len(t) > 2 and t[2] in size:
        m = re.search(r"\+ (FIXED|PLACED) \( (-?\d+) (-?\d+) \) (\w+)", ln)
        w, h = size[t[2]]
        if m.group(4) in ("E", "W", "FE", "FW"):
            w, h = h, w
        x, y = float(m.group(2)) / dbu, float(m.group(3)) / dbu
        macros.append((t[1].replace("\\", ""), x, y, x + w, y + h))
    elif sec == "NETS":
        if t[0] == "-":
            nets += 1
            layer = None
            prev = None
        if "ROUTED" in t or "NEW" in t or layer is not None:
            walk(ln)
        if ln.rstrip().endswith(";"):
            layer = None
            prev = None

tot = sum(wl.values())
print("nets=%d macros=%d rows=%d die=%.2f x %.2f" % (nets, len(macros), len(rows), die[0], die[1]))
for l in LAYERS:
    print("wl %-5s %12.1f um  step %.3f" % (l, wl[l], step.get(l, 0)))
print("wl_total %.1f um  ref %.1f  diff %.3f %%" % (tot, wl_ref, 100.0 * (tot - wl_ref) / wl_ref))

# channels: nearest neighbour gap on each side of each macro, and row width inside the gap
def ov(a1, a2, b1, b2):
    return min(a2, b2) - max(a1, b1)
ch = []
for n, x1, y1, x2, y2 in macros:
    for side in ("W", "E", "S", "N"):
        best, nb = None, "die"
        if side == "W": best = x1
        if side == "E": best = die[0] - x2
        if side == "S": best = y1
        if side == "N": best = die[1] - y2
        for m, a1, b1, a2, b2 in macros:
            if m == n:
                continue
            if side in ("W", "E") and ov(y1, y2, b1, b2) > 0:
                g = x1 - a2 if side == "W" else a1 - x2
                if g >= 0 and g < best: best, nb = g, m
            if side in ("S", "N") and ov(x1, x2, a1, a2) > 0:
                g = y1 - b2 if side == "S" else b1 - y2
                if g >= 0 and g < best: best, nb = g, m
        ch.append((n, side, nb, best))
uniq = {}
for n, side, nb, g in ch:
    if nb == "die":
        key = (n, side)
    else:
        key = tuple(sorted((n, nb)))
    uniq[key] = (n, side, nb, g)
# row width inside macro-to-macro gaps
def rowwidth(n, side, nb):
    A = [m for m in macros if m[0] == n][0]
    if nb == "die":
        return None
    B = [m for m in macros if m[0] == nb][0]
    if side in ("W", "E"):
        gx1, gx2 = (B[3], A[1]) if side == "W" else (A[3], B[1])
        gy1, gy2 = max(A[2], B[2]), min(A[4], B[4])
        ws = []
        for rx1, ry, rx2 in rows:
            if gy1 <= ry < gy2:
                o = ov(rx1, rx2, gx1, gx2)
                if o > 0: ws.append(o)
        return (len(ws), float(np.median(ws)) if ws else 0.0)
    gy1, gy2 = (B[4], A[2]) if side == "S" else (A[4], B[2])
    gx1, gx2 = max(A[1], B[1]), min(A[3], B[3])
    nr = sum(1 for rx1, ry, rx2 in rows if gy1 <= ry < gy2 and ov(rx1, rx2, gx1, gx2) > 0)
    return (nr, None)

with open(outd + "/channels.txt", "w") as f:
    f.write("macro side neighbour gap_um rows_in_gap median_row_width_um\n")
    for key in sorted(uniq):
        n, side, nb, g = uniq[key]
        r = rowwidth(n, side, nb)
        rs = "-" if r is None else ("%d %s" % (r[0], "-" if r[1] is None else "%.2f" % r[1]))
        f.write("%s %s %s %.2f %s\n" % (n, side, nb, g, rs))
print(open(outd + "/channels.txt").read())

# usage = routed length * track pitch / tile area
fig, ax = plt.subplots(2, 3, figsize=(15, 10))
pan = ["met1", "met2", "met3", "met4", "met5", "all"]
summ = {}
for k, l in enumerate(pan):
    a = ax.flat[k]
    if l == "all":
        u = sum(grid[q] * step.get(q, 0) for q in LAYERS) / (TILE * TILE) / len(LAYERS)
    else:
        u = grid[l] * step[l] / (TILE * TILE)
    summ[l] = (float(u.mean()) * 100, float(np.percentile(u, 99)) * 100, float(u.max()) * 100)
    im = a.imshow(u * 100, origin="lower", extent=(0, die[0], 0, die[1]), cmap="viridis", vmin=0)
    for n, x1, y1, x2, y2 in macros:
        a.add_patch(Rectangle((x1, y1), x2 - x1, y2 - y1, fill=False, ec="white", lw=0.6))
    a.set_title("%s routed track usage %%, %g um tiles" % (l, TILE) if not l == "all" else "mean of li1-met5, %")
    plt.colorbar(im, ax=a, fraction=0.046)
fig.suptitle("p119_final_t1550_s2b final DEF: routed wire per tile x track pitch / tile area")
fig.tight_layout()
fig.savefig(outd + "/route_usage_s2b.png", dpi=110)
with open(outd + "/usage_summary.txt", "w") as f:
    f.write("layer mean_pct p99_pct max_pct\n")
    for l in pan:
        f.write("%s %.2f %.2f %.2f\n" % ((l,) + summ[l]))
print(open(outd + "/usage_summary.txt").read())
print("peak_rss_mb %.0f" % (resource.getrusage(resource.RUSAGE_SELF).ru_maxrss / 1024))
