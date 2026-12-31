# Build-up video: layers drop into place one at a time in process order, then the camera orbits.
# usage: python3 video.py NAME ZSCALE OUTMP4 "TITLE" "NOTE"
import sys, os, subprocess, shutil
import numpy as np
import pyvista as pv
from stack import STACK, TECH, load, prisms
from compose import compose

pv.OFF_SCREEN = True
name, zs, outmp4, title = sys.argv[1], float(sys.argv[2]), sys.argv[3], sys.argv[4]
note = sys.argv[5] if len(sys.argv) > 5 else ""
FPS = 24
DROP, HOLD, ORBIT = 10, 6, 216
tmp = "frames_" + name
shutil.rmtree(tmp, ignore_errors=True)
os.makedirs(tmp)
d = load(name)
die = name == "die_coarse"
wx0, wy0, wx1, wy1 = d["window_um"]
W, H = wx1 - wx0, wy1 - wy0
SHA = d["gds_sha256_16"]
zlab = "1:1 (real heights)" if zs == 1 else "heights x%g (exaggerated, x and y real)" % zs
order = [s for s in STACK if d["layers"].get(s[0])]

p = pv.Plotter(off_screen=True, window_size=(1400, 1000))
p.set_background("#1b1d22")
p.enable_anti_aliasing("ssaa")
p.add_mesh(pv.Box(bounds=(0, W, 0, H, -0.02 * (25 if die else 1) * zs, 0)), color="#3a3f47" if die else "#25282e")
actors = []
for ln, z0, t, col, line, st in order:
    m = prisms(d["layers"][ln], z0 * zs, t * zs, wx0, wy0)
    a = p.add_mesh(m, color=col, smooth_shading=False, specular=0.25, ambient=0.25)
    a.visibility = False
    actors.append((ln, a))
if die:
    blocks = pv.MultiBlock()
    MTOP = (4.0211 + 0.845) * zs
    for mc in d["macros"]:
        x0, y0, x1, y1 = mc["box"]
        blocks.append(pv.Box(bounds=(x0, x1, y0, y1, 0, MTOP)))
    bm = blocks.combine()
    p.add_mesh(bm, color="#4a6fa5", opacity=0.55)
    p.add_mesh(bm.extract_feature_edges(), color="#a8c4ff", line_width=1)

ztop = 6.6311 * zs
c = np.array([W / 2, H / 2, ztop / 2.5])
r = max(W, H)
p.camera.focal_point = c
p.camera.position = c + np.array([-1.3 * r, -1.8 * r, 1.25 * r + ztop])
p.camera.up = (0, 0, 1)
p.camera.view_angle = 30
for ln, a in actors:
    a.visibility = True
p.reset_camera()
p.camera.zoom(1.3 if die else 1.25)
for ln, a in actors:
    a.visibility = False
home = np.array(p.camera.position)
lift = (0.4 * r) if die else 8.0 * zs

foot = ("%s, clipped from final GDS sha256 %s (layout p119_final_t1550_s2b).\n%s. Z scale: %s." % (
    "Whole die, met4 to met5 and SRAM outlines only" if die else
    "Window x %.2f to %.2f um, y %.2f to %.2f um" % (wx0, wx1, wy0, wy1), SHA, TECH, zlab))
fi = 0
shown = set()


def shot(sub, hl=()):
    global fi
    raw = "%s/raw.png" % tmp
    p.render()
    p.screenshot(raw)
    compose(raw, "%s/f%05d.png" % (tmp, fi), title, sub, foot, shown, notes=[note] if note else [], highlight=hl)
    fi += 1


for i, (ln, a) in enumerate(order and actors):
    a.visibility = True
    shown.add(ln)
    for k in range(DROP):
        f = 1 - (k + 1) / DROP
        a.position = (0, 0, lift * f * f)
        shot("Adding layer %d of %d: %s" % (i + 1, len(actors), ln), {ln})
    a.position = (0, 0, 0)
    for k in range(HOLD):
        shot("Adding layer %d of %d: %s" % (i + 1, len(actors), ln), {ln})

rel = home - c
for k in range(ORBIT):
    ang = 2 * np.pi * (k + 1) / ORBIT
    R = np.array([[np.cos(ang), -np.sin(ang), 0], [np.sin(ang), np.cos(ang), 0], [0, 0, 1]])
    p.camera.position = c + R @ rel
    p.camera.focal_point = c
    shot("All %d layers, camera orbit" % len(actors))
p.close()
subprocess.run(["ffmpeg", "-y", "-loglevel", "error", "-framerate", str(FPS), "-i", tmp + "/f%05d.png",
                "-c:v", "libx264", "-preset", "veryfast", "-crf", "20", "-pix_fmt", "yuv420p",
                "-vf", "scale=trunc(iw/2)*2:trunc(ih/2)*2", "-metadata", "title=" + title, outmp4], check=True)
shutil.rmtree(tmp)
print("done", outmp4, fi, "frames")
