#!/usr/bin/env python3
"""Per-net routed demand from after_grt.guide, joined with DEF connectivity.

Demand unit = GCells covered per layer, which is what GRT counts in its
Demand column. The script prints its per-layer totals so they can be checked
against GRT-0096 in the same run's log; if they do not match, the parser is
wrong and nothing below it should be believed.
"""
import sys, re, json, collections, argparse

def parse_guide(path, gcell):
    nets = {}
    cur, segs = None, []
    with open(path, errors="replace") as f:
        for line in f:
            s = line.strip()
            if not s: continue
            if s == "(": continue
            if s == ")":
                if cur is not None: nets[cur] = segs
                cur, segs = None, []
                continue
            t = s.split()
            if len(t) == 5 and t[0].lstrip("-").isdigit():
                x1, y1, x2, y2 = (int(v) for v in t[:4])
                segs.append((x1, y1, x2, y2, t[4]))
            else:
                if cur is not None: nets[cur] = segs
                cur, segs = s, []
    if cur is not None: nets[cur] = segs
    return nets

def parse_def_nets(path):
    out, buf, inside = {}, [], False
    for line in open(path, errors="replace"):
        s = line.strip()
        if not inside:
            if s.startswith("NETS "): inside = True
            continue
        if s.startswith("END NETS"): break
        buf.append(s)
    for rec in " ".join(buf).split(";"):
        t = rec.split()
        if not t or t[0] != "-": continue
        name = t[1].replace("\\", "")
        conns, i = [], 2
        while i < len(t):
            if t[i] == "(":
                try: j = t.index(")", i)
                except ValueError: break
                inner = t[i+1:j]
                if len(inner) >= 2: conns.append((inner[0].replace("\\",""), inner[1]))
                i = j + 1
            else: i += 1
        out[name] = conns
    return out

ap = argparse.ArgumentParser()
ap.add_argument("--guide", required=True)
ap.add_argument("--def", dest="deff")
ap.add_argument("--label", required=True)
ap.add_argument("--gcell", type=int, default=6900)
ap.add_argument("--units", type=float, default=1000.0)
ap.add_argument("--die", type=float, required=True, help="die width in um, for the half-die test")
ap.add_argument("--top", type=int, default=30)
ap.add_argument("--long-um", type=float, help="long-net span threshold in um (default: half the die width)")
ap.add_argument("--json-out")
a = ap.parse_args()

g = parse_guide(a.guide, a.gcell)
dn = parse_def_nets(a.deff) if a.deff else {}
print(f"########## {a.label}")
print(f"# guide {a.guide}: {len(g)} nets")
if dn: print(f"# def   {a.deff}: {len(dn)} nets")

per_layer = collections.Counter()
rows = []
for net, segs in g.items():
    cells = collections.defaultdict(set); xs, ys = [], []
    for x1, y1, x2, y2, L in segs:
        gx0, gx1 = min(x1,x2)//a.gcell, (max(x1,x2)-1)//a.gcell
        gy0, gy1 = min(y1,y2)//a.gcell, (max(y1,y2)-1)//a.gcell
        for gx in range(gx0, gx1+1):
            for gy in range(gy0, gy1+1):
                cells[L].add((gx, gy))
        xs += [x1, x2]; ys += [y1, y2]
    HORIZ = {"met1","met3","met5"}          # preferred direction per GRT-0053
    lay = collections.Counter()
    for L, cs in cells.items():
        if L in HORIZ:
            n = sum(1 for (gx,gy) in cs if (gx+1,gy) in cs)
        else:
            n = sum(1 for (gx,gy) in cs if (gx,gy+1) in cs)
        lay[L] = n; per_layer[L] += n
    conns = dn.get(net, [])
    rows.append({"net": net,
                 "demand": sum(lay.values()),
                 "by_layer": dict(lay),
                 "spanx": (max(xs)-min(xs))/a.units if xs else 0,
                 "spany": (max(ys)-min(ys))/a.units if ys else 0,
                 "fanout": max(0, len(conns)-1),
                 "insts": sorted({i for i,_ in conns if i != "PIN"})[:8]})

print("\n## SELF-TEST: per-layer GCell totals must match GRT-0096 Demand")
for L in sorted(per_layer, key=lambda k: -per_layer[k]):
    print(f"  {L:6s} {per_layer[L]:12,d}")
print(f"  {'TOTAL':6s} {sum(per_layer.values()):12,d}")

rows.sort(key=lambda r: -r["demand"])
tot = sum(r["demand"] for r in rows); n = len(rows)
srt = sorted(r["demand"] for r in rows)
def p(q): return srt[min(n-1, int(n*q/100))]
print(f"\n## demand distribution over {n} nets, total {tot:,}")
print(f"  mean {tot/n:9.1f}  median {p(50):9d}  p90 {p(90):9d}  p99 {p(99):9d}  max {srt[-1]:9d}")
w1 = sum(r["demand"] for r in rows[:max(1,n//100)])
print(f"  worst 1% ({max(1,n//100)} nets) = {w1:,} = {100*w1/tot:.2f}% of demand")
half = a.long_um if a.long_um else a.die / 2
cross = [r for r in rows if r["spanx"] > half or r["spany"] > half]
print(f"  nets spanning > {half:.0f} um: {len(cross)} = "
      f"{sum(r['demand'] for r in cross):,} ({100*sum(r['demand'] for r in cross)/tot:.2f}% of demand)")

print(f"\n## top {a.top} nets by routed demand")
print(f"{'demand':>9} {'fanout':>7} {'spanx':>8} {'spany':>8}  net")
for r in rows[:a.top]:
    print(f"{r['demand']:9d} {r['fanout']:7d} {r['spanx']:8.1f} {r['spany']:8.1f}  {r['net']}")
    print(f"{'':36}  layers {r['by_layer']}")
    if r["insts"]: print(f"{'':36}  insts  {','.join(r['insts'][:6])}")

hi = sorted((r for r in rows if r["fanout"] > 100), key=lambda r: -r["fanout"])
print(f"\n## nets with fanout > 100: {len(hi)}, demand {sum(r['demand'] for r in hi):,} "
      f"({100*sum(r['demand'] for r in hi)/tot:.2f}% of total)")
for r in hi[:a.top]:
    print(f"  fanout {r['fanout']:6d}  demand {r['demand']:8d}  span {r['spanx']:7.1f}x{r['spany']:7.1f}  {r['net']}")

if a.json_out:
    json.dump({"label": a.label, "per_layer": dict(per_layer), "total": tot,
               "top": rows[:200], "fanout_gt_100": hi[:200]},
              open(a.json_out, "w"), indent=1)
    print(f"\n[json: {a.json_out}]")
