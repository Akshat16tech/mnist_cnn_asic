# KLayout batch script: second SRAM window, over transistors inside the macro.
# The SRAM is the one nearest the die origin (same as sram_corner). A 6 x 6 grid of 20 um
# windows inside it is scanned; the window with the most poly polygons is exported.
# Run: klayout -b -r extract3d_sram.py     Output: ~/s_wave/g3d/sram_inner.json
import pya, json, os, hashlib, glob

GL = glob.glob("/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/gds/*.gds")
if len(GL) != 1:
    raise SystemExit("expected one GDS, found %d" % len(GL))
G = GL[0]
OUT = "/home/ak_4682/s_wave/g3d/sram_inner.json"
if os.path.exists(OUT):
    raise SystemExit("output exists")
LAYERS = {"nwell": (64, 20), "diff": (65, 20), "tap": (65, 44), "poly": (66, 20), "licon": (66, 44), "li1": (67, 20),
          "mcon": (67, 44), "met1": (68, 20), "via": (68, 44), "met2": (69, 20), "via2": (69, 44), "met3": (70, 20),
          "via3": (70, 44), "met4": (71, 20), "via4": (71, 44), "met5": (72, 20)}
h = hashlib.sha256()
with open(G, "rb") as f:
    for b in iter(lambda: f.read(1 << 20), b""):
        h.update(b)
gsha = h.hexdigest()[:16]
print("GDS", gsha)
if gsha != "1fcb24d6a591cd39":
    raise SystemExit("GDS hash differs")
ly = pya.Layout()
ly.read(G)
top = ly.top_cell()
dbu = ly.dbu
srams = []
for inst in top.each_inst():
    if "sram" in inst.cell.name:
        b = inst.dbbox()
        srams.append((b.left + b.bottom, inst.cell.name, b))
srams.sort(key=lambda s: s[0])
_, scn, sb = srams[0]
print("sram", scn, sb.left, sb.bottom, sb.right, sb.top)

polyli = ly.find_layer(66, 20)
best = None
N = 6
for i in range(N):
    for j in range(N):
        x0 = sb.left + 20 + i * (sb.width() - 60) / (N - 1)
        y0 = sb.bottom + 20 + j * (sb.height() - 60) / (N - 1)
        box = pya.DBox(x0, y0, x0 + 20, y0 + 20).to_itype(dbu)
        n = (pya.Region(top.begin_shapes_rec_overlapping(polyli, box)) & pya.Region(box)).count()
        print("scan %.2f %.2f poly %d" % (x0, y0, n))
        if best is None or n > best[0]:
            best = (n, x0, y0)
n, x0, y0 = best
win = [round(x0, 3), round(y0, 3), round(x0 + 20, 3), round(y0 + 20, 3)]
print("picked", win, "poly", n)
box = pya.DBox(*win).to_itype(dbu)
res = {"window_um": win, "gds_sha256_16": gsha, "sram": scn, "layers": {}}
for ln, lp in LAYERS.items():
    li = ly.find_layer(*lp)
    reg = pya.Region(top.begin_shapes_rec_overlapping(li, box)) & pya.Region(box)
    reg.merge()
    traps = []
    for poly in reg.each():
        for t in poly.decompose_trapezoids():
            traps.append([[round(p.x * dbu, 4), round(p.y * dbu, 4)] for p in t.each_point()])
    res["layers"][ln] = traps
    print("sram_inner", ln, "polygons", reg.count(), "trapezoids", len(traps))
with open(OUT, "w") as f:
    json.dump(res, f)
print("wrote", OUT, os.path.getsize(OUT))
print("DONE")
