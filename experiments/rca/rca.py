#!/usr/bin/env python3
"""Read-only congestion RCA extractor. Parses DEF + LEF text only.

Demand metric is HPWL over instance origins, NOT routed length: pin offsets
within a cell are ignored and routing detour is not modelled. Reported
sum(HPWL) against the GRT-0018 routed total gives the detour factor, which is
itself a measurement. Every figure printed here names the file it came from.
"""
import sys, json, re, collections, argparse
from array import array

def read_records(path, begin, end):
    """Yield whole ';'-terminated records from a named DEF section."""
    buf, inside = [], False
    with open(path, errors="replace") as f:
        for line in f:
            s = line.strip()
            if not inside:
                if s.startswith(begin): inside = True
                continue
            if s.startswith(end): break
            buf.append(s)
    text = " ".join(buf)
    for rec in text.split(";"):
        rec = rec.strip()
        if rec: yield rec

def def_units(path):
    for line in open(path, errors="replace"):
        m = re.match(r"UNITS DISTANCE MICRONS (\d+)", line.strip())
        if m: return float(m.group(1))
        if line.startswith("COMPONENTS"): break
    return 1000.0

def def_boxes(path):
    die = None
    for line in open(path, errors="replace"):
        m = re.match(r"DIEAREA \( *(-?\d+) +(-?\d+) *\) \( *(-?\d+) +(-?\d+) *\)", line.strip())
        if m: die = tuple(int(g) for g in m.groups()); break
    return die

def parse_components(path):
    """-> {inst: (master, x, y, orient, status)}"""
    out = {}
    for rec in read_records(path, "COMPONENTS", "END COMPONENTS"):
        t = rec.split()
        if not t or t[0] != "-": continue
        inst, master = t[1].replace("\\", ""), t[2]
        x = y = None; status = "UNPLACED"; orient = "N"
        for i, tok in enumerate(t):
            if tok in ("PLACED", "FIXED", "COVER"):
                status = tok
                try:
                    x, y = int(t[i + 2]), int(t[i + 3]); orient = t[i + 5]
                except (IndexError, ValueError): pass
        out[inst] = (master, x, y, orient, status)
    return out

def parse_pins(path):
    """-> {pinname: (x, y)} from the PINS section"""
    out = {}
    for rec in read_records(path, "PINS", "END PINS"):
        t = rec.split()
        if not t or t[0] != "-": continue
        name = t[1].replace("\\", "")
        for i, tok in enumerate(t):
            if tok in ("PLACED", "FIXED"):
                try: out[name] = (int(t[i + 2]), int(t[i + 3]))
                except (IndexError, ValueError): pass
    return out

def parse_nets(path):
    """-> {net: [(inst, pin), ...]}  ('PIN' as inst means a block terminal)"""
    out = {}
    for rec in read_records(path, "NETS", "END NETS"):
        t = rec.split()
        if not t or t[0] != "-": continue
        name = t[1].replace("\\", "")
        conns, i = [], 2
        while i < len(t):
            if t[i] == "(":
                j = t.index(")", i)
                inner = t[i + 1:j]
                if len(inner) >= 2:
                    conns.append((inner[0].replace("\\", ""), inner[1]))
                i = j + 1
            else:
                i += 1
        out[name] = conns
    return out

def parse_tracks(path):
    """-> {layer: (count, step, axis)} from TRACKS statements"""
    out = collections.defaultdict(list)
    for line in open(path, errors="replace"):
        m = re.match(r"TRACKS ([XY]) +(-?\d+) +DO +(\d+) +STEP +(\d+) +LAYER +(\S+)", line.strip())
        if m:
            axis, _, n, step, layer = m.group(1), m.group(2), int(m.group(3)), int(m.group(4)), m.group(5)
            out[layer].append((axis, n, step))
    return dict(out)

