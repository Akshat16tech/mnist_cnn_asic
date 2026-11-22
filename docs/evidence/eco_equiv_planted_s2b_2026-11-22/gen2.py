import json, re, subprocess, sys
cfgp, nl, out = sys.argv[1:4]
c = json.load(open(cfgp))
pdk = out + "/formal_pdk.v"
subprocess.check_call(["eqy.formal_pdk_proc", "--output", pdk] + c["CELL_VERILOG_MODELS"])
s = open(nl).read()

def swap(s, cells, p1, p2):
    for cell in cells:
        m = re.search(r"\b" + cell + r"\s+(\S+)\s*\((.*?)\);", s, re.S)
        if m:
            blk = m.group(0)
            a = re.search(r"\." + p1 + r"\(([^()]*)\)", blk)
            b = re.search(r"\." + p2 + r"\(([^()]*)\)", blk)
            nb = blk.replace(a.group(0), "." + p1 + "(@@B@@)").replace(b.group(0), "." + p2 + "(" + a.group(1) + ")").replace("@@B@@", b.group(1))
            return s.replace(blk, nb, 1), cell, m.group(1), a.group(1).strip(), b.group(1).strip()
    raise SystemExit("no cell of " + str(cells))

for tag, cells, p1, p2 in (("benign", ["sky130_fd_sc_hd__nand2_1", "sky130_fd_sc_hd__nand2_2"], "A", "B"),
                           ("planted", ["sky130_fd_sc_hd__mux2_1", "sky130_fd_sc_hd__mux2_2", "sky130_fd_sc_hd__mux2i_1"], "A0", "A1")):
    g, cell, inst, na, nb = swap(s, cells, p1, p2)
    open(f"{out}/gate_{tag}.v", "w").write(g)
    print(f"{tag}: {cell} {inst} {p1}={na} and {p2}={nb} swapped")
    defs = c["VERILOG_DEFINES"] + ["PDK_" + c["PDK"], "SCL_" + c["STD_CELL_LIBRARY"], "__openlane__", "__pnr__"]
    L = ["[script]"] + ["verilog_defines -D" + d for d in defs]
    L += ["read_liberty -lib -ignore_miss_dir -setattr blackbox " + f for f in (c.get("EXTRA_LIBS") or ["/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib"])]
    L += ["read_verilog -sv -lib " + f for f in (c.get("EXTRA_VERILOG_MODELS") or [])] + ["blackbox"]
    L += ["[gold]", "read_verilog -formal -sv " + pdk, "read_verilog -formal -sv " + nl]
    L += ["[gate]", "read_verilog -formal -sv " + pdk, "read_verilog -formal -sv " + f"{out}/gate_{tag}.v"]
    L += ["[script]", "hierarchy -top " + c["DESIGN_NAME"], "proc", "prep -top %s -flatten" % c["DESIGN_NAME"], "memory_map", "opt -full", "async2sync"]
    L += ["[strategy sat]", "use sat", "depth 10", "[strategy sby]", "use sby", "depth 5", "engine smtbmc z3"]
    open(f"{out}/{tag}.eqy", "w").write("\n".join(L) + "\n")
