import sys, re, json, statistics, collections
D51, D63, LIST, SLEF, OJ, OT = sys.argv[1:7]
un = lambda s: s.replace('\\', '')
def comps(path):
    t = open(path).read(); u = float(re.search(r'UNITS DISTANCE MICRONS (\d+)', t).group(1))
    sec = t.split('\nCOMPONENTS', 1)[1].split('END COMPONENTS')[0]; C = {}
    for m in re.finditer(r'-\s+(\S+)\s+(\S+)(.*?);', sec, re.S):
        p = re.search(r'\+\s+(?:PLACED|FIXED)\s+\(\s*(-?\d+)\s+(-?\d+)\s*\)\s+(\S+)', m.group(3))
        if p: C[un(m.group(1))] = (int(p.group(1)) / u, int(p.group(2)) / u, p.group(3), m.group(2))
    return C, t, u
C51, _, _ = comps(D51); C63, t63, u = comps(D63)
rows = [l.split('\t') for l in open(LIST).read().strip().split('\n')]
rows = [r for r in rows if len(r) >= 7 and r[2].startswith('addr')]
cnt = collections.Counter(un(r[1]) for r in rows); sram, n = cnt.most_common(1)[0]
R = [dict(slew=float(r[0]), pin=r[2], net=r[3], driver=un(r[4]), dcell=r[5].replace('sky130_fd_sc_hd__', ''), dist=float(r[6])) for r in rows if un(r[1]) == sram]
print('SRAM %s: %d address pins in list.tsv (most of %d macros)' % (sram, n, len(cnt)))
nets = t63.split('\nNETS', 1)[1].split('END NETS')[0]
pin2eco = {}
for m in re.finditer(r'-\s+(\S+)\s+((?:\(\s*\S+\s+\S+\s*\)\s*)+)', nets):
    conns = [(un(a), un(b)) for a, b in re.findall(r'\(\s*(\S+)\s+(\S+)\s*\)', m.group(2))]
    ecos = [a for a, b in conns if a.startswith('eco2_a')]
    for a, b in conns:
        if a == sram and ecos: pin2eco[b] = ecos[0]
lef = open(SLEF).read(); sz = re.search(r'SIZE\s+([\d.]+)\s+BY\s+([\d.]+)', lef); W, H = float(sz.group(1)), float(sz.group(2))
sx, sy, so, _ = C63[sram]
if so in ('E', 'W', 'FE', 'FW'): W, H = H, W
rect = (sx, sy, sx + W, sy + H)
def d2rect(x, y):
    dx = max(rect[0] - x, 0, x - rect[2]); dy = max(rect[1] - y, 0, y - rect[3]); return (dx * dx + dy * dy) ** 0.5
out = []
for r in R:
    e = pin2eco.get(r['pin'])
    if e is None or e not in C63: sys.exit('STOP: no eco2_a buffer found on %s/%s in the p63 DEF' % (sram, r['pin']))
    ex, ey = C63[e][0], C63[e][1]
    if r['driver'] not in C51: sys.exit('STOP: driver %s not in the p51_19ns DEF' % r['driver'])
    out.append(dict(r, eco=e, ex=ex, ey=ey, edge=d2rect(ex + 3.7, ey + 1.4), dx=C51[r['driver']][0], dy=C51[r['driver']][1]))
# group pins whose inserted cells lie within 60 um of each other (single linkage), one window per group
grp = list(range(len(out)))
def root(i):
    while not grp[i] == i: i = grp[i]
    return i
for i in range(len(out)):
    for j in range(i):
        if abs(out[i]['ex'] - out[j]['ex']) + abs(out[i]['ey'] - out[j]['ey']) < 60: grp[root(i)] = root(j)
G = collections.OrderedDict()
for i, o in enumerate(out): G.setdefault(root(i), []).append(o)
boxes = []
for k, os_ in G.items():
    xs = [o['ex'] for o in os_] + [o['dx'] for o in os_]; ys = [o['ey'] for o in os_] + [o['dy'] for o in os_]
    x0, x1, y0, y1 = min(xs) - 20, max(xs) + 20, min(ys) - 20, max(ys) + 20
    s = max(x1 - x0, y1 - y0, 60); cx, cy = (x0 + x1) / 2, (y0 + y1) / 2
    boxes.append(dict(box=[cx - s / 2, cy - s / 2, cx + s / 2, cy + s / 2], pins=[o['pin'] for o in os_]))
box = boxes[0]['box']
with open(OT, 'w') as f:
    f.write('pin\tslew_ns_from_list_tsv\toriginal_driver\tdriver_cell\tdriver_distance_um_list_tsv\tinserted_cell\tinserted_x_um\tinserted_y_um\tinserted_to_macro_edge_um\n')
    for o in out: f.write('%s\t%.4f\t%s\t%s\t%.1f\t%s\t%.2f\t%.2f\t%.2f\n' % (o['pin'], o['slew'], o['driver'], o['dcell'], o['dist'], o['eco'], o['ex'], o['ey'], o['edge']))
dd = [o['dist'] for o in out]; ed = [o['edge'] for o in out]
J = dict(sram=sram, box=box, boxes=boxes, rect=rect, eco=[[o['ex'], o['ey']] for o in out], drv=[[o['dx'], o['dy']] for o in out], n=len(out),
         dist_med=statistics.median(dd), dist_max=max(dd), edge_med=statistics.median(ed), edge_max=max(ed))
json.dump(J, open(OJ, 'w'), indent=1)
print('PINS %d driver distance median %.1f max %.1f um (list.tsv); inserted buf_12 to macro edge median %.2f max %.2f um' % (len(out), J['dist_med'], J['dist_max'], J['edge_med'], J['edge_max']))
for b in boxes: print('WINDOW %.1f um square at %.1f %.1f: %s' % (b['box'][2] - b['box'][0], b['box'][0], b['box'][1], ' '.join(b['pins'])))