def parse_specialnets_by_layer(path, units):
    """PDN metal area per layer, um^2, from SPECIALNETS wire segments."""
    area = collections.Counter(); seglen = collections.Counter()
    for rec in read_records(path, "SPECIALNETS", "END SPECIALNETS"):
        t = rec.split()
        i = 0
        while i < len(t):
            if t[i] in ("+", "NEW") and i + 1 < len(t):
                i += 1; continue
            if t[i] in ("ROUTED", "FIXED", "COVER") and i + 2 < len(t):
                layer, width = t[i + 1], None
                try: width = int(t[i + 2])
                except ValueError: pass
                pts, j = [], i + 3
                while j < len(t):
                    if t[j] == "(":
                        k = t.index(")", j)
                        xy = t[j + 1:k]
                        if len(xy) >= 2:
                            pts.append((xy[0], xy[1]))
                        j = k + 1
                    else:
                        break
                last = None
                for (xs, ys) in pts:
                    try: x, y = int(xs), int(ys)
                    except ValueError:
                        if last is None: continue
                        x = last[0] if xs == "*" else int(xs)
                        y = last[1] if ys == "*" else int(ys)
                    if last is not None and width:
                        L = abs(x - last[0]) + abs(y - last[1])
                        seglen[layer] += L / units
                        area[layer] += (L / units) * (width / units)
                    last = (x, y)
                i = j; continue
            i += 1
    return dict(area), dict(seglen)

def parse_lef_sizes(paths):
    """-> {macro: (w_um, h_um)}  and {macro: {layer: obs_area_um2}}"""
    sizes, obs = {}, {}
    for p in paths:
        try: txt = open(p, errors="replace").read()
        except OSError: continue
        for m in re.finditer(r"^\s*MACRO\s+(\S+)(.*?)^\s*END\s+\1", txt, re.S | re.M):
            name, body = m.group(1), m.group(2)
            sm = re.search(r"SIZE\s+([\d.]+)\s+BY\s+([\d.]+)", body)
            if sm: sizes[name] = (float(sm.group(1)), float(sm.group(2)))
            ob = re.search(r"^\s*OBS(.*?)^\s*END", body, re.S | re.M)
            if ob:
                per, layer = collections.Counter(), None
                for line in ob.group(1).splitlines():
                    s = line.strip()
                    lm = re.match(r"LAYER\s+(\S+)", s)
                    if lm: layer = lm.group(1); continue
                    rm = re.match(r"RECT\s+([-\d.]+)\s+([-\d.]+)\s+([-\d.]+)\s+([-\d.]+)", s)
                    if rm and layer:
                        x1, y1, x2, y2 = map(float, rm.groups())
                        per[layer] += abs(x2 - x1) * abs(y2 - y1)
                if per: obs[name] = dict(per)
    return sizes, obs

def free_regions(die, macros, units, res_um=2.0):
    """Connected placeable regions of the core after macro cutouts."""
    x0, y0, x1, y1 = [v / units for v in die]
    W = int((x1 - x0) / res_um); H = int((y1 - y0) / res_um)
    grid = array("b", [0]) * (W * H)
    for (mx, my, mw, mh) in macros:
        i0 = max(0, int((mx - x0) / res_um)); i1 = min(W, int((mx + mw - x0) / res_um) + 1)
        j0 = max(0, int((my - y0) / res_um)); j1 = min(H, int((my + mh - y0) / res_um) + 1)
        for j in range(j0, j1):
            base = j * W
            for i in range(i0, i1): grid[base + i] = 1
    seen = array("b", [0]) * (W * H); regions = []
    cell_a = res_um * res_um
    for start in range(W * H):
        if grid[start] or seen[start]: continue
        stack, n = [start], 0
        seen[start] = 1
        while stack:
            c = stack.pop(); n += 1
            cy, cx = divmod(c, W)
            for nx, ny in ((cx-1,cy),(cx+1,cy),(cx,cy-1),(cx,cy+1)):
                if 0 <= nx < W and 0 <= ny < H:
                    k = ny * W + nx
                    if not grid[k] and not seen[k]:
                        seen[k] = 1; stack.append(k)
        regions.append(n * cell_a)
    regions.sort(reverse=True)
    return regions, res_um

