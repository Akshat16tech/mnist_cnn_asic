# Stills for one clipped window: cumulative build stages, then an exploded view.
# usage: python3 render_window.py NAME ZSCALE OUTDIR "TITLE" "NOTE"
import sys, os
import numpy as np
import pyvista as pv
from stack import STACK, STAGES, TECH, load, prisms
from compose import compose

pv.OFF_SCREEN = True
name, zs, outdir, title = sys.argv[1], float(sys.argv[2]), sys.argv[3], sys.argv[4]
note = sys.argv[5] if len(sys.argv) > 5 else ""
os.makedirs(outdir + "/raw", exist_ok=True)
d = load(name)
wx0, wy0, wx1, wy1 = d["window_um"]
W, H = wx1 - wx0, wy1 - wy0
SHA = d["gds_sha256_16"]
BG = "#1b1d22"
zlab = "1:1 (real heights)" if zs == 1 else "heights x%g (exaggerated, x and y real)" % zs
tag = "z1" if zs == 1 else "z%g" % zs
ztop = 6.6311 * zs
present = {s[0] for s in STACK if d["layers"].get(s[0])}


def meshes(explode=0.0):
    out = []
    for i, (ln, z0, t, col, line, st) in enumerate(STACK):
        m = prisms(d["layers"].get(ln, []), z0 * zs + explode * i, t * zs, wx0, wy0)
        if m is not None:
            out.append((ln, st, col, m))
    return out


def scene(items, zt, low=False):
    p = pv.Plotter(off_screen=True, window_size=(1400, 1000))
    p.set_background(BG)
    p.enable_anti_aliasing("ssaa")
    for ln, st, col, m in items:
        p.add_mesh(m, color=col, smooth_shading=False, specular=0.25, ambient=0.25)
    p.add_mesh(pv.Box(bounds=(0, W, 0, H, -0.02, 0)).extract_feature_edges(), color="#707070", line_width=1)
    c = np.array([W / 2, H / 2, zt / 2.5])
    r = max(W, H)
    p.camera.focal_point = c
    p.camera.position = c + (np.array([-1.3 * r, -1.9 * r, 0.7 * r + zt]) if low else np.array([-1.3 * r, -1.8 * r, 1.25 * r + zt]))
    p.camera.up = (0, 0, 1)
    p.camera.view_angle = 30
    p.reset_camera()
    p.camera.zoom(1.0 if low else 1.25)
    return p


def foot():
    return ("Window x %.2f to %.2f um, y %.2f to %.2f um, clipped from final GDS sha256 %s (layout p119_final_t1550_s2b).\n"
            "%s. Z scale: %s." % (wx0, wx1, wy0, wy1, SHA, TECH, zlab))


ms = meshes()
for s in range(1, 10):
    items = [m for m in ms if m[1] <= s]
    raw = "%s/raw/%s_%s_stage%d.png" % (outdir, name, tag, s)
    p = scene(items, ztop)
    p.screenshot(raw)
    p.close()
    shown = {m[0] for m in items}
    hl = {m[0] for m in items if m[1] == s}
    compose(raw, "%s/%s_%s_stage%d.png" % (outdir, name, tag, s), title,
            "Build stage %d of 9: %s" % (s, STAGES[s]), foot(), shown,
            notes=[note] if note else [], highlight=hl)

gap = 2.5
raw = "%s/raw/%s_%s_exploded.png" % (outdir, name, tag)
p = scene(meshes(explode=gap), ztop + gap * 15, low=True)
p.screenshot(raw)
p.close()
compose(raw, "%s/%s_%s_exploded.png" % (outdir, name, tag), title,
        "Exploded view: layers pulled apart by a fixed %.1f um display gap each, shapes unchanged" % gap,
        foot(), present, notes=[note] if note else [])
print("done", name, tag)
