import os, pya
ly = pya.Layout(); ly.read(os.environ['GDS']); top = ly.top_cell(); dbu = ly.dbu
def shapes(li, box):
    it = top.begin_shapes_rec_touching(li, box.to_itype(dbu)); out = []
    while not it.at_end():
        sh = it.shape(); b = sh.bbox().transformed(it.trans())
        out.append((b.left * dbu, b.bottom * dbu, b.right * dbu, b.top * dbu, sh.text_string if sh.is_text() else ''))
        it.next()
    return out
print('TOP', top.name, 'dbu', dbu)
W = pya.DBox(339.92, 2009.52, 370.32, 2026.96)
for li in ly.layer_indexes():
    n = len(shapes(li, W))
    if n:
        print('WINDOW %s %d' % (ly.get_info(li), n))
for x, y in ((348.5, 2024.0), (345.5, 2023.0), (347.0, 2019.0), (347.3, 2013.0)):
    print('POINT %.1f %.1f' % (x, y))
    B = pya.DBox(x - 0.8, y - 0.8, x + 0.8, y + 0.8)
    for li in ly.layer_indexes():
        s = shapes(li, B)
        if s:
            ex = '; '.join('%.3f %.3f %.3f %.3f%s' % (a, b, c, d, (' text ' + t) if t else '') for a, b, c, d, t in s[:3])
            print('  %s n %d: %s' % (ly.get_info(li), len(s), ex))
print('Q1 DONE')
