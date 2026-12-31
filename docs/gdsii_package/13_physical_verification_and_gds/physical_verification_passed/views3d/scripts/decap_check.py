# Which cells own the large poly shapes in the w30 window?
import json, collections
d = json.load(open("w30_acc7.json"))
cells = [l.split() for l in open("cells_w30.txt")]
cells = [(c[0], c[1], *map(float, c[2:6])) for c in cells]
def area(t):
    a = 0
    for i in range(4):
        x1, y1 = t[i]; x2, y2 = t[(i + 1) % 4]
        a += x1 * y2 - x2 * y1
    return abs(a) / 2
big = collections.Counter(); allp = collections.Counter(); bigarea = collections.Counter(); nob = 0
for t in d["layers"]["poly"]:
    a = area(t); cx = sum(p[0] for p in t) / 4; cy = sum(p[1] for p in t) / 4
    own = [c for c in cells if c[2] <= cx <= c[4] and c[3] <= cy <= c[5]]
    m = own[0][1].replace("sky130_fd_sc_hd__", "").replace("sky130_ef_sc_hd__", "") if own else "none"
    allp[m] += a
    if a >= 1.0:
        big[m] += 1; bigarea[m] += a
tot = sum(allp.values())
print("poly area in window %.2f um2" % tot)
print("trapezoids >= 1.0 um2 by owner cell:")
for m, n in big.most_common():
    print("  %-14s %3d  %.2f um2" % (m, n, bigarea[m]))
dec = sum(v for k, v in allp.items() if k.startswith("decap"))
print("decap share of all poly area %.1f%%" % (100 * dec / tot))
