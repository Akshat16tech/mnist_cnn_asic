# KLayout batch script: cuts real shapes out of the GDS of record for the 3D views.
# Run: klayout -b -r extract3d.py     Output: ~/s_wave/g3d/<window>.json
# Each layer is clipped to the window, merged, and split into trapezoids (4 points each, in um).
import pya, json, os, hashlib, glob

GL = glob.glob("/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/gds/*.gds")
if len(GL) != 1:
    raise SystemExit("expected one GDS, found %d" % len(GL))
G = GL[0]
print("file", G)
OUT = "/home/ak_4682/s_wave/g3d"
LAYERS = {"nwell": (64, 20), "diff": (65, 20), "tap": (65, 44), "poly": (66, 20), "licon": (66, 44), "li1": (67, 20),
          "mcon": (67, 44), "met1": (68, 20), "via": (68, 44), "met2": (69, 20), "via2": (69, 44), "met3": (70, 20),
          "via3": (70, 44), "met4": (71, 20), "via4": (71, 44), "met5": (72, 20)}
WINDOWS = {
    "w30_acc7": ((1112.92, 1389.88, 1142.92, 1419.88), list(LAYERS)),
    "sram_corner": ("auto", list(LAYERS)),
    "die_coarse": (None, ["met4", "via4", "met5"]),
}

h = hashlib.sha256()
with open(G, "rb") as f:
    for b in iter(lambda: f.read(1 << 20), b""):
        h.update(b)
gsha = h.hexdigest()[:16]
print("GDS", gsha)
if gsha != "1fcb24d6a591cd39":
    raise SystemExit("GDS hash differs")
os.makedirs(OUT, exist_ok=True)
ly = pya.Layout()
ly.read(G)
top = ly.top_cell()
dbu = ly.dbu
die = top.dbbox()
print("die um", die.left, die.bottom, die.right, die.top)

# SRAM corner window: 40 um square over the lower-left corner of the SRAM nearest the die origin,
# 10 um outside the macro edge and 30 um inside it.
srams = []
for inst in top.each_inst():
    if "sram" in inst.cell.name:
        b = inst.dbbox()
        srams.append((b.left + b.bottom, inst.cell.name, b))
if not srams:
    raise SystemExit("no SRAM instances found")
srams.sort(key=lambda s: s[0])
_, scn, sb = srams[0]
print("sram corner from", scn, sb.left, sb.bottom, sb.right, sb.top)
WINDOWS["sram_corner"] = ((sb.left - 10, sb.bottom - 10, sb.left + 30, sb.bottom + 30), list(LAYERS))

for name, (win, names) in WINDOWS.items():
    if win is None:
        box = top.bbox()
        winum = [die.left, die.bottom, die.right, die.top]
    else:
        box = pya.DBox(*win).to_itype(dbu)
        winum = list(win)
    res = {"window_um": winum, "gds_sha256_16": gsha, "layers": {}}
    for ln in names:
        li = ly.find_layer(*LAYERS[ln])
        if li is None:
            res["layers"][ln] = []
            continue
        reg = pya.Region(top.begin_shapes_rec_overlapping(li, box)) & pya.Region(box)
        reg.merge()
        traps = []
        for poly in reg.each():
            for t in poly.decompose_trapezoids():
                traps.append([[round(p.x * dbu, 4), round(p.y * dbu, 4)] for p in t.each_point()])
        res["layers"][ln] = traps
        print(name, ln, "polygons", reg.count(), "trapezoids", len(traps))
    if name == "die_coarse":
        macros = []
        for inst in top.each_inst():
            cn = inst.cell.name
            if "sram" in cn:
                b = inst.dbbox()
                macros.append({"cell": cn, "box": [b.left, b.bottom, b.right, b.top]})
        res["macros"] = macros
        print(name, "macros", len(macros))
    p = os.path.join(OUT, name + ".json")
    with open(p, "w") as f:
        json.dump(res, f)
    print("wrote", p, os.path.getsize(p))
print("DONE")
