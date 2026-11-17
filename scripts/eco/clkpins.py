#!/usr/bin/env python3
"""List SRAM clock pins whose clock net collected antenna diodes in an ECO.

    clkpins_v1.py ECO_NL_V OUT_TSV [--min 3] [--max-fanout 16]

Reads the ECO netlist (eco.nl.v of antenna_post_route.sh) and writes rows for slew_buffers_v2.tcl:
    sramclk  inst  clk0|clk1  diodes=N  loads=M  eco
for every SRAM clk0/clk1 pin on a net that has at least --min diodes, or whose loads (diodes
included) exceed --max-fanout. Also prints every clock net over --max-fanout so a net with no SRAM
pin is not missed (those stop the script: they need another fix). Refuses to overwrite OUT_TSV.
"""
import os, re, sys

def die(m): sys.exit(f"STOP: {m}")

def main():
    a = sys.argv[1:]
    def opt(n, d):
        if n in a: i = a.index(n); v = a[i + 1]; del a[i:i + 2]; return int(v)
        return d
    mn = opt("--min", 3); mf = opt("--max-fanout", 16)
    if len(a) != 2: die("usage: clkpins_v1.py ECO_NL_V OUT_TSV [--min 3] [--max-fanout 16]")
    nl, out = a
    if os.path.exists(out): die(f"{out} exists")
    t = open(nl).read()
    nets = {}
    for cell, inst, body in re.findall(r'(sky130_\w+)\s+(\S+)\s*\(([^;]*)\);', t):
        for pin, net in re.findall(r'\.(\w+)\(([^)]*)\)', body):
            nets.setdefault(net.strip(), []).append((cell, inst.lstrip("\\"), pin))
    if not nets: die(f"no cells parsed from {nl}")
    rows = []; other = []
    for n, L in nets.items():
        d = sum(1 for c, i, p in L if "diode" in c)
        loads = sum(1 for c, i, p in L if p not in ("X", "Y", "Q", "Q_N", "HI", "LO"))
        clk = [(i, p) for c, i, p in L if "sram" in c and p in ("clk0", "clk1")]
        if clk and (d >= mn or loads > mf):
            for i, p in clk: rows.append((d, i, p, loads, n))
        elif n.startswith("clknet") and loads > mf:
            other.append((n, loads, d))
    for n, l, d in other: print(f"clock net over fanout without an SRAM pin: {n} loads {l} diodes {d}")
    with open(out, "w") as g:
        g.write("kind\tinst\tpin\tworst_slew_ns\tlimit_ns\tcorner\n")
        for d, i, p, l, n in sorted(rows, reverse=True): g.write(f"sramclk\t{i}\t{p}\tdiodes={d}\tloads={l}\teco\n")
    print(f"{nl}: {len(rows)} SRAM clock pins (min {mn} diodes or loads > {mf}) -> {out}")
    for d, i, p, l, n in sorted(rows, reverse=True): print(f"  {i}/{p} on {n}: diodes {d}, loads {l}")
    if other: die(f"{len(other)} clock nets over fanout without an SRAM pin")

if __name__ == "__main__": main()
