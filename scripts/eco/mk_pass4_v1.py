#!/usr/bin/env python3
"""ECO pass 4 list for the final layout (10-29).

    mk_pass4_v1.py BASE_TSV RESCAN_TSV PASS3_ECO_LOG FLOW_NL_V OUT_TSV

BASE_TSV    the pass-3 list made from the flow run (78 rows)
RESCAN_TSV  margin_scan_v2 rows of the pass-3 layout (rows still over 0.60 ns)
PASS3_ECO_LOG  eco.log of pass 3 (maps eco_sN back to the SRAM pin it was put in front of)
FLOW_NL_V   netlist of the flow run that pass 4 starts from

Rows written (header kind inst pin worst_slew_ns limit_ns corner):
 1. every BASE_TSV row;
 2. an sram row for every u_feat_buf din0 pin of the 8 feature SRAMs not already listed
    (worst_slew_ns "all_din0", corner "rule"), so the reroute cannot push an unbuffered one over;
    a pin tied to a constant is skipped and printed;
 3. for each RESCAN_TSV row on an eco_sN input: a net row on the SRAM pin that eco_sN was placed
    for, so slew_buffers_v3.tcl upsizes (or buffers) the driver of that din0 net in the flow run;
 4. every other RESCAN_TSV row as it is, after checking its instance is in FLOW_NL_V.
Order: sram, sramclk, net (the order slew_buffers_v3.tcl names its buffers in).
Refuses to overwrite OUT_TSV; stops on anything it cannot map.
"""
import os, re, sys

HDR = "kind\tinst\tpin\tworst_slew_ns\tlimit_ns\tcorner"
def die(m): sys.exit(f"STOP: {m}")

def rows(p):
    L = open(p).read().splitlines()
    if not L or L[0] != HDR: die(f"{p}: header is not {HDR}")
    out = []
    for l in L[1:]:
        if not l.strip(): continue
        f = l.split("\t")
        if len(f) != 6: die(f"{p}: not 6 columns: {l}")
        out.append(f)
    return out

def main():
    if len(sys.argv) != 6: die("usage: mk_pass4_v1.py BASE_TSV RESCAN_TSV PASS3_ECO_LOG FLOW_NL_V OUT_TSV")
    base, resc, elog, nlv, out = sys.argv[1:]
    if os.path.exists(out): die(f"{out} exists")
    B = rows(base); R = rows(resc)
    emap = {}
    for l in open(elog, errors="replace"):
        m = re.match(r"ECO: slew sram (\S+)/(\S+) \(.*\) on \S+: (eco_s\d+) ", l)
        if m: emap[m.group(3)] = (m.group(1), m.group(2))
    if not emap: die(f"{elog}: no 'slew sram' lines")
    nl = open(nlv, errors="replace").read()
    insts = set(x.lstrip("\\") for x in re.findall(r"^\s*sky130_\w+\s+(\S+)\s*\(", nl, re.M))
    if not insts: die(f"{nlv}: no instances parsed")
    have = {(r[0], r[1], r[2]) for r in B}
    sram_new, net_new = [], []
    # 3 and 4. pass-3 leftovers (first, so a din0 pin still over the margin keeps its slew)
    for r in R:
        k, inst, pin = r[0], r[1], r[2]
        if k == "net" and re.fullmatch(r"eco_s\d+", inst):
            if inst not in emap: die(f"{inst} is not an SRAM-pin buffer in {elog}")
            si, sp = emap[inst]
            key = ("net", si, sp)
            if key in have: continue
            net_new.append(["net", si, sp, r[3], r[4], r[5] + f" (was {inst}/{pin})"]); have.add(key)
            print(f"  {inst}/{pin} {r[3]} -> net row on {si}/{sp}")
            continue
        if inst not in insts and not inst.endswith("u_sram"): die(f"{inst} (row {k} {inst}/{pin}) is not in {nlv}")
        if (k, inst, pin) in have: continue
        (sram_new if k == "sram" else net_new).append(r); have.add((k, inst, pin))
    # 2. all feature-SRAM din0 pins
    for k in range(8):
        inst = f"u_feat_buf.g_sram[{k}].u_sram"
        m = re.search(r"sky130_sram_1kbyte_1rw1r_8x1024_8\s+\\?" + re.escape(inst) + r"\s*\((.*?)\);", nl, re.S)
        if not m: die(f"{inst} not found in {nlv}")
        d = re.search(r"\.din0\(\{([^}]*)\}\)", m.group(1))
        if not d: die(f"{inst}: din0 is not a {{...}} concatenation in {nlv}")
        bits = [b.strip() for b in d.group(1).split(",")]
        if len(bits) != 8: die(f"{inst}: din0 has {len(bits)} bits")
        for i, net in enumerate(reversed(bits)):          # concatenation is MSB first
            pin = f"din0[{i}]"
            if re.match(r"\d+'[bh]", net): print(f"  skip {inst}/{pin}: tied to {net}"); continue
            if ("sram", inst, pin) in have: continue
            sram_new.append(["sram", inst, pin, "all_din0", "-", "rule"]); have.add(("sram", inst, pin))
    order = {"sram": 0, "sramclk": 1, "net": 2}
    allr = sorted(B + sram_new + net_new, key=lambda r: order[r[0]])
    with open(out, "w") as g:
        g.write(HDR + "\n")
        for r in allr: g.write("\t".join(r) + "\n")
    c = {}
    for r in allr: c[r[0]] = c.get(r[0], 0) + 1
    print(f"base {len(B)}, added sram {len(sram_new)}, added net {len(net_new)}; total {len(allr)} ({', '.join(f'{k} {c[k]}' for k in sorted(c))}) -> {out}")

if __name__ == "__main__": main()
