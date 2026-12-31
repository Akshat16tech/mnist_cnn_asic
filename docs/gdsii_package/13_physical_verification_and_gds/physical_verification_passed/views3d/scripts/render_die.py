# Whole-die coarse 3D: die outline, 11 SRAM macro outlines, met4, via4 and met5 (the chip PDN layers).
# usage: python3 render_die.py ZSCALE OUTDIR
import sys, os
import numpy as np
import pyvista as pv
from stack import STACK, TECH, load, prisms
from compose import compose

pv.OFF_SCREEN = True
zs, outdir = float(sys.argv[1]), sys.argv[2]
os.makedirs(outdir + "/raw", exist_ok=True)
d = load("die_coarse")
W, H = d["window_um"][2], d["window_um"][3]
SHA = d["gds_sha256_16"]
Z = {s[0]: s for s in STACK}
BG = "#1b1d22"
tag = "z1" if zs == 1 else "z%g" % zs
zlab = "1:1 (real heights)" if zs == 1 else "heights x%g (exaggerated, x and y real)" % zs
MTOP = Z["met4"][1] + Z["met4"][2]


def parts(explode=0.0):
    out = []
    ex = {"met4": 1, "via4": 2, "met5": 3}
    for ln in ("met4", "via4", "met5"):
        _, z0, t, col, line, st = Z[ln]
        m = prisms(d["layers"][ln], z0 * zs + explode * ex[ln], t * zs)
        out.append((ln, ex[ln] + 1, col, m))
    blocks = pv.MultiBlock()
    for mc in d["macros"]:
        x0, y0, x1, y1 = mc["box"]
        blocks.append(pv.Box(bounds=(x0, x1, y0, y1, 0, MTOP * zs)))
    out.append(("sram", 1, "#4a6fa5", blocks.combine()))
    return out


def scene(items, low=False):
    p = pv.Plotter(off_screen=True, window_size=(1400, 1000))
    p.set_background(BG)
    p.enable_anti_aliasing("ssaa")
    p.add_mesh(pv.Box(bounds=(0, W, 0, H, -0.5 * zs, 0)), color="#3a3f47")
    p.add_mesh(pv.Box(bounds=(0, W, 0, H, -0.5 * zs, 0)).extract_feature_edges(), color="#9a9a9a", line_width=1)
    for ln, st, col, m in items:
        if ln == "sram":
            p.add_mesh(m, color=col, opacity=0.55)
            p.add_mesh(m.extract_feature_edges(), color="#a8c4ff", line_width=1)
        else:
            p.add_mesh(m, color=col, smooth_shading=False, specular=0.2, ambient=0.25)
    c = np.array([W / 2, H / 2, 0])
    r = max(W, H)
    p.camera.focal_point = c
    p.camera.position = c + (np.array([-0.9 * r, -1.5 * r, 0.55 * r]) if low else np.array([-0.9 * r, -1.4 * r, 1.1 * r]))
    p.camera.up = (0, 0, 1)
    p.camera.view_angle = 30
    p.reset_camera()
    p.camera.zoom(1.3)
    return p


def foot():
    return ("Whole die 2084.08 x 2058.56 um from final GDS sha256 %s (layout p119_final_t1550_s2b). "
            "Only met4, via4, met5 and the SRAM outlines are drawn.\n%s. Z scale: %s." % (SHA, TECH, zlab))


note = ("11 SRAM macros (blue) are drawn as\n"
        "outlines only, as blocks up to the met4\n"
        "top. Their insides are not drawn.\n"
        "Standard cells are not drawn at this\n"
        "scale (47,448 cells).\n"
        "met4, via4 and met5 are drawn as they\n"
        "are in the GDS: PDN straps, macro\n"
        "supply connections and any signal\n"
        "routes on met4 (not separated here).")
if zs == 1:
    note += "\nAt 1:1 the 6.63 um stack is 0.3% of\nthe die width, so it looks flat."
stg = {1: "Die and SRAM macro outlines", 2: "met4", 3: "via4 and met5"}
shown_by = {1: set(), 2: {"met4"}, 3: {"met4", "via4", "met5"}}
items = parts()
for s in (1, 2, 3):
    sel = [m for m in items if (m[0] == "sram") or (m[0] in shown_by[s])]
    raw = "%s/raw/die_coarse_%s_stage%d.png" % (outdir, tag, s)
    p = scene(sel)
    p.screenshot(raw)
    p.close()
    compose(raw, "%s/die_coarse_%s_stage%d.png" % (outdir, tag, s), "3D view: whole die, PDN layers and SRAM macros",
            "Stage %d of 3: %s" % (s, stg[s]), foot(), shown_by[s], notes=[note])
gap = 60.0 if zs > 1 else 20.0
raw = "%s/raw/die_coarse_%s_exploded.png" % (outdir, tag)
p = scene(parts(explode=gap), low=True)
p.screenshot(raw)
p.close()
compose(raw, "%s/die_coarse_%s_exploded.png" % (outdir, tag), "3D view: whole die, PDN layers and SRAM macros",
        "Exploded view: met4, via4 and met5 pulled apart by a fixed %g um display gap each" % gap,
        foot(), {"met4", "via4", "met5"}, notes=[note])
print("done die", tag)
