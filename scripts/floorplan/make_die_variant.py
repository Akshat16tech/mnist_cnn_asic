#!/usr/bin/env python3
"""Write pnr/openlane/config_die<W>x<H>.json: config.json with a smaller die, same macro grid.

    python3 make_die_variant.py WIDTH HEIGHT [--edge E] [--row-shift R:N[,R:N]] [--write]

Changes DIE_AREA, CORE_AREA and the 11 macro locations, nothing else. The 3 x 4 macro grid
keeps its slots and orientations and is packed against the south, north and east core edges
with 40 um channels (twice FP_MACRO_*_HALO 20) both ways and an edge margin of at least E um
(default 40; 24.48 at 2,020 um left a 15 um met4 channel the PDN could not repair, PDN-0179);
the logic keeps the west strip, where all pins are. --row-shift moves macro row R (1 = south)
by N rows of 2.72 um after packing; the 40 um gaps are checked again afterwards. Each row is
screened for a met5 strap that only partly covers the macro power ring 4.76 um inside its
edge (the PDN-0110 seen at 1,650 x 2,060, where the overlap was 0.27 um); the screen is a
model, the PDN step decides. x snaps to the 0.46 um site
and y to the 2.72 um row, as on the 2,200 um die. Stops if anything overlaps, leaves the
core or ends up closer than 40 um to another macro.
"""
import json, math, os, sys

SITE_X, ROW_Y = 0.46, 2.72
MW, MH = 455.3, 446.46
SRC = "pnr/openlane/config.json"
PDN_REF = "pnr/openlane/runs/p83_19ns_axireg/resolved.json"

def snap(v, g, up=False):
    n = v / g; n = math.ceil(n - 1e-9) if up else math.floor(n + 1e-9)
    return round(n * g, 2)

