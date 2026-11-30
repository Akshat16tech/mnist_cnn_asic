"""Rebuilds the numbers quoted for the OpenROAD GUI screenshots S9 and S10
(docs/figures/checks/tool_screenshots_s2b.md) from the final DEF, the heat-map
dump, the two edge source files and the strip listing. Prints PASS or FAIL per
number, the met4 stub table (lines starting STUB) and the sha256 of every input.
usage: check_tool_screenshots.py DEF HEATMAP_CSV VSRC_VSS VSRC_VDD STRIP_TXT"""
import sys, re, csv, math, hashlib

res = {'PASS': 0, 'FAIL': 0}
def L(ok, msg):
    k = 'PASS' if ok else 'FAIL'
    res[k] += 1
    print(k, msg)

defp, hmp, lvss, lvdd, stp = sys.argv[1:6]
for p in sys.argv[1:6]:
    print('input', hashlib.sha256(open(p, 'rb').read()).hexdigest()[:16], p)

t = open(defp).read()
u = int(re.search(r'UNITS DISTANCE MICRONS (\d+)', t).group(1))
d = [int(v) / u for v in re.search(r'DIEAREA \( (-?\d+) (-?\d+) \) \( (-?\d+) (-?\d+) \)', t).groups()]
DX, DY = d[2], d[3]
print('die', DX, DY)

# pins: every LAYER of every PORT counts, not only the first
pins = t[t.index('\nPINS'):t.index('END PINS')]
shapes, npins, sig = {}, {}, []
for e in re.split(r'\n\s*- ', pins)[1:]:
    net = re.search(r'\+ NET (\S+)', e).group(1)
    ls = re.findall(r'\+ LAYER (\S+)', e)
    pl = re.search(r'\+ (?:PLACED|FIXED|COVER) \( (-?\d+) (-?\d+) \)', e)
    if net in ('VDD', 'VSS'):
        shapes.setdefault(net, []).extend(ls)
        npins[net] = npins.get(net, 0) + 1
    else:
        sig.append((e.split()[0], ls, int(pl.group(1)) / u, int(pl.group(2)) / u))
for net, want, w4, w5 in (('VDD', 243, 186, 57), ('VSS', 240, 185, 55)):
    ls = shapes.get(net, [])
    L(npins.get(net) == 1, '%s pins %s (want 1)' % (net, npins.get(net)))
    L(len(ls) == want and ls.count('met4') == w4 and ls.count('met5') == w5,
      '%s shapes %d: met4 %d met5 %d (want %d: %d + %d)' % (net, len(ls), ls.count('met4'), ls.count('met5'), want, w4, w5))
L(len(sig) == 88, 'signal pins %d (want 88)' % len(sig))
L(all(s[1] == ['met2'] for s in sig), 'signal pins all one met2 shape')
ys = [s[3] for s in sig]
L(min(ys) >= DY - 5, 'signal pins y %.2f to %.2f, die top %.2f: all on the north edge' % (min(ys), max(ys), DY))

# met4 stubs of the PDN: vertical met4 segments shorter than 100 um
sn = t[t.index('\nSPECIALNETS'):t.index('END SPECIALNETS')]
seg_re = re.compile(r'met4\s+(\d+)\s+(?:\+\s+SHAPE\s+\w+\s+)?\(\s*(-?\d+)\s+(-?\d+)\s*\)\s*\(\s*(\*|-?\d+)\s+(\*|-?\d+)\s*\)')
strip = {}
for net in ('VDD', 'VSS'):
    b = re.search(r'-\s+%s\b(.*?);' % net, sn, re.S).group(1)
    groups = {}
    xs = []
    for m in seg_re.finditer(b):
        x0, y0 = int(m.group(2)), int(m.group(3))
        x1 = x0 if m.group(4) == '*' else int(m.group(4))
        y1 = y0 if m.group(5) == '*' else int(m.group(5))
        if x0 == x1 and abs(y1 - y0) < 100 * u:
            lo, hi = min(y0, y1) / u, max(y0, y1) / u
            groups.setdefault(round(lo), []).append((lo, hi))
            if 1061.22 <= x0 / u <= 1516.52 and hi > 1977.63:
                xs.append(round(x0 / u, 1))
    cl = []
    for k in sorted(groups):
        if cl and k - cl[-1][0] <= 5:
            cl[-1][1].extend(groups[k])
        else:
            cl.append([k, list(groups[k])])
    for k, segs in cl:
        print('STUB %s y %.2f to %.2f um: %d' % (net, min(a for a, b in segs), max(b for a, b in segs), len(segs)))
    strip[net] = sorted(xs)
    L(len(xs) == 11, '%s met4 stubs above the image buffer: %d at x %s (want 11)' % (net, len(xs), sorted(xs)))

