# LEF-to-GDS pin check: every LEF pin has a same-name label on the same metal, on a pin shape overlapping the LEF rect.
import re, os, pya
lef = open(os.environ['LEF']).read()
pins = {}
for m in re.finditer(r'PIN (\S+)(.*?)END \1', lef, re.S):
    name, body = m.group(1), m.group(2)
    if 'USE POWER' in body or 'USE GROUND' in body: continue
    lay = None; rects = []
    for l in body.splitlines():
        t = l.split()
        if t[:1] == ['LAYER']: lay = t[1]
        if t[:1] == ['RECT'] and lay: rects.append((lay, [float(x) for x in t[1:5]]))
    pins[name] = rects
L = {'met1': 68, 'met2': 69, 'met3': 70, 'met4': 71, 'met5': 72}
ly = pya.Layout(); ly.read(os.environ['GDS']); top = ly.top_cell(); dbu = ly.dbu
ok, bad = 0, []
for name, rects in pins.items():
    hit = False
    for lay, (x1, y1, x2, y2) in rects:
        if lay not in L: continue
        box = pya.Box(int(x1 / dbu), int(y1 / dbu), int(x2 / dbu), int(y2 / dbu))
        pin_l = ly.find_layer(L[lay], 16); lab_l = ly.find_layer(L[lay], 5)
        shapes_ok = pin_l is not None and any(s.box.overlaps(box) or s.box.inside(box) for s in top.shapes(pin_l).each_overlapping(box))
        labels = [s.text.string for s in top.shapes(lab_l).each() if s.is_text() and box.contains(s.text.trans.disp.to_p())] if lab_l is not None else []
        if shapes_ok and name in labels: hit = True; break
    if hit: ok += 1
    else: bad.append((name, rects[:1]))
print('LEF signal pins', len(pins), 'matched', ok, 'unmatched', len(bad))
for b in bad[:10]: print('UNMATCHED', b)