def main():
    argv = sys.argv[1:]; write = "--write" in argv; argv = [a for a in argv if a != "--write"]
    emin = 40.0
    if "--edge" in argv: i = argv.index("--edge"); emin = float(argv[i + 1]); del argv[i:i + 2]
    shifts = {}
    if "--row-shift" in argv:
        i = argv.index("--row-shift")
        for t in argv[i + 1].split(","):
            r, n = t.split(":"); shifts[int(r)] = int(n)
        del argv[i:i + 2]
    args = argv
    W, H = float(args[0]), float(args[1])
    c = json.load(open(SRC))
    if c["DIE_AREA"] != [0, 0, 2200, 2200]: sys.exit(f"error: {SRC} DIE_AREA is {c['DIE_AREA']}, expected the 2,200 um die")
    oc = c["CORE_AREA"]; old_xmax = oc[2]
    halo = (c["FP_MACRO_HORIZONTAL_HALO"], c["FP_MACRO_VERTICAL_HALO"])
    if halo != (20, 20): sys.exit(f"error: macro halo is {halo}, this script assumes 20 / 20")
    cx0, cy0 = oc[0], oc[1]
    cx1 = round(cx0 + snap((W - (2200 - oc[2])) - cx0, SITE_X), 2)
    cy1 = round(cy0 + snap((H - (2200 - oc[3])) - cy0, ROW_Y), 2)
    inst = c["MACROS"]["sky130_sram_1kbyte_1rw1r_8x1024_8"]["instances"]
    if len(inst) != 11: sys.exit(f"error: {len(inst)} macro instances, expected 11")
    xs = sorted({p["location"][0] for p in inst.values()}); ys = sorted({p["location"][1] for p in inst.values()})
    if len(xs) != 3 or len(ys) != 4: sys.exit(f"error: macro grid is {len(xs)} x {len(ys)}, expected 3 x 4")
    ch = 2 * halo[1]; edge = ((cy1 - cy0) - 4 * MH - 3 * ch) / 2
    if edge < emin:
        need = 4 * MH + 3 * ch + 2 * emin + (cy0 - 0) + (2200 - oc[3])
        sys.exit(f"error: height {H:g} leaves {edge:.2f} um at the core edges with {ch} um channels; need {emin:g}, so a die height of at least {need:.2f} um")
    newy, y = {}, cy0 + edge
    for old in ys:
        ny = snap(y, ROW_Y, up=True); newy[old] = ny; y = ny + MH + ch
    m = newy[ys[0]] - cy0
    for r, n in shifts.items():
        if r not in (1, 2, 3, 4): sys.exit(f"error: row {r} in --row-shift; rows are 1 to 4")
        newy[ys[r - 1]] = round(newy[ys[r - 1]] + n * ROW_Y, 2)
    ry = [newy[y] for y in ys]
    if ry[0] - cy0 < emin - 0.01 or cy1 - (ry[3] + MH) < emin - 0.01: sys.exit(f"error: after --row-shift an edge margin is under {emin:g} um")
    if any(ry[i + 1] - (ry[i] + MH) < ch - 0.01 for i in range(3)): sys.exit(f"error: after --row-shift a row gap is under {ch} um")
    newx, x = {}, cx1 - m - MW
    for old in reversed(xs):
        nx = snap(x, SITE_X); newx[old] = nx; x = nx - ch - MW
    dx = round(xs[-1] - newx[xs[-1]], 2)
    boxes = {}
    for n, p in inst.items():
        x, yv = newx[p["location"][0]], newy[p["location"][1]]
        p["location"] = [x, yv]; boxes[n] = (x, yv, x + MW, yv + MH)
    for n, (x0, y0, x1, y1) in boxes.items():
        if x0 < cx0 or y0 < cy0 or x1 > cx1 or y1 > cy1: sys.exit(f"error: {n} leaves the core")
        for m, (a0, b0, a1, b1) in boxes.items():
            if m <= n: continue
            gx = max(a0 - x1, x0 - a1); gy = max(b0 - y1, y0 - b1)
            if max(gx, gy) < ch - 0.01: sys.exit(f"error: {n} and {m} are {max(gx, gy):.2f} um apart, under {ch}")
    ref = json.load(open(PDN_REF)) if os.path.exists(PDN_REF) else {}
    pv = []
    for k in ("FP_PDN_HWIDTH", "FP_PDN_HSPACING", "FP_PDN_HPITCH", "FP_PDN_HOFFSET"):
        v = c.get(k, ref.get(k))
        if v is None: sys.exit(f"error: {k} is in neither {SRC} nor {PDN_REF}")
        pv.append(float(v))
    hw, hs, hp, ho = pv
    print(f"met5 straps: width {hw:g}, spacing {hs:g}, pitch {hp:g}, offset {ho:g} (keys not in {SRC} taken from {PDN_REF})")
    for k, old in enumerate(ys, 1):
        B = newy[old]; parts = []
        for lo, hi, e in [(B + 4.76, B + 6.5, "south"), (B + MH - 6.5, B + MH - 4.76, "north")]:
            for j in range(int((cy1 - cy0) / hp) + 2):
                c0 = cy0 + ho + j * hp
                for net, a, b in (("VDD", c0 - hw / 2, c0 + hw / 2), ("VSS", c0 + hw / 2 + hs, c0 + hw / 2 + hs + hw)):
                    ov = min(hi, b) - max(lo, a)
                    if 0 < ov < 1.74 - 1e-6: parts.append(f"{e} ring {net} {ov:.2f} um")
        print(f"row {k} y {B}: met5 strap partly on the ring: {', '.join(parts) if parts else 'none'}")
    c["DIE_AREA"] = [0, 0, int(W) if W.is_integer() else W, int(H) if H.is_integer() else H]
    c["CORE_AREA"] = [cx0, cy0, cx1, cy1]
    c["_COMMENT_DIE_VARIANT"] = (f"Stage 2.6 die point: config.json with DIE_AREA {W:g} x {H:g}, CORE_AREA and the macro "
                                 f"locations moved by make_die_variant.py (macro grid packed east with {ch} um channels both ways, edge margin at least {emin:g} um"
                                 f"{(', row shift ' + ','.join(f'{r}:{n}' for r, n in sorted(shifts.items()))) if shifts else ''}); "
                                 f"every other key as in config.json.")
    core = (cx1 - cx0) * (cy1 - cy0); free = core - 11 * MW * MH
    print(f"die {W:g} x {H:g}; core {cx0} {cy0} {cx1} {cy1} ({core/1e6:.3f} mm2, free {free/1e6:.3f} mm2, std util at 298,576 um2 {298576/free*100:.1f} %)")
    print(f"columns x {xs} -> {[newx[x] for x in xs]} (shift {dx}); west strip {newx[xs[0]] - cx0:.2f} um")
    print(f"rows y {ys} -> {[newy[y] for y in ys]}; edge margins {newy[ys[0]] - cy0:.2f} / {cy1 - (newy[ys[-1]] + MH):.2f} um")
    out = f"pnr/openlane/config_die{W:g}x{H:g}.json"
    if not write: print(f"dry run; would write {out}"); return
    if os.path.exists(out): sys.exit(f"error: {out} exists")
    json.dump(c, open(out, "w"), indent=4); open(out, "a").write("\n")
    back = json.load(open(out)); src = json.load(open(SRC))
    diff = sorted(k for k in set(src) | set(back) if src.get(k) != back.get(k))
    print(f"wrote {out}; keys that differ from config.json: {diff}")

if __name__ == "__main__":
    main()
