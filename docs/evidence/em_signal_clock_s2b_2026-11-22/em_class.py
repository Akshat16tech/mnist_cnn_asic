"""Worst RMS share per net class, same bound as em_sig2.py: I = C*V*sqrt(8/(3*t_r*T)), limit 0.854 mA."""
import math, re, sys, collections
spef, pins, nl = sys.argv[1:4]
V, T, LIM = 1.95, 15.5e-9, 6.1e-3 * 0.14
caps, nmap, sect, cu = {}, {}, None, 1e-12; unit = {"PF": 1e-12, "FF": 1e-15}
for line in open(spef):
    if line.startswith("*C_UNIT"): a = line.split(); cu = float(a[1]) * unit[a[2].upper()]
    elif line.startswith("*NAME_MAP"): sect = "map"
    elif line.startswith("*D_NET"): sect = None; a = line.split(); caps[nmap.get(a[1], a[1]).replace("\\", "")] = float(a[2]) * cu
    elif sect == "map":
        a = line.split()
        if len(a) == 2 and a[0][1:].isdigit(): nmap[a[0]] = a[1]
s = open(nl).read(); din = set()
for m in re.finditer(r'sky130_sram_\w+\s+\S+\s*\((.*?)\);', s, re.S):
    d = re.search(r'\.din[01]\(\{?([^()]*?)\}?\)', m.group(1))
    if d: din.update(x.strip().replace("\\", "") for x in d.group(1).split(',') if x.strip())
best, n = {}, collections.Counter()
for line in open(pins):
    p = line.rstrip("\n").split("\t")
    try: tr = float(p[2])
    except (ValueError, IndexError): continue
    if tr <= 0: continue
    tr = tr * 1e-12 if tr > 5 else tr * 1e-9
    net = p[1].replace("\\", ""); c = caps.get(net)
    if c is None: continue
    i = c * V * math.sqrt(8.0 / (3.0 * tr * T)); drv = p[0]
    k = "clock" if (net == "clk" or net.startswith("clknet") or drv.startswith("clkbuf")) else "long net" if re.match(r'(max_length|wire)\d', drv) else "SRAM din" if net in din else "signal"
    n[k] += 1
    if k not in best or i > best[k][0]: best[k] = (i, net, drv, c)
print(f"din nets found {len(din)}")
for k in ("clock", "long net", "SRAM din", "signal"):
    if k in best:
        i, net, drv, c = best[k]; print(f"{k:9s} nets {n[k]:6d}  worst {i/LIM*100:5.1f}%  {i*1e3:.4f} mA  C {c*1e12:.4f} pF  {net} ({drv})")
