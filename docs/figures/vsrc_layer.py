import sys, re
defp, vddf, vssf = sys.argv[1:4]
cx1, cy1, cx2, cy2 = map(float, sys.argv[4:8])
txt = open(defp).read()
U = float(re.search(r'UNITS DISTANCE MICRONS (\d+)', txt).group(1))
s = txt.index('\nSPECIALNETS'); e = txt.index('\nEND SPECIALNETS', s)
KEYS = ('ROUTED', 'FIXED', 'COVER', 'NEW')
def num(t, prev):
    return prev if t == '*' else int(t) / U
wires, vias = [], []
for chunk in txt[s:e].split(';'):
    t = chunk.split()
    if '-' not in t:
        continue
    name = t[t.index('-') + 1]
    use = t[t.index('USE') + 1] if 'USE' in t else ''
    idx = [i for i, k in enumerate(t) if k in KEYS] + [len(t)]
    for a, b in zip(idx, idx[1:]):
        seg = t[a + 1:b]
        if not seg:
            continue
        layer, j, w, shape, rect, pts = seg[0], 1, 0.0, '', None, []
        if j < len(seg) and re.match(r'^\d+$', seg[j]):
            w = int(seg[j]) / U; j += 1
        px = py = None
        while j < len(seg):
            k = seg[j]
            if k == '+':
                key = seg[j + 1] if j + 1 < len(seg) else ''
                if key == 'SHAPE':
                    shape = seg[j + 2]; j += 3; continue
                if key == 'MASK':
                    j += 3; continue
                if key == 'RECT':
                    rect = [int(v) / U for v in seg[j + 3:j + 7]]; j += 8; continue
                break
            if k == '(':
                x = num(seg[j + 1], px); y = num(seg[j + 2], py)
                q = j + 3
                if not seg[q] == ')':
                    q += 1
                pts.append((x, y)); px, py = x, y; j = q + 1; continue
            vias.append((name, use, layer, k, px, py)); j += 1
        h = w / 2
        if rect and len(pts) == 1:
            x, y = pts[0]
            wires.append((name, use, layer, shape, w, x + rect[0], y + rect[1], x + rect[2], y + rect[3], None))
        for (x1, y1), (x2, y2) in zip(pts, pts[1:]):
            if y1 == y2:
                wires.append((name, use, layer, shape, w, min(x1, x2), y1 - h, max(x1, x2), y1 + h, ((x1, y1), (x2, y2))))
            else:
                wires.append((name, use, layer, shape, w, x1 - h, min(y1, y2), x1 + h, max(y1, y2), ((x1, y1), (x2, y2))))
print('UNITS', U, 'wires', len(wires), 'vias', len(vias), 'nets', sorted({(n, u) for n, u, *r in wires}))
tot = {}
for f, use in ((vddf, 'POWER'), (vssf, 'GROUND')):
    lab = 'VDD' if use == 'POWER' else 'VSS'
    pts = [tuple(map(float, l.split(',')[:2])) for l in open(f) if l.strip()]
    nin = 0
    for x, y in pts:
        d = min(x - cx1, cx2 - x, y - cy1, cy2 - y)
        on = sorted({ww[2] for ww in wires if ww[1] == use and ww[5] <= x <= ww[7] and ww[6] <= y <= ww[8]})
        for ly in on:
            tot[(lab, ly)] = tot.get((lab, ly), 0) + 1
        if d <= 30:
            continue
        nin += 1
        print('INTERIOR %s x %.3f y %.3f core_dist %.2f on_layers %s' % (lab, x, y, d, ','.join(on) or 'none'))
        for ww in wires:
            if ww[1] == use and ww[5] <= x <= ww[7] and ww[6] <= y <= ww[8]:
                print('  SHAPE net %s layer %s shape %s width %.2f rect %.3f %.3f %.3f %.3f' % (ww[0], ww[2], ww[3], ww[4], ww[5], ww[6], ww[7], ww[8]))
        for v in vias:
            if v[1] == use and v[4] is not None and abs(v[4] - x) <= 1.5 and abs(v[5] - y) <= 1.5:
                print('  VIA net %s seg_layer %s via %s at %.3f %.3f' % (v[0], v[2], v[3], v[4], v[5]))
        for ly in ('met4', 'met5'):
            best = None
            for ww in wires:
                if ww[1] == use and ww[2] == ly and ww[9]:
                    for ex, ey in ww[9]:
                        dd = ((ex - x) ** 2 + (ey - y) ** 2) ** 0.5
                        if best is None or dd < best[0]:
                            best = (dd, ex, ey, ww[3])
            if best:
                print('  NEAREST_END %s %.3f um at %.3f %.3f shape %s' % (ly, best[0], best[1], best[2], best[3]))
    print('COUNT %s points %d interior %d' % (lab, len(pts), nin))
for k in sorted(tot):
    print('ALL_POINTS_ON %s %s %d' % (k[0], k[1], tot[k]))
