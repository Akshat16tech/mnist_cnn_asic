#!/usr/bin/env python3
"""Build the post-route ECO inputs (swaps.txt, list.tsv) from a run's own reports.

    make_eco_lists.py slews RUN_DIR OUT_TSV
        worst max-slew violation over the corners of the run's last *-openroad-stapostpnr step,
        for every SRAM addr0/addr1/clk1 pin: pin, worst_slew_ns, corner
    make_eco_lists.py swaps SLEWS_TSV PINS_TSV OUT_TXT [--cut 0.077]
        buf_12 on the driver of every SRAM address pin above the cut, one line, sorted
    make_eco_lists.py list SLEWS_TSV PINS_TSV OUT_TSV [--band 0.070]
        address pins above the band in PINS_TSV order, slew to 4 decimals, then the clk1 pins
        that appear in SLEWS_TSV

PINS_TSV is the output of scripts/eco/eco_pins.tcl (inst, pin, net, driver, master, distance,
sinks). The rules reproduce the lists behind p63_19ns_eco (docs/evidence/eco_rules_2026-10-24).
Every mode refuses to overwrite its output.
"""
import glob, os, re, sys

def die(m): sys.exit(f"STOP: {m}")

def key(inst, pin): return inst.replace("\\", "") + "/" + pin

def read_pins(p):
    rows = [l.rstrip("\n").split("\t") for l in open(p) if l.strip()]
    bad = [r for r in rows if len(r) != 7]
    if bad: die(f"{p}: {len(bad)} rows without 7 fields (first {bad[0]})")
    if not rows: die(f"{p} is empty")
    return rows

def read_slews(p):
    S = {}
    lines = open(p).read().splitlines()
    if not lines or lines[0] != "pin\tworst_slew_ns\tcorner": die(f"{p}: header is not pin/worst_slew_ns/corner")
    for l in lines[1:]:
        pin, v, c = l.split("\t"); S[pin] = (float(v), c)
    return S

def out_ok(o):
    if os.path.exists(o): die(f"{o} exists")

def slews(run, out):
    out_ok(out)
    steps = sorted(glob.glob(os.path.join(run, "*-openroad-stapostpnr")), key=lambda d: int(os.path.basename(d).split("-")[0]))
    if not steps: die(f"no *-openroad-stapostpnr step in {run}")
    rpts = sorted(glob.glob(os.path.join(steps[-1], "*", "checks.rpt")))
    if not rpts: die(f"no checks.rpt under {steps[-1]}")
    W = {}
    for r in rpts:
        corner = os.path.basename(os.path.dirname(r)); sec = False; n = 0
        for l in open(r):
            if l.startswith("max slew"): sec = True; continue
            if sec and re.match(r"max (cap|fanout)", l): break
            f = l.split()
            if sec and len(f) >= 4 and "VIOLATED" in l and re.search(r"u_sram/(addr[01]\[\d+\]|clk1)$", f[0].replace("\\", "")):
                p = f[0].replace("\\", ""); v = float(f[2]); n += 1
                if p not in W or v > W[p][0]: W[p] = (v, corner)
        print(f"  {corner}: {n} SRAM pin rows")
    if not W: die("no SRAM address or clk1 violators found")
    with open(out, "w") as g:
        g.write("pin\tworst_slew_ns\tcorner\n")
        for p, (v, c) in sorted(W.items(), key=lambda t: -t[1][0]): g.write(f"{p}\t{v:.6f}\t{c}\n")
    na = sum(1 for p in W if "/addr" in p)
    print(f"{steps[-1]}: {len(rpts)} corners; {na} address pins, {len(W) - na} clk1 pins -> {out}")

def swaps(sl, pins, out, cut):
    out_ok(out); S = read_slews(sl); P = read_pins(pins)
    drv = {key(r[0], r[1]): r[3] for r in P if r[1].startswith("addr")}
    A = {p: v for p, (v, c) in S.items() if "/addr" in p}
    miss = sorted(set(A) - set(drv))
    if miss: die(f"{len(miss)} slew pins not in {pins} (first {miss[0]})")
    got = sorted({drv[p] for p, v in A.items() if v > cut})
    open(out, "w").write(" ".join(f"{d} sky130_fd_sc_hd__buf_12" for d in got) + "\n")
    print(f"cut {cut} ns: {sum(1 for v in A.values() if v > cut)} of {len(A)} address pins above, {len(got)} drivers -> {out}")
    for p in sorted(p for p, v in A.items() if v <= cut): print(f"  not above the cut: {p} {A[p]:.4f} ns")

def lst(sl, pins, out, band):
    out_ok(out); S = read_slews(sl); P = read_pins(pins)
    rows = [f"{S[key(r[0], r[1])][0]:.4f}\t" + "\t".join(r) for r in P if r[1].startswith("addr") and key(r[0], r[1]) in S and S[key(r[0], r[1])][0] > band]
    clk = [f"{S[key(r[0], r[1])][0]:.4f}\t" + "\t".join(r) for r in P if r[1] == "clk1" and key(r[0], r[1]) in S]
    open(out, "w").write("\n".join(rows + clk) + "\n")
    print(f"band {band} ns: {len(rows)} address rows, {len(clk)} clk1 rows -> {out}")
    print(f"insert.tcl needs ECO_NADDR={len(rows)} and {len(clk)} clk1 buffer(s)")

def main():
    a = sys.argv[1:]
    def opt(name, d):
        if name in a: i = a.index(name); v = float(a[i + 1]); del a[i:i + 2]; return v
        return d
    if not a: die(__doc__)
    m = a.pop(0)
    if m == "slews" and len(a) == 2: slews(*a)
    elif m == "swaps": c = opt("--cut", 0.077); swaps(*a, c) if len(a) == 3 else die("swaps SLEWS PINS OUT")
    elif m == "list": b = opt("--band", 0.070); lst(*a, b) if len(a) == 3 else die("list SLEWS PINS OUT")
    else: die("mode is slews, swaps or list")

if __name__ == "__main__":
    main()
