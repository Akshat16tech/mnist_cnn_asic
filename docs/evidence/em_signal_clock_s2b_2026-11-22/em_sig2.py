"""RMS current bound per signal and clock net against the met1 RMS limit.
Usage: python3 em_sig.py SPEF PINS_TSV
I_rms = C * V * sqrt(8 / (3 * t_r * T)): two full transitions per clock, each a
triangular current pulse of width t_r (the driver slew). C is the SPEF total."""
import math
import sys

V, T = 1.95, 15.5e-9
LIM = 6.1e-3 * 0.14   # met1 RMS limit (mA/um) times its minimum width (um), in A
spef, pins = sys.argv[1:3]


def norm(s):
    return s.replace("\\", "")


unit = {"PF": 1e-12, "FF": 1e-15}
cu, nmap, caps, sect = 1e-12, {}, {}, None
with open(spef) as f:
    for line in f:
        if line.startswith("*C_UNIT"):
            a = line.split()
            cu = float(a[1]) * unit[a[2].upper()]
        elif line.startswith("*NAME_MAP"):
            sect = "map"
        elif line.startswith("*D_NET"):
            sect = None
            a = line.split()
            caps[norm(nmap.get(a[1], a[1]))] = float(a[2]) * cu
        elif sect == "map":
            a = line.split()
            if len(a) == 2 and a[0][1:].isdigit():
                nmap[a[0]] = a[1]
            elif line.startswith("*PORTS") or line.startswith("*POWER"):
                sect = None

rows, miss, noslew = [], 0, 0
for line in open(pins):
    parts = line.rstrip("\n").split("\t")
    if len(parts) < 3:
        continue
    p, net, s = parts[:3]
    c = caps.get(norm(net))
    if c is None:
        miss += 1
        continue
    try:
        tr = float(s) * 1e-9
    except ValueError:
        noslew += 1
        continue
    if tr <= 0:
        noslew += 1
        continue
    i = c * V * math.sqrt(8.0 / (3.0 * tr * T))
    rows.append((i / LIM, i, c, tr, net, p))

rows.sort(reverse=True)
print(f"spef nets {len(caps)}  driver rows {len(rows)}  not in spef {miss}  no slew {noslew}")
print(f"limit {LIM*1e3:.3f} mA (met1 6.1 mA/um x 0.14 um), V {V}, T {T*1e9} ns")
print(f"over 100%: {sum(1 for r in rows if r[0] > 1.0)}  over 50%: {sum(1 for r in rows if r[0] > 0.5)}  over 25%: {sum(1 for r in rows if r[0] > 0.25)}")
print("share  I_rms_mA  C_pF  slew_ps  net  driver")
for r in rows[:30]:
    print(f"{r[0]*100:6.1f}% {r[1]*1e3:8.4f} {r[2]*1e12:7.4f} {r[3]*1e12:7.1f}  {r[4]}  {r[5]}")
