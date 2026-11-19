# Distance from every placed standard cell to the nearest tap cell in its row or the rows above and below.
# usage: python3 tap_reach.py DEF LEF [LEF ...]
import re, sys, bisect, collections
deff, lefs = sys.argv[1], sys.argv[2:]
width = {}
for lf in lefs:
    m = None
    for line in open(lf):
        a = re.match(r'\s*MACRO\s+(\S+)', line)
        if a: m = a.group(1)
        b = re.match(r'\s*SIZE\s+([\d.]+)\s+BY', line)
        if b and m: width[m] = float(b.group(1)); m = None
unit = 1000.0
cells = []
inside = False
for line in open(deff):
    u = re.match(r'\s*UNITS DISTANCE MICRONS (\d+)', line)
    if u: unit = float(u.group(1))
    if line.startswith('COMPONENTS'): inside = True; continue
    if line.startswith('END COMPONENTS'): break
    if inside:
        c = re.match(r'\s*-\s+(\S+)\s+(\S+)\s.*?\+\s+(?:PLACED|FIXED)\s+\(\s*(-?\d+)\s+(-?\d+)\s*\)', line)
        if c: cells.append((c.group(1), c.group(2), int(c.group(3)) / unit, int(c.group(4)) / unit))
taps = collections.defaultdict(list)
for n, m, x, y in cells:
    if 'tapvpwrvgnd' in m: taps[round(y, 3)].append(x + width.get(m, 0.46) / 2)
for k in taps: taps[k].sort()
rows = sorted(taps)
pitch = min(b - a for a, b in zip(rows, rows[1:])) if len(rows) > 1 else 2.72
def near(y, x):
    best = 1e9
    for dy in (-pitch, 0, pitch):
        t = taps.get(round(y + dy, 3))
        if not t: continue
        i = bisect.bisect_left(t, x)
        for j in (i - 1, i):
            if 0 <= j < len(t): best = min(best, abs(t[j] - x))
    return best
worst = (0, None); over = 0; checked = 0; nowidth = set()
for n, m, x, y in cells:
    if not m.startswith('sky130_fd_sc_hd') and not m.startswith('sky130_ef_sc_hd'): continue
    if 'tapvpwrvgnd' in m: continue
    w = width.get(m)
    if w is None: nowidth.add(m); w = 0.0
    d = max(near(y, x), near(y, x + w))
    checked += 1
    if d > worst[0]: worst = (d, n, m, x, y)
    if d > 15.0: over += 1
print('cells', len(cells), 'taps', sum(len(v) for v in taps.values()), 'tap rows', len(rows), 'row pitch', round(pitch, 3))
print('checked', checked, 'over 15 um', over)
print('worst distance um', round(worst[0], 3), worst[1:])
print('masters without width', len(nowidth), sorted(nowidth)[:5])
