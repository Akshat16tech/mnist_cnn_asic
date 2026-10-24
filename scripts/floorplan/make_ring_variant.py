#!/usr/bin/env python3
"""Write pnr/openlane/config_ring_c<C>.json: config.json with the 11 SRAMs in a ring and the logic in the middle.

    python3 make_ring_variant.py CHANNEL [--edge E] [--write]

Slots (4 per die side, 12 for 11 macros): feature banks 0-3 up the west edge, 4-7 up the east edge,
weight banks 0 and 1 along the south edge between them, the image buffer on the north edge, and
the north slot next to it left empty for the I/O pins, which all move to the north edge
(pin_order_ring_n.cfg). Every macro turns its write port to the die edge and its read port
(addr1, csb1, clk1, dout1) to the logic: west column N (top macro FS), east column FN (top
macro S), south row N, north row FS, so the S side with din0 faces the die edge on the top and
bottom macros and dout1 never does. CHANNEL is the gap between neighbouring
macros, E (default 40) the gap to the core edge. x snaps to the 0.46 um site, y to the 2.72 um
row. Macro rows are moved up by the smallest number of rows (up to 14, one strap pitch) at which
no met5 strap only partly covers an SRAM power ring, and the core height follows (the PDN-0110 case of
2026-10-24). The screen is a model; the PDN step decides. Changes DIE_AREA, CORE_AREA, MACROS and FP_PIN_ORDER_CFG only.
"""
import json, math, os, sys

SITE_X, ROW_Y = 0.46, 2.72
SLACK_ROWS = 14
MW, MH = 455.3, 446.46
SRC = "pnr/openlane/config.json"
PDN_REF = "pnr/openlane/runs/p83_19ns_axireg/resolved.json"
PIN_FILE, PIN_TEXT = "pnr/openlane/pin_order_ring_n.cfg", "#N\n.*\n"
M = "sky130_sram_1kbyte_1rw1r_8x1024_8"

def snap(v, g, up=False):
    n = v / g; n = math.ceil(n - 1e-9) if up else math.floor(n + 1e-9)
    return round(n * g, 2)

