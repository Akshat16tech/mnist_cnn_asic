import sys, re, collections
dfile, lef = sys.argv[1], sys.argv[2]
size = {}
cur = None
for l in open(lef, errors='replace'):
    w = l.split()
    if w[:1] == ['MACRO']:
        cur = w[1]
    elif w[:1] == ['SIZE'] and cur:
        size[cur] = (float(w[1]), float(w[3].rstrip(';')))
unit = 1000
rects = []
sec = None
net = None
layer = None
pts = []
cnt = collections.Counter()
seglen = collections.Counter()
nets_over = collections.defaultdict(set)
def over(x1, y1, x2, y2):
    for (a, b, c, d) in rects:
        if min(x1, x2) < c and max(x1, x2) > a and min(y1, y2) < d and max(y1, y2) > b:
            return True
    return False
for l in open(dfile, errors='replace'):
    w = l.split()
    if not w:
        continue
    if w[0] == 'UNITS':
        unit = int(w[3])
    if w[0] in ('COMPONENTS', 'NETS', 'SPECIALNETS') and len(w) > 1:
        sec = w[0]
        continue
    if w[0] == 'END':
        sec = None
        continue
    if sec == 'COMPONENTS' and w[0] == '-' and w[2] in size and ('PLACED' in w or 'FIXED' in w):
        i = w.index('(')
        x, y, o = int(w[i + 1]), int(w[i + 2]), w[i + 4]
        sw, sh = size[w[2]]
        if o in ('E', 'W', 'FE', 'FW'):
            sw, sh = sh, sw
        rects.append((x, y, x + int(sw * unit), y + int(sh * unit)))
    if sec == 'NETS':
        if w[0] == '-':
            net = w[1]
            layer = None
        t = l.replace('(', ' ( ').replace(')', ' ) ').split()
        i = 0
        while i < len(t):
            if t[i] in ('ROUTED', 'NEW', 'FIXED', 'COVER') and i + 1 < len(t):
                layer = t[i + 1]
                pts = []
                i += 2
                continue
            if t[i] == '(' and layer:
                j = t.index(')', i)
                v = t[i + 1:j]
                if t[i - 1] in ('RECT', 'VIRTUAL') or len(v) not in (2, 3) or (v[0] != '*' and not v[0].lstrip('-').isdigit()):
                    i = j + 1
                    continue
                px = pts[-1][0] if (v[0] == '*' and pts) else int(v[0]) if v[0] != '*' else 0
                py = pts[-1][1] if (v[1] == '*' and pts) else int(v[1]) if v[1] != '*' else 0
                pts.append((px, py))
                if len(pts) >= 2:
                    (x1, y1), (x2, y2) = pts[-2], pts[-1]
                    if over(x1, y1, x2, y2):
                        cnt[layer] += 1
                        seglen[layer] += abs(x2 - x1) + abs(y2 - y1)
                        nets_over[layer].add(net)
                i = j + 1
                continue
            i += 1
print('macros placed', len(rects), 'sizes', size)
for k in sorted(cnt):
    print('%s segments %d length %.1f um nets %d' % (k, cnt[k], seglen[k] / unit, len(nets_over[k])))
print('layers with routes over macros:', sorted(cnt))
