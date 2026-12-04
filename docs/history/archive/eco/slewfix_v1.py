#!/usr/bin/env python3
"""List the max-slew violators that the address-pin ECO does not cover.

    slewfix_v1.py RUN_DIR OUT_TSV

Reads checks.rpt of every corner in the run's last *-openroad-stapostpnr step and writes
one row per pin that violates max slew at any corner and is not an SRAM addr0 or addr1 pin
(those stay with make_eco_lists.py and W-SLEW). An SRAM clock pin over its limit stops the script:

    kind  inst  pin  worst_slew_ns  limit_ns  corner

kind is "sram" for an SRAM input pin (a buffer goes at the macro edge next to the pin) and
"net" for a standard-cell pin (slew_buffers_v1.tcl finds the pin's net and buffers it at the
driver; several rows of one net give one buffer). Refuses to overwrite OUT_TSV.
"""
import glob, os, re, sys

def die(m): sys.exit(f"STOP: {m}")

def main():
    if len(sys.argv) != 3: die("usage: slewfix_v1.py RUN_DIR OUT_TSV")
    run, out = sys.argv[1], sys.argv[2]
    if os.path.exists(out): die(f"{out} exists")
    steps = sorted(glob.glob(os.path.join(run, "*-openroad-stapostpnr")), key=lambda d: int(os.path.basename(d).split("-")[0]))
    if not steps: die(f"no *-openroad-stapostpnr step in {run}")
    rpts = sorted(glob.glob(os.path.join(steps[-1], "*", "checks.rpt")))
    if not rpts: die(f"no checks.rpt under {steps[-1]}")
    W = {}
    for r in rpts:
        corner = os.path.basename(os.path.dirname(r)); sec = False; n = 0; skip = 0; seen = False
        for l in open(r):
            if l.startswith("max slew"): sec = True; seen = True; continue
            if sec and re.match(r"max (cap|fanout)", l): break
            f = l.split()
            if not (sec and len(f) >= 4 and "VIOLATED" in l): continue
            p = f[0].replace("\\", "")
            try: lim, v = float(f[1]), float(f[2])
            except ValueError: die(f"{r}: cannot read limit/slew in: {l.strip()}")
            if re.search(r"u_sram/addr[01]\[\d+\]$", p): skip += 1; continue
            if re.search(r"u_sram/clk[01]$", p): die(f"{corner}: SRAM clock pin {p} at {v} ns over {lim}; needs a clock buffer, not this list")
            if "/" not in p: die(f"{r}: pin without inst/pin: {p}")
            inst, pin = p.rsplit("/", 1); n += 1
            if p not in W or v > W[p][0]: W[p] = (v, lim, corner, "sram" if inst.endswith("u_sram") else "net", inst, pin)
        if not seen: die(f"{r}: no max slew section")
        print(f"  {corner}: {n} rows to fix, {skip} address rows left to W-SLEW")
    rows = sorted(W.values(), key=lambda t: (t[3], -t[0]))
    with open(out, "w") as g:
        g.write("kind\tinst\tpin\tworst_slew_ns\tlimit_ns\tcorner\n")
        for v, lim, c, k, i, p in rows: g.write(f"{k}\t{i}\t{p}\t{v:.6f}\t{lim:.6f}\t{c}\n")
    ns = sum(1 for r in rows if r[3] == "sram")
    print(f"{steps[-1]}: {len(rpts)} corners; {ns} sram pins, {len(rows) - ns} standard-cell pins -> {out}")

if __name__ == "__main__": main()