# heat-map dump
r = [tuple(float(v) for v in row) for row in list(csv.reader(open(hmp)))[1:]]
vals = [q[4] for q in r]
mean = sum(vals) / len(vals)
L(len(r) == 16700, 'heat-map tiles %d (want 16700)' % len(r))
L(all(abs((q[2] - q[0]) - 10) < 1e-6 and abs((q[3] - q[1]) - 10) < 1e-6 for q in r), 'all tiles 10 um square')
L(min(vals) == 0.0 and max(vals) == 1.959, 'tile values %.3f to %.3f mV (want 0 to 1.959)' % (min(vals), max(vals)))
L(round(mean, 4) == 1.0272, 'tile mean %.4f mV (want 1.0272)' % mean)
g = max(r, key=lambda q: q[4])
L(g[:2] == (1110.0, 1110.0), 'worst tile at (%.0f, %.0f) um, core centre' % g[:2])
n = max((q for q in r if q[1] >= 1977.63), key=lambda q: q[4])
L(n[4] == 1.703 and n[0] == 1310.0, 'north strip worst %.3f mV at x %.0f, y %.0f um (want 1.703 at x 1310)' % (n[4], n[0], n[1]))
sels = (lambda q: q[3] <= 60, lambda q: q[0] >= DX - 60, lambda q: q[2] <= 60)
pk = [max([q[4] for q in r if f(q)], default=-1.0) for f in sels]
L(pk == [0.492, 0.074, 0.094], 'outer 60 um of the die edges (y <= 60, x >= %.2f, x <= 60 um), peak south %.3f east %.3f west %.3f mV (want 0.492 0.074 0.094)' % ((DX - 60,) + tuple(pk)))
for x in (2000, 2010, 2020):
    print('INFO east tiles from x0 %d um: peak %.3f mV' % (x, max([q[4] for q in r if q[0] >= x], default=-1.0)))

# edge sources
def loc(p):
    pts = []
    for line in open(p):
        nums = re.findall(r'-?\d+(?:\.\d+)?', line)
        if len(nums) >= 2:
            pts.append((float(nums[0]), float(nums[1])))
    return pts
for net, p, want in (('VSS', lvss, 52), ('VDD', lvdd, 53)):
    pts = loc(p)
    w = sum(1 for q in pts if q[0] <= 100)
    e = sum(1 for q in pts if q[0] >= DX - 100)
    L(w == want and e == want and w + e == len(pts), '%s sources %d: west %d east %d, none elsewhere (want %d + %d)' % (net, len(pts), w, e, want, want))
    if net == 'VSS':
        dd, q = min((math.hypot(1310 - q[0], 1995 - q[1]), q) for q in pts)
        L(720 <= dd <= 760 and q[0] > DX / 2, 'nearest VSS source to the 1.703 mV tile (1310, 1995): %.1f um at (%.2f, %.2f), east edge' % (dd, q[0], q[1]))

# strip listing
s = open(stp).read()
L('placed in the strip 210' in s and "('dfxtp', 62)" in s, 'strip listing: 210 standard cells, 62 dfxtp')
for net in ('VSS', 'VDD'):
    m = re.search(r'%s shapes crossing the strip by layer \{[^}]*\'met4\': (\d+)[^}]*\}.*?met4 vertical stripes at x \[([^\]]*)\]' % net, s, re.S)
    lx = sorted(float(v) for v in m.group(2).split(',')) if m else []
    L(m is not None and int(m.group(1)) == 11 and lx == strip[net], '%s strip listing met4 %s, x equal to the DEF stubs' % (net, m.group(1) if m else None))

print('RESULT %d pass, %d fail' % (res['PASS'], res['FAIL']))
