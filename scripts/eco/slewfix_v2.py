#!/usr/bin/env python3
"""List the max-slew violators that the address-pin ECO does not cover (v2, 10-28).

    slewfix_v2.py RUN_DIR OUT_TSV [--add EXTRA_TSV]

Same as slewfix_v1.py, with two changes for ECO pass 3:
  - an SRAM clk0/clk1 pin over the limit becomes a "sramclk" row (a clkbuf_16 at the macro edge)
    instead of stopping the script;
  - --add appends the rows of another TSV with the same header (the clkpins_v1.py list), skipping any
    inst/pin already listed, so one pin never gets two buffers.
Columns: kind inst pin worst_slew_ns limit_ns corner. Address pins (addr0/addr1) stay with W-SLEW.
Refuses to overwrite OUT_TSV.
"""
import glob, os, re, sys

HDR = "kind\tinst\tpin\tworst_slew_ns\tlimit_ns\tcorner"

def die(m): sys.exit(f"STOP: {m}")

def main():
    a = sys.argv[1:]; add = None
    if "--add" in a: i = a.index("--add"); add = a[i + 1]; del a[i:i + 2]
    if len(a) != 2: die("usage: slewfix_v2.py RUN_DIR OUT_TSV [--add EXTRA_TSV]")
    run, out = a
    if os.path.exists(out): die(f"{out} exists")
    steps = sorted(glob.glob(os.path.join(run, "*-openroad-stapostpnr")), key=lambda d: int(os.path.basename(d).split("-")[0]))
    if not steps: die(f"no *-openroad-stapostpnr step in {run}")
    rpts = sorted(glob.glob(os.path.join(steps[-1], "*", "checks.rpt")))
    if not rpts: die(f"no checks.rpt under {steps[-1]}")
    W = {}
    for r in rpts:
        corner = os.path.basename(os.path.dirname(r)); sec = False; n = 0; skip = 0; nc = 0; seen = False
        for l in open(r):
            if l.startswith("max slew"): sec = True; seen = True; continue
            if sec and re.match(r"max (cap|fanout)", l): break
            f = l.split()
            if not (sec and len(f) >= 4 and "VIOLATED" in l): continue
            p = f[0].replace("\\", "")
            try: lim, v = float(f[1]), float(f[2])
            except ValueError: die(f"{r}: cannot read limit/slew in: {l.strip()}")
            if re.search(r"u_sram/addr[01]\[\d+\]$", p): skip += 1; continue
            if "/" not in p: die(f"{r}: pin without inst/pin: {p}")
            inst, pin = p.rsplit("/", 1); n += 1
            if inst.endswith("u_sram"): k = "sramclk" if re.fullmatch(r"clk[01]", pin) else "sram"
            else: k = "net"
            nc += k == "sramclk"
            if p not in W or v > W[p][0]: W[p] = (v, lim, corner, k, inst, pin)
        if not seen: die(f"{r}: no max slew section")
        print(f"  {corner}: {n} rows to fix ({nc} SRAM clock pins), {skip} address rows left to W-SLEW")
    order = {"sram": 0, "sramclk": 1, "net": 2}
    rows = [(k, i, p, f"{v:.6f}", f"{lim:.6f}", c) for v, lim, c, k, i, p in sorted(W.values(), key=lambda t: (order[t[3]], -t[0]))]
    extra = 0; dup = 0
    if add:
        L = open(add).read().splitlines()
        if not L or L[0] != HDR: die(f"{add}: header is not {HDR}")
        have = {(r[1], r[2]) for r in rows}
        for l in L[1:]:
            if not l.strip(): continue
            f = l.split("\t")
            if len(f) != 6: die(f"{add}: not 6 columns: {l}")
            if (f[1], f[2]) in have: dup += 1; print(f"  --add: {f[1]}/{f[2]} already listed, kept the slew row"); continue
            rows.append(tuple(f)); have.add((f[1], f[2])); extra += 1
    with open(out, "w") as g:
        g.write(HDR + "\n")
        for r in rows: g.write("\t".join(r) + "\n")
    kinds = {}
    for r in rows: kinds[r[0]] = kinds.get(r[0], 0) + 1
    print(f"{steps[-1]}: {len(rpts)} corners; rows {len(rows)} ({', '.join(f'{k} {kinds[k]}' for k in sorted(kinds))}); "
          f"{extra} added from --add, {dup} duplicates skipped -> {out}")

if __name__ == "__main__": main()
