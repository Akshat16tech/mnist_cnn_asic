import sys, re, hashlib, os
rl, lo, lef, deff, dump, inst, keep, gds, gsha, png = sys.argv[1:11]
res = []
def L(ok, t):
    res.append(bool(ok)); print(('PASS ' if ok else 'FAIL ') + t)
R = open(rl).read(); O = open(lo).read(); keep = set(keep.split(','))
vis = re.search(r'^VISIBLE (.*)$', R, re.M); L(vis is not None and set(vis.group(1).split()) == keep, 'render shows exactly %s' % (vis.group(1) if vis else '-'))
L(re.search(r'^DEPTH 1$', R, re.M) is not None, 'render at hierarchy depth 1')
w = [float(v) for v in re.search(r'^WINDOW (\S+) (\S+) (\S+) (\S+)', O, re.M).groups()]
D = open(deff).read(); u = float(re.search(r'UNITS DISTANCE MICRONS (\d+)', D).group(1))
s = D.index('\nSPECIALNETS'); e = D.index('\nEND SPECIALNETS', s); dv = set()
for chunk in D[s:e].split(';'):
    tk = chunk.split()
    if '-' not in tk: continue
    net = tk[tk.index('-') + 1]; last = None
    for j, k in enumerate(tk):
        if k == '(' and j + 2 < len(tk) and all(re.match(r'^(-?\d+|\*)$', z) for z in tk[j + 1:j + 3]):
            last = (last[0] if tk[j + 1] == '*' else int(tk[j + 1]) / u, last[1] if tk[j + 2] == '*' else int(tk[j + 2]) / u) if last else (int(tk[j + 1]) / u, int(tk[j + 2]) / u)
        elif last and k.startswith('via') and w[0] <= last[0] <= w[2] and w[1] <= last[1] <= w[3]:
            dv.add((net, k, round(last[0], 3), round(last[1], 3)))
lv = set((n, k, round(float(x), 3), round(float(y), 3)) for n, k, x, y in re.findall(r'^VIA (\S+) (\S+) (\S+) (\S+)', O, re.M))
L(len(dv) > 0 and dv == lv, 'DEF special-net vias in the window equal the label: %d (%s)' % (len(dv), sorted(dv)))
term = {}
for l in open(dump):
    t = l.split()
    if t[:1] == ['T'] and t[1].replace('\\', '') == inst: term[t[2]] = t[3]
L(term.get('vccd1') == 'VDD' and term.get('vssd1') == 'VSS', 'odb terminals of %s: vccd1 on %s, vssd1 on %s' % (inst, term.get('vccd1'), term.get('vssd1')))
esc = re.escape(inst.replace('[', '\\[').replace(']', '\\]'))
m = re.search(r'^\s*- (?:%s|%s)\s+sky130_sram\S+\s+\+\s+(?:FIXED|PLACED)\s+\(\s*(\S+)\s+(\S+)\s*\)\s+N\b' % (esc, re.escape(inst)), D, re.M)
ox, oy = int(m.group(1)) / u, int(m.group(2)) / u; Lt = open(lef).read(); rings = []
for pm in re.finditer(r'^\s*PIN\s+(vccd1|vssd1)\s*$(.*?)^\s*END\s+\1\s*$', Lt, re.S | re.M):
    lay = None
    for line in pm.group(2).splitlines():
        a = re.match(r'\s*LAYER\s+(\S+)', line); b = re.match(r'\s*RECT\s+([\d.-]+)\s+([\d.-]+)\s+([\d.-]+)\s+([\d.-]+)', line)
        if a: lay = a.group(1)
        if b:
            r = [float(v) for v in b.groups()]; rings.append((pm.group(1), lay, ox + r[0], oy + r[1], ox + r[2], oy + r[3]))
MW, MH = map(float, re.search(r'SIZE\s+([\d.]+)\s+BY\s+([\d.]+)', Lt).groups())
inside = [v for v in sorted(dv) if ox <= v[2] <= ox + MW and oy <= v[3] <= oy + MH]; outside = [v for v in sorted(dv) if v not in inside]
ll = set((n, k, round(float(x), 3), round(float(y), 3)) for n, k, x, y in re.findall(r'^LANDING (\S+) (\S+) (\S+) (\S+)', O, re.M))
L(set(inside) == ll and set(v[0] for v in inside) == {'VDD', 'VSS'}, 'vias inside the macro outline equal the labelled landings, both nets present: %s' % inside)
L(all(not (ox <= v[2] <= ox + MW and oy <= v[3] <= oy + MH) for v in outside), '%d other vias all lie outside the macro outline (block grid)' % len(outside))
for net, k, x, y in inside:
    pin = 'vccd1' if net == 'VDD' else 'vssd1'
    hit = [r for r in rings if r[0] == pin and r[2] - 0.01 <= x <= r[4] + 0.01 and r[3] - 0.01 <= y <= r[5] + 0.01]
    L(len(hit) > 0, '%s via %s at (%.3f, %.3f) lies on the %s ring: %s' % (net, k, x, y, pin, ['%s %.2f..%.2f, %.2f..%.2f' % (h[1], h[2], h[4], h[3], h[5]) for h in hit][:2]))
L(hashlib.sha256(open(gds, 'rb').read()).hexdigest()[:16] == gsha, 'GDS sha256 record %s' % gsha)
for p in (rl, lo, lef, deff, png): print('md5 %s %s' % (hashlib.md5(open(p, 'rb').read()).hexdigest(), p))
print('md5 %s check_crop3.py' % hashlib.md5(open(os.path.abspath(__file__), 'rb').read()).hexdigest())
nf = res.count(False); print('RESULT %s pass %d fail %d' % ('PASS' if nf == 0 else 'FAIL', res.count(True), nf))
