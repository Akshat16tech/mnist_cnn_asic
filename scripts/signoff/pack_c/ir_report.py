#!/usr/bin/env python3
"""IR and EM tables from the PDNSim runs. Usage: ir_report.py <out_dir> <def> <tech_lef> <budget_mV> [activity named in the map titles]"""
import collections, csv, glob, os, re, sys
O, DEF, LEF, BUDGET = sys.argv[1], sys.argv[2], sys.argv[3], float(sys.argv[4])
ACT = sys.argv[5] if len(sys.argv) > 5 else "vectorless"
lines = []
def say(s=""):
    print(s); lines.append(s)
# IR and EM blocks from the logs
logmax = {}
say("mode    net  supply_V  worst_drop_mV  avg_drop_mV  budget_used_%  em_max_current_A  sources")
for M in ("straps", "edge"):
    t = open(os.path.join(O, "ir_%s.log" % M), errors="replace").read()
    for net in ("VDD", "VSS"):
        ir = re.search(r"IR report #+\nNet\s*: %s\n.*?Supply voltage\s*: (\S+) V.*?Average IR drop\s*: (\S+) V\nWorstcase IR drop: (\S+) V" % net, t, re.S)
        em = re.search(r"EM analysis #+\nNet\s*: %s\n.*?Maximum current\s*: (\S+) A" % net, t, re.S)
        src = "vsrc file (%d points)" % sum(1 for _ in open(os.path.join(O, "vsrc_edge_%s.loc" % net))) if M == "edge" else "STRAPS, strap_track_pitch 12"
        if not ir or not em:
            say("%-7s %-4s MISSING IR or EM block" % (M, net)); continue
        sv, avg, worst = (float(x) for x in ir.groups()); emax = float(em.group(1)); logmax[(M, net)] = emax
        say("%-7s %-4s %8.3f  %13.4f  %11.4f  %13.2f  %16.3e  %s" % (M, net, sv, worst * 1e3, avg * 1e3, worst * 1e3 / BUDGET * 100, emax, src))
# Worst node per mode and net from the voltage files
say("\nworst node (from the per-instance voltage files)")
for M in ("straps", "edge"):
    for net in ("VDD", "VSS"):
        p = os.path.join(O, "v_%s_%s.csv" % (M, net)); best = None; n = 0
        with open(p) as f:
            r = csv.reader(f); next(r)
            for row in r:
                n += 1; v = float(row[5])
                key = v if net == "VDD" else -v
                if best is None or key < best[0]: best = (key, row)
        row = best[1]
        say("%-7s %-4s %d nodes; worst %s V at (%s, %s) um, %s/%s on %s" % (M, net, n, row[5], row[3], row[4], row[0], row[1], row[2]))
# EM per layer against the tech LEF DC current density
lef = open(LEF).read()
limits = {}
for m in re.finditer(r"^LAYER (\S+)\s*\n(.*?)^END \1", lef, re.S | re.M):
    d = re.search(r"DCCURRENTDENSITY AVERAGE(.*?);", m.group(2), re.S)
    if d:
        nums = [float(x) for x in re.findall(r"-?\d+\.?\d*(?:e-?\d+)?", d.group(1))]
        if nums: limits[m.group(1)] = (nums[-1], " ".join(d.group(1).split())[:60])
dt = open(DEF).read()
sn = dt[dt.index("\nSPECIALNETS"):dt.index("\nEND SPECIALNETS")]
widths = collections.defaultdict(set)
for w in re.finditer(r"(?:ROUTED|NEW) (\S+) (\d+) ", sn):
    if int(w.group(2)) > 0: widths[w.group(1)].add(int(w.group(2)))  # width 0 entries are via placements
units = int(re.search(r"UNITS DISTANCE MICRONS (\d+)", dt).group(1))
say("\nEM: worst segment current per layer vs tech LEF DCCURRENTDENSITY AVERAGE (mA/um for wires, mA per cut for cut layers)")
say("tech LEF %s; PDN wire widths from the DEF SPECIALNETS: %s" % (os.path.basename(LEF), {k: sorted(v / units for v in s)[:3] for k, s in sorted(widths.items())}))
worst_use = 0.0
for M in ("straps", "edge"):
    for net in ("VDD", "VSS"):
        per = {}; cmax = 0.0
        with open(os.path.join(O, "em_%s_%s.csv" % (M, net))) as f:
            r = csv.reader(f); next(r)
            for row in r:
                c = abs(float(row[6])); cmax = max(cmax, c)
                key = row[0] if row[0] == row[3] else "%s-%s" % tuple(sorted((row[0], row[3])))
                if c > per.get(key, (0,))[0]: per[key] = (c, row)
        ratio = cmax / logmax[(M, net)] if logmax.get((M, net)) else None
        unit = "mA" if ratio and 900 < ratio < 1100 else ("A" if ratio and 0.9 < ratio < 1.1 else "unknown (ratio %s)" % ratio)
        say("%s %s: csv max %.4g, log max %.4g A -> csv unit %s" % (M, net, cmax, logmax.get((M, net), 0), unit))
        if unit not in ("mA", "A"):
            say("   usage not computed: the csv current unit could not be tied to the log maximum"); continue
        for key, (c, row) in sorted(per.items()):
            cma = c if unit == "mA" else c * 1e3
            if key in limits and key in widths:
                w = min(widths[key]) / units; lim = limits[key][0] * w; use = cma / lim * 100; worst_use = max(worst_use, use)
                say("   %-10s max %.4f mA; limit %.3f mA/um x %.2f um (narrowest PDN wire) = %.3f mA; usage %.2f %%" % (key, cma, limits[key][0], w, lim, use))
            else:
                say("   %-10s max %.4f mA; %s" % (key, cma, "via segment (limit is per cut; cut count not in the EM file)" if "-" in key else "no LEF limit or DEF width found"))
say("\nLEF DC current density entries: " + "; ".join("%s %s" % (k, v[1]) for k, v in sorted(limits.items())))
say("worst wire EM usage %.2f %% of the LEF limit" % worst_use)
open(os.path.join(O, "ir_em_summary.txt"), "w").write("\n".join(lines) + "\n")
# Drop maps
try:
    import matplotlib; matplotlib.use("Agg"); import matplotlib.pyplot as plt
    for M in ("straps", "edge"):
        for net in ("VDD", "VSS"):
            xs, ys, ds = [], [], []
            with open(os.path.join(O, "v_%s_%s.csv" % (M, net))) as f:
                r = csv.reader(f); next(r)
                for row in r:
                    v = float(row[5]); xs.append(float(row[3])); ys.append(float(row[4]))
                    ds.append(((1.95 - v) if net == "VDD" else v) * 1e3)
            fig, ax = plt.subplots(figsize=(6, 5.4))
            hb = ax.hexbin(xs, ys, C=ds, gridsize=110, reduce_C_function=max, cmap="viridis")
            fig.colorbar(hb, ax=ax, label="IR drop (mV)")
            ax.set_title("%s %s, max_ff 1.95 V, %s: worst %.3f mV" % (net, M, ACT, max(ds))); ax.set_xlabel("x (um)"); ax.set_ylabel("y (um)"); ax.set_aspect("equal")
            fig.savefig(os.path.join(O, "ir_map_%s_%s.png" % (M, net)), dpi=110, bbox_inches="tight"); plt.close(fig)
    print("maps written: 4 PNG")
except ImportError:
    print("maps not written: matplotlib not installed")