def module_of(name):
    return name.split(".")[0] if "." in name else ("<top>" if "/" not in name else name.split("/")[0])

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--def", dest="deff", required=True, help="placed DEF (demand + fragmentation)")
    ap.add_argument("--pdn-def", help="post-PDN DEF (supply: SPECIALNETS)")
    ap.add_argument("--lef", nargs="*", default=[], help="LEF files for cell sizes and macro OBS")
    ap.add_argument("--label", required=True)
    ap.add_argument("--top", type=int, default=30)
    ap.add_argument("--res", type=float, default=2.0)
    ap.add_argument("--json-out")
    a = ap.parse_args()

    u = def_units(a.deff); die = def_boxes(a.deff)
    comps = parse_components(a.deff); pins = parse_pins(a.deff); nets = parse_nets(a.deff)
    sizes, obs = parse_lef_sizes(a.lef)
    R = {"label": a.label, "def": a.deff, "units": u,
         "die_um": [v / u for v in die] if die else None}

    print(f"########## {a.label}")
    print(f"# source DEF: {a.deff}")
    print(f"# DIEAREA um: {R['die_um']}")
    print(f"# instances : {len(comps)}   nets: {len(nets)}")

    # ---- D: non-placeable breakdown, by master, measured not assumed
    by_master = collections.Counter(); fixed_by_master = collections.Counter()
    for inst, (m, x, y, o, st) in comps.items():
        by_master[m] += 1
        if st in ("FIXED", "COVER"): fixed_by_master[m] += 1
    def area_of(m): 
        s = sizes.get(m); return (s[0] * s[1]) if s else None
    unknown_area = [m for m in by_master if area_of(m) is None]
    print("\n## D1 instance area by master (top 20 by total area)")
    rows = []
    for m, n in by_master.items():
        ar = area_of(m)
        rows.append((n * ar if ar else -1, m, n, ar, fixed_by_master[m]))
    rows.sort(reverse=True)
    print(f"{'total_um2':>14} {'count':>8} {'cell_um2':>10} {'fixed':>7}  master")
    for tot, m, n, ar, fx in rows[:20]:
        print(f"{tot:14.1f} {n:8d} {(ar if ar else 0):10.4f} {fx:7d}  {m}")
    if unknown_area:
        print(f"UNKNOWN cell area for {len(unknown_area)} masters (LEF not supplied): "
              f"{unknown_area[:8]}")
    R["area_by_master"] = {m: {"count": n, "cell_um2": ar, "fixed": fx}
                           for tot, m, n, ar, fx in rows}

    # ---- D2: contiguous placeable regions
    macro_rects = []
    for inst, (m, x, y, o, st) in comps.items():
        s = sizes.get(m)
        if s and s[0] * s[1] > 10000 and x is not None:      # macro-scale only
            w, h = (s[1], s[0]) if o in ("E", "W", "FE", "FW") else (s[0], s[1])
            macro_rects.append((x / u, y / u, w, h))
    if die and macro_rects:
        regs, res = free_regions(die, macro_rects, u, a.res)
        tot = sum(regs)
        print(f"\n## D2 contiguous placeable regions ({len(macro_rects)} macros cut out, "
              f"{res} um raster)")
        print(f"  regions: {len(regs)}   total free: {tot:.0f} um2")
        for i, r in enumerate(regs[:10]):
            print(f"   region {i+1:2d}: {r:12.0f} um2  ({100*r/tot:5.2f}% of free)")
        print(f"  LARGEST CONTIGUOUS = {100*regs[0]/tot:.2f}% of placeable area")
        R["free_regions_um2"] = regs[:20]; R["free_total_um2"] = tot

    # ---- B/C/E: demand
    def loc(inst, pin):
        if inst == "PIN": return pins.get(pin)
        c = comps.get(inst)
        return (c[1], c[2]) if c and c[1] is not None else None
    stats = []
    for net, conns in nets.items():
        pts = [p for p in (loc(i, q) for i, q in conns) if p]
        if len(pts) < 2: continue
        xs = [p[0] for p in pts]; ys = [p[1] for p in pts]
        hpwl = ((max(xs) - min(xs)) + (max(ys) - min(ys))) / u
        stats.append({"net": net, "fanout": len(conns) - 1, "hpwl_um": hpwl,
                      "spanx_um": (max(xs) - min(xs)) / u,
                      "spany_um": (max(ys) - min(ys)) / u,
                      "modules": sorted({module_of(i) for i, _ in conns if i != "PIN"})})
    stats.sort(key=lambda d: -d["hpwl_um"])
    tot_h = sum(s["hpwl_um"] for s in stats)
    n = len(stats)
    def pct(p):
        return sorted(s["hpwl_um"] for s in stats)[min(n - 1, int(n * p / 100))]
    print(f"\n## B1 demand, {n} two-pin-or-more nets, sum(HPWL) = {tot_h:,.0f} um")
    print(f"  mean {tot_h/n:8.2f}   median {pct(50):8.2f}   p90 {pct(90):8.2f}"
          f"   p99 {pct(99):8.2f}   max {stats[0]['hpwl_um']:8.2f}")
    one_pct = sum(s["hpwl_um"] for s in stats[:max(1, n // 100)])
    print(f"  worst 1% ({max(1,n//100)} nets) = {one_pct:,.0f} um = "
          f"{100*one_pct/tot_h:.2f}% of total HPWL")
    halfdie = (die[2] - die[0]) / u / 2 if die else 0
    cross = [s for s in stats if s["spanx_um"] > halfdie or s["spany_um"] > halfdie]
    print(f"  nets spanning > half the die ({halfdie:.0f} um): {len(cross)} "
          f"= {sum(s['hpwl_um'] for s in cross):,.0f} um "
          f"({100*sum(s['hpwl_um'] for s in cross)/tot_h:.2f}% of HPWL)")
    print(f"\n## B2 top {a.top} nets by HPWL")
    print(f"{'hpwl_um':>10} {'fanout':>7} {'spanx':>8} {'spany':>8}  net / modules")
    for s in stats[:a.top]:
        print(f"{s['hpwl_um']:10.1f} {s['fanout']:7d} {s['spanx_um']:8.1f} "
              f"{s['spany_um']:8.1f}  {s['net']}")
        print(f"{'':37}  -> {','.join(s['modules'][:6])}")
    hi = sorted((s for s in stats if s["fanout"] > 100), key=lambda d: -d["fanout"])
    print(f"\n## B3 nets with fanout > 100: {len(hi)}")
    for s in hi[:a.top]:
        print(f"  fanout {s['fanout']:6d}  hpwl {s['hpwl_um']:9.1f}  {s['net']}")
    R["hpwl_total_um"] = tot_h; R["net_count"] = n
    R["top_nets"] = stats[:a.top]; R["fanout_gt_100"] = hi[:100]

    # ---- E: control distribution
    ctrl = [s for s in stats
            if re.search(r"fsm|ctrl|control|state", s["net"], re.I) and s["fanout"] > 50]
    ctrl.sort(key=lambda d: -d["fanout"])
    ch = sum(s["hpwl_um"] for s in ctrl)
    print(f"\n## E control-ish nets (name matches fsm|ctrl|control|state) with fanout > 50: "
          f"{len(ctrl)}")
    print(f"  their HPWL = {ch:,.0f} um = {100*ch/tot_h:.2f}% of total HPWL")
    for s in ctrl[:a.top]:
        print(f"  fanout {s['fanout']:6d}  hpwl {s['hpwl_um']:9.1f}  {s['net']}")
    print("  NOTE: name-matching is a proxy for driver module. DEF carries no pin")
    print("        direction, so the true driver is UNKNOWN from this file alone;")
    print("        the synthesized netlist would resolve it.")
    R["control_nets"] = ctrl[:100]

    # ---- A: supply
    tr = parse_tracks(a.deff)
    if tr:
        print("\n## A1 TRACKS declared in this DEF (nominal capacity basis)")
        for layer, lst in sorted(tr.items()):
            for axis, cnt, step in lst:
                print(f"  {layer:6s} {axis}  count {cnt:7d}  step {step/u:.3f} um")
        R["tracks"] = tr
    if a.pdn_def:
        pa, pl = parse_specialnets_by_layer(a.pdn_def, u)
        print(f"\n## A2 PDN metal from SPECIALNETS in {a.pdn_def}")
        for layer in sorted(pa, key=lambda k: -pa[k]):
            print(f"  {layer:6s} length {pl[layer]:12,.0f} um   area {pa[layer]:12,.0f} um2")
        R["pdn_area_um2"] = pa; R["pdn_len_um"] = pl
    if obs:
        print("\n## A3 macro OBS per layer, from LEF (per instance)")
        for m, per in obs.items():
            cnt = by_master.get(m, 0)
            if not cnt: continue
            print(f"  {m}  x{cnt}")
            for layer, ar in sorted(per.items(), key=lambda kv: -kv[1]):
                print(f"    {layer:6s} {ar:12,.1f} um2 each   {ar*cnt:14,.1f} um2 total")
        R["macro_obs_um2"] = obs

    if a.json_out:
        json.dump(R, open(a.json_out, "w"), indent=1, default=str)
        print(f"\n[json written: {a.json_out}]")

main()
