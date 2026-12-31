# Layer stack and mesh helpers for the 3D views.
# z bottom and thickness (um) from open_pdks 0fe599b2 sky130A/libs.tech/magic/sky130A.tech lines 4915 to 4944.
# licon uses the alldiffcont line (4921); tap uses alldiff (4917).
import json, os
import numpy as np
import pyvista as pv

STACK = [
    # name, z0, t, colour, tech line, stage
    ("nwell", 0.0, 0.2062, "#5f7f5f", 4916, 1),
    ("diff", 0.2062, 0.12, "#2fbf4f", 4917, 2),
    ("tap", 0.2062, 0.12, "#1f9f9f", 4917, 2),
    ("poly", 0.3262, 0.18, "#e03030", 4919, 3),
    ("licon", 0.3262, 0.61, "#9a9a9a", 4921, 4),
    ("li1", 0.9361, 0.10, "#a070e0", 4923, 4),
    ("mcon", 1.0361, 0.34, "#b0b0b0", 4924, 5),
    ("met1", 1.3761, 0.36, "#3a7df0", 4925, 5),
    ("via", 1.7361, 0.27, "#c8c8c8", 4927, 6),
    ("met2", 2.0061, 0.36, "#e050b0", 4928, 6),
    ("via2", 2.3661, 0.42, "#c8c8c8", 4930, 7),
    ("met3", 2.7861, 0.845, "#30d0e0", 4931, 7),
    ("via3", 3.6311, 0.39, "#c8c8c8", 4937, 8),
    ("met4", 4.0211, 0.845, "#f09030", 4938, 8),
    ("via4", 4.8661, 0.505, "#d8d8d8", 4940, 9),
    ("met5", 5.3711, 1.26, "#e8d040", 4941, 9),
]
STAGES = {
    1: "N-well",
    2: "Diffusion and tap",
    3: "Poly (gates)",
    4: "Contacts (licon) and local interconnect (li1)",
    5: "mcon and met1",
    6: "via and met2",
    7: "via2 and met3",
    8: "via3 and met4",
    9: "via4 and met5",
}
TECH = "z from sky130A.tech lines 4915 to 4944 (open_pdks 0fe599b2)"


def load(name):
    with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "data", "%s.json" % name)) as f:
        return json.load(f)


def prisms(traps, z0, t, x0=0.0, y0=0.0):
    """Extrude trapezoids (n x 4 x 2, um) into closed prisms."""
    if not traps:
        return None
    P = np.asarray(traps, dtype=float)
    P[:, :, 0] -= x0
    P[:, :, 1] -= y0
    n = P.shape[0]
    bot = np.concatenate([P, np.full((n, 4, 1), z0)], axis=2)
    top = np.concatenate([P, np.full((n, 4, 1), z0 + t)], axis=2)
    V = np.concatenate([bot, top], axis=1).reshape(-1, 3)
    base = np.array([[0, 3, 2, 1], [4, 5, 6, 7], [0, 1, 5, 4], [1, 2, 6, 5], [2, 3, 7, 6], [3, 0, 4, 7]])
    off = (np.arange(n) * 8)[:, None, None]
    F = (base[None] + off).reshape(-1, 4)
    faces = np.hstack([np.full((F.shape[0], 1), 4), F]).ravel()
    return pv.PolyData(V, faces)
