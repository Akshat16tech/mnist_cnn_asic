#!/usr/bin/env python3
"""Proportionally scale a macro placement cfg with the core box.

Macro dimensions are unchanged (455.3 x 446.46). Only the centre coordinate of
each macro is scaled, about the centre of the core box, by the ratio of the new
core dimension to the baseline core dimension. Baseline: DIE 2200, CORE
[30,30,2170,2170], core dimension 2140, centre 1100.
"""
import sys

MW, MH = 455.3, 446.46          # sky130_sram_1kbyte_1rw1r_8x1024_8
BASE_DIE   = 2200.0
MARGIN     = 30.0               # core inset, held constant (physical margin)
BASE_DIM   = BASE_DIE - 2 * MARGIN
BASE_C     = BASE_DIE / 2.0

src, dst, new_die = sys.argv[1], sys.argv[2], float(sys.argv[3])
new_dim = new_die - 2 * MARGIN
s       = new_dim / BASE_DIM
new_c   = new_die / 2.0

lo, hi = MARGIN, new_die - MARGIN
out = []
for line in open(src):
    t = line.split()
    if not t or line.lstrip().startswith('#'):
        out.append(line.rstrip('\n')); continue
    if len(t) != 4:
        sys.exit(f"unparsed line in {src}: {line!r}")
    inst, x, y, orient = t[0], float(t[1]), float(t[2]), t[3]
    nx = round(new_c + s * ((x + MW / 2) - BASE_C) - MW / 2, 2)
    ny = round(new_c + s * ((y + MH / 2) - BASE_C) - MH / 2, 2)
    if nx < lo or ny < lo or nx + MW > hi or ny + MH > hi:
        sys.exit(f"{inst} at ({nx},{ny}) falls outside core [{lo},{hi}]")
    out.append(f"{inst:32s} {nx:9.2f} {ny:9.2f} {orient}")

placed = [l for l in out if l.strip() and not l.lstrip().startswith('#')]
if len(placed) != 9:
    sys.exit(f"{src}: expected 9 placed macros, parsed {len(placed)}")
open(dst, 'w').write('\n'.join(out) + '\n')
print(f"{dst}: die {new_die}, core dim {new_dim}, scale {s:.7f}")