def main():
    argv = sys.argv[1:]; write = "--write" in argv; argv = [a for a in argv if a != "--write"]
    e = 40.0; shifts = {}
    if "--edge" in argv: i = argv.index("--edge"); e = float(argv[i + 1]); del argv[i:i + 2]
    if len(argv) != 1: sys.exit(__doc__)
    ch = float(argv[0])
    c = json.load(open(SRC))
    if c["DIE_AREA"] != [0, 0, 2200, 2200]: sys.exit(f"STOP: {SRC} DIE_AREA is {c['DIE_AREA']}")
    oc = c["CORE_AREA"]; cx0, cy0 = oc[0], oc[1]; rx, ry = 2200 - oc[2], 2200 - oc[3]
    inst = c["MACROS"][M]["instances"]
    want = [f"u_feat_buf.g_sram[{k}].u_sram" for k in range(8)] + ["u_weight_buf.g_sram[0].u_sram", "u_weight_buf.g_sram[1].u_sram", "u_img_buf.u_sram"]
    if sorted(inst) != sorted(want): sys.exit(f"STOP: macro instances differ from the expected 11: {sorted(inst)}")
    cw = snap(4 * MW + 3 * ch + 2 * e + 4 * SITE_X, SITE_X, up=True); chh = snap(4 * MH + 3 * ch + 2 * e + SLACK_ROWS * ROW_Y, ROW_Y, up=True)  # upper bound; set from the chosen rows below
    cx1, cy1 = round(cx0 + cw, 2), round(cy0 + chh, 2)
    W, H = round(cx1 + rx, 2), round(cy1 + ry, 2)
    xw = snap(cx0 + e, SITE_X, up=True); xe = snap(cx1 - e - MW, SITE_X)
    xm1 = snap(xw + MW + ch, SITE_X, up=True); xm2 = snap(xm1 + MW + ch, SITE_X, up=True)
    if xm2 + MW + ch > xe + 0.01: sys.exit(f"STOP: the middle slots do not fit between the columns at channel {ch:g}")
    ref = json.load(open(PDN_REF)) if os.path.exists(PDN_REF) else {}
    pv = []
    for k in ("FP_PDN_HWIDTH", "FP_PDN_HSPACING", "FP_PDN_HPITCH", "FP_PDN_HOFFSET"):
        v = c.get(k, ref.get(k))
        if v is None: sys.exit(f"STOP: {k} is in neither {SRC} nor {PDN_REF}")
        pv.append(float(v))
    hw, hs, hp, ho = pv
    def screen(B):
        parts = []
        for lo, hi, side in [(B + 4.76, B + 6.5, "south"), (B + MH - 6.5, B + MH - 4.76, "north")]:
            for j in range(int((chh + 10) / hp) + 2):
                c0 = cy0 + ho + j * hp
                for net, a, b in (("VDD", c0 - hw / 2, c0 + hw / 2), ("VSS", c0 + hw / 2 + hs, c0 + hw / 2 + hs + hw)):
                    ov = min(hi, b) - max(lo, a)
                    if 0 < ov < 1.74 - 1e-6: parts.append(f"{side} ring {net} {ov:.2f} um")
        return parts
    base = []; y = cy0 + e
    for k in range(4): ny = snap(y, ROW_Y, up=True); base.append(ny); y = ny + MH + ch
    best = None
    import itertools
    for sh in itertools.product(range(SLACK_ROWS + 1), repeat=4):
        if any(sh[k + 1] < sh[k] for k in range(3)): continue
        ys_t = [round(base[k] + sh[k] * ROW_Y, 2) for k in range(4)]
        if all(not screen(B) for B in ys_t):
            if best is None or sum(sh) < sum(best[0]): best = (sh, ys_t)
    if best is None: sys.exit("STOP: no row positions within the slack pass the strap screen")
    shifts = dict(enumerate(best[0], 1)); ys = best[1]
    chh = snap(ys[3] + MH + e - cy0, ROW_Y, up=True); cy1 = round(cy0 + chh, 2); H = round(cy1 + ry, 2)
    if ys[0] - cy0 < e - 0.01 or cy1 - (ys[3] + MH) < e - 0.01: sys.exit(f"STOP: an edge margin is under {e:g} um")
    if any(ys[k + 1] - (ys[k] + MH) < ch - 0.01 for k in range(3)): sys.exit(f"STOP: a row gap is under {ch:g} um")
    place = {}
    for k in range(4):
        place[f"u_feat_buf.g_sram[{k}].u_sram"] = ([xw, ys[k]], "FS" if k == 3 else "N")
        place[f"u_feat_buf.g_sram[{k + 4}].u_sram"] = ([xe, ys[k]], "S" if k == 3 else "FN")
    place["u_weight_buf.g_sram[0].u_sram"] = ([xm1, ys[0]], "N")
    place["u_weight_buf.g_sram[1].u_sram"] = ([xm2, ys[0]], "N")
    place["u_img_buf.u_sram"] = ([xm2, ys[3]], "FS")
    boxes = {n: (p[0], p[1], p[0] + MW, p[1] + MH) for n, (p, o) in place.items()}
    for n, (x0, y0, x1, y1) in boxes.items():
        if x0 < cx0 - 0.01 or y0 < cy0 - 0.01 or x1 > cx1 + 0.01 or y1 > cy1 + 0.01: sys.exit(f"STOP: {n} leaves the core")
        for m, (a0, b0, a1, b1) in boxes.items():
            if m <= n: continue
            if max(a0 - x1, x0 - a1, b0 - y1, y0 - b1) < ch - 0.01: sys.exit(f"STOP: {n} and {m} closer than {ch:g} um")
    clean = 0
    for k, B in enumerate(ys, 1):
        parts = screen(B); clean += not parts
        print(f"row {k} y {B}: met5 strap partly on the ring: {', '.join(parts) if parts else 'none'} (shift {shifts[k]} rows)")
    for n in want: inst[n]["location"], inst[n]["orientation"] = place[n]
    c["DIE_AREA"] = [0, 0, W, H]; c["CORE_AREA"] = [cx0, cy0, cx1, cy1]
    c["FP_PIN_ORDER_CFG"] = "dir::" + os.path.basename(PIN_FILE)
    c["_COMMENT_RING_VARIANT"] = (f"Stage 2.6 ring floorplan: config.json with the 11 SRAMs on the die edges (write port out, read port in), "
                                  f"logic in the middle, all pins on the north edge, channel {ch:g} um, edge {e:g} um"
                                  f", row shifts {','.join(f'{r}:{n}' for r, n in sorted(shifts.items()))}; "
                                  f"written by scripts/floorplan/make_ring_variant.py; every other key as in config.json.")
    core = cw * chh; free = core - 11 * MW * MH
    print(f"die {W:g} x {H:g} ({W * H / 1e6:.3f} mm2, {(1 - W * H / 4.84e6) * 100:.1f} % under 2200 x 2200); core {cx0} {cy0} {cx1} {cy1}; "
          f"free {free / 1e6:.3f} mm2, std util at 298,576 um2 {298576 / free * 100:.1f} %")
    print(f"columns x {xw} / {xe}; middle x {xm1} / {xm2}; rows y {ys}; centre {xe - (xw + MW):.2f} x {ys[3] - (ys[0] + MH):.2f} um")
    for n in want: print(f"  {n:32s} {place[n][0]} {place[n][1]}")
    out = f"pnr/openlane/config_ring_c{ch:g}.json"
    if not write: print(f"dry run; {clean} of 4 rows clean; would write {out}"); return
    if clean != 4: sys.exit("STOP: a row fails the strap screen; nothing written")
    if os.path.exists(out): sys.exit(f"STOP: {out} exists")
    if os.path.exists(PIN_FILE):
        if open(PIN_FILE).read() != PIN_TEXT: sys.exit(f"STOP: {PIN_FILE} exists with other content")
    else:
        open(PIN_FILE, "w").write(PIN_TEXT)
    json.dump(c, open(out, "w"), indent=4); open(out, "a").write("\n")
    back = json.load(open(out)); src = json.load(open(SRC))
    print(f"wrote {out} and {PIN_FILE}; keys that differ from config.json: {sorted(k for k in set(src) | set(back) if src.get(k) != back.get(k))}")

if __name__ == "__main__":
    main()
