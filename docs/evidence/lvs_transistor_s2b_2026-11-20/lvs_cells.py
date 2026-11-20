# LVS copy of the hd cell SPICE: special_nfet_01v8 named nfet_01v8 (same layout device, width-based model split),
# and the bodies of the listed cells removed so Netgen compares them as black boxes by their pins.
# usage: python3 lvs_cells.py IN.spice OUT.spice CELL [CELL ...]
import sys
src, dst, boxes = sys.argv[1], sys.argv[2], set(sys.argv[3:])
out = []; skip = False; nsub = 0; nbox = 0
for line in open(src):
    t = line.split()
    if t[:1] == ['.subckt'] and len(t) > 1 and t[1] in boxes:
        out.append(line); skip = True; nbox += 1; continue
    if skip:
        if t[:1] == ['.ends']: out.append(line); skip = False
        continue
    if 'sky130_fd_pr__special_nfet_01v8' in line:
        line = line.replace('sky130_fd_pr__special_nfet_01v8', 'sky130_fd_pr__nfet_01v8'); nsub += 1
    out.append(line)
open(dst, 'w').write(''.join(out))
print('special_nfet lines renamed', nsub, 'cells black-boxed', nbox, sorted(boxes))
