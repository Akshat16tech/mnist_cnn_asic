import re, sys
xml, deff, lef = sys.argv[1:4]
t = open(xml).read()
for n, d in re.findall(r'<category>\s*<name>([^<]*)</name>\s*<description>([^<]*)</description>', t):
    if 'm2.x' in n:
        print('category', n, '|', d)
items = re.findall(r'<item>(.*?)</item>', t, re.S)
print('items', len(items))
boxes = []
for it in items:
    c = re.search(r'<category>([^<]*)</category>', it).group(1)
    for v in re.findall(r'<value>([^<]*)</value>', it):
        nums = [float(x) for x in re.findall(r'-?\d+(?:\.\d+)?', v.split(':', 1)[-1])]
        xs = nums[0::2]
        ys = nums[1::2]
        b = (min(xs), min(ys), max(xs), max(ys))
        boxes.append(b)
        print('item', c, v[:200])
        print('bbox_um %.3f %.3f %.3f %.3f size %.3f x %.3f' % (b[0], b[1], b[2], b[3], b[2] - b[0], b[3] - b[1]))
lt = open(lef).read()
mm = re.search(r'MACRO\s+(\S+).*?SIZE\s+([\d.]+)\s+BY\s+([\d.]+)', lt, re.S)
mname, mw, mh = mm.group(1), float(mm.group(2)), float(mm.group(3))
print('macro', mname, 'size', mw, mh)
U = 1000.0
MG = 1.0
def hit(a, bx):
    return a[0] <= bx[2] + MG and a[2] >= bx[0] - MG and a[1] <= bx[3] + MG and a[3] >= bx[1] - MG
near = []
sec = ''
buf = ''
nhits = 0
pt = re.compile(r'^\s*-\s+(\S+)\s+(\S+).*?\+\s+(?:PLACED|FIXED)\s+\(\s*(-?\d+)\s+(-?\d+)\s*\)\s+(\w+)')
for line in open(deff):
    s = line.strip()
    if s.startswith('UNITS DISTANCE MICRONS'):
        U = float(s.split()[3])
    if s.startswith('COMPONENTS '):
        sec = 'C'
        continue
    if s.startswith('SPECIALNETS '):
        sec = 'S'
        continue
    if s.startswith('NETS '):
        sec = 'N'
        continue
    if s.startswith('END '):
        sec = ''
        buf = ''
        continue
    if sec == 'C':
        m = pt.match(line)
        if m:
            x, y = int(m.group(3)) / U, int(m.group(4)) / U
            if m.group(2) == mname:
                w, h = (mw, mh) if m.group(5) in ('N', 'S', 'FN', 'FS') else (mh, mw)
                a = (x, y, x + w, y + h)
                for b in boxes:
                    if hit(a, b):
                        print('inside_macro', m.group(1), m.group(5), 'bbox %.2f %.2f %.2f %.2f' % a)
            for b in boxes:
                dd = abs(x - b[0]) + abs(y - b[1])
                if dd < 15:
                    near.append((dd, m.group(1), m.group(2), x, y, m.group(5)))
    if sec in ('N', 'S'):
        buf += ' ' + s
        if s.endswith(';'):
            toks = buf.replace('(', ' ( ').replace(')', ' ) ').split()
            buf = ''
            if len(toks) < 2:
                continue
            net = toks[1]
            layer = None
            prev = None
            i = 2
            while i < len(toks):
                k = toks[i]
                if k in ('ROUTED', 'NEW', 'FIXED', 'COVER') and i + 1 < len(toks):
                    layer = toks[i + 1]
                    prev = None
                    i += 2
                    continue
                if k == 'RECT' and prev and i + 5 < len(toks):
                    r = [float(z) / U for z in toks[i + 2:i + 6]]
                    a = (prev[0] + r[0], prev[1] + r[1], prev[0] + r[2], prev[1] + r[3])
                    for b in boxes:
                        if layer == 'met2' and hit(a, b):
                            print('def_rect', net, layer, 'bbox %.3f %.3f %.3f %.3f' % a)
                            nhits += 1
                    i += 7
                    continue
                if k == '(' and layer is None:
                    i += 1
                    continue
                if k == '(' and i + 2 < len(toks) and (prev or toks[i + 1] not in ('*',)) and (prev or toks[i + 2] not in ('*',)):
                    xs, ys = toks[i + 1], toks[i + 2]
                    x = prev[0] if xs == '*' else float(xs) / U
                    y = prev[1] if ys == '*' else float(ys) / U
                    if prev and layer == 'met2':
                        a = (min(x, prev[0]), min(y, prev[1]), max(x, prev[0]), max(y, prev[1]))
                        for b in boxes:
                            if hit(a, b):
                                print('def_seg', net, layer, 'from %.3f %.3f to %.3f %.3f' % (prev[0], prev[1], x, y))
                                nhits += 1
                    prev = (x, y)
                    j = i + 3
                    while j < len(toks) and toks[j] == ')':
                        j += 1
                    while j < len(toks) and toks[j] not in (')',):
                        if toks[j].lstrip('-').isdigit():
                            j += 1
                            continue
                        break
                    if j < len(toks) and toks[j] == ')':
                        j += 1
                    if j < len(toks) and toks[j] not in ('(', ';', '+', 'NEW', 'RECT', 'VIRTUAL'):
                        for b in boxes:
                            if hit((x, y, x, y), b):
                                print('def_via', net, toks[j], 'at %.3f %.3f layer %s' % (x, y, layer))
                                nhits += 1
                    i = j
                    continue
                i += 1
print('def_met2_hits', nhits)
for n in sorted(near)[:8]:
    print('near_comp d=%.2f %s %s at %.3f %.3f %s' % n)
