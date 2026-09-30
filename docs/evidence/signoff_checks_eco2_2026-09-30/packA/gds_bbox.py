import pya
ly = pya.Layout(); ly.read(gds); top = ly.top_cells()[0]; lim = 2200.001
print("   dbu", ly.dbu, "top", top.name, "bbox", top.dbbox())
n = 0
for inst in top.each_inst():
    b = inst.dbbox()
    if b.right > lim or b.top > lim or b.left < -0.001 or b.bottom < -0.001:
        n += 1
        if n <= 8: print("   inst outside:", inst.cell.name, b, inst.dcplx_trans)
print("   top-level instances outside the die:", n, "of", top.child_instances())
for li in ly.layer_indexes():
    try: b = top.dbbox(li)
    except Exception: b = top.dbbox_per_layer(li)
    if not b.empty() and (b.right > lim or b.top > lim or b.left < -0.001 or b.bottom < -0.001):
        print("   layer outside:", ly.get_info(li), b)
m = 0
for li in ly.layer_indexes():
    for s in top.shapes(li).each():
        b = s.dbbox()
        if b.right > lim or b.top > lim or b.left < -0.001 or b.bottom < -0.001:
            m += 1
            if m <= 5: print("   shape outside:", ly.get_info(li), b)
print("   top-level shapes outside the die:", m)
