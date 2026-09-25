"""SRAM pin sides and connections, macro boxes, IO pin edges. Usage: fp_pin_map.py SRAM_LEF DEF"""
import re, sys, collections as C
lef, d = open(sys.argv[1]).read(), open(sys.argv[2]).read()
mac, body = re.search(r'MACRO (\S+)(.*?)\nEND\s+\1', lef, re.S).groups()
W, H = map(float, re.search(r'SIZE ([\d.]+) BY ([\d.]+)', body).groups())
side = {}; bus = lambda n: n.split('[')[0]
for n, pb in re.findall(r'\n\s*PIN (\S+)\s*\n(.*?)\n\s*END \1[ \t]*(?=\n)', body, re.S):
    r = re.findall(r'RECT\s+([\d.-]+)\s+([\d.-]+)\s+([\d.-]+)\s+([\d.-]+)', pb)
    if re.search(r'USE\s+(POWER|GROUND)', pb) or not r: continue
    cx, cy = (float(r[0][0]) + float(r[0][2])) / 2, (float(r[0][1]) + float(r[0][3])) / 2
    dd = {'left': cx, 'right': W - cx, 'bottom': cy, 'top': H - cy}; side[n] = min(dd, key=dd.get)
print('lef', mac, 'size', W, H, 'signal pins', len(side))
t = C.defaultdict(C.Counter)
for n, s in side.items(): t[bus(n)][s] += 1
for b in sorted(t): print('sram pin', b, sum(t[b].values()), dict(t[b]))
for p in '01': print('port', p, dict(sum((t[b] for b in t if b.endswith(p)), C.Counter())))
u = int(re.search(r'UNITS DISTANCE MICRONS (\d+)', d).group(1))
X, Y = [int(v) / u for v in re.search(r'DIEAREA \( (-?\d+) (-?\d+) \) \( (-?\d+) (-?\d+) \)', d).groups()[2:]]
comps = re.search(r'\nCOMPONENTS \d+ ;(.*?)\nEND COMPONENTS', d, re.S).group(1)
S = [(n, int(x) / u, int(y) / u, o) for n, x, y, o in re.findall(r'-\s+(\S+)\s+' + re.escape(mac) + r'\s+\+\s+(?:FIXED|PLACED)\s+\(\s*(-?\d+)\s+(-?\d+)\s*\)\s+(\S+)', comps)]
print('die', X, Y, 'sram instances', len(S))
for n, x, y, o in sorted(S, key=lambda s: (s[1], s[2])): print('macro', n, o, x, y, round(x + W, 3), round(y + H, 3))
left = sorted([s for s in S if s[1] < 100], key=lambda s: s[2])
print('left column gaps', [round(b[2] - (a[2] + H), 3) for a, b in zip(left, left[1:])])
nets = re.search(r'\nNETS \d+ ;(.*?)\nEND NETS', d, re.S).group(1); names = {s[0] for s in S}; used = C.defaultdict(set)
for i, p in re.findall(r'\(\s*(\S+)\s+(\S+)\s*\)', nets):
    if i in names: used[i].add(p)
for n, *_ in S: print('connected', n, len(used[n]), 'of', len(side), 'unconnected buses', sorted({bus(p) for p in side if p not in used[n]}))
io = []
for blk in re.search(r'\nPINS \d+ ;(.*?)\nEND PINS', d, re.S).group(1).split(';'):
    m, q = re.search(r'-\s+(\S+)\s', blk), re.search(r'(?:PLACED|FIXED)\s+\(\s*(-?\d+)\s+(-?\d+)\s*\)', blk)
    if m and q: io.append((m.group(1), int(q.group(1)) / u, int(q.group(2)) / u))
def edge(x, y): dd = {'left': x, 'right': X - x, 'bottom': y, 'top': Y - y}; return min(dd, key=dd.get)
B = [(x, y, x + W, y + H) for _, x, y, _ in S]
def behind(x, y):
    e = edge(x, y)
    return any((e == 'left' and x0 < 50 and y0 <= y <= y1) or (e == 'right' and X - x1 < 50 and y0 <= y <= y1) or (e == 'bottom' and y0 < 50 and x0 <= x <= x1) or (e == 'top' and Y - y1 < 50 and x0 <= x <= x1) for x0, y0, x1, y1 in B)
print('io pins', len(io), dict(C.Counter(edge(x, y) for _, x, y in io)))
print('io behind a macro (along-edge position inside a macro within 50 um of that edge):', sum(behind(x, y) for _, x, y in io))
bb = C.defaultdict(C.Counter)
for n, x, y in io: bb[bus(n)][edge(x, y)] += 1
for b in sorted(bb):
    if sum(bb[b].values()) > 1: print('io bus', b, sum(bb[b].values()), dict(bb[b]))
