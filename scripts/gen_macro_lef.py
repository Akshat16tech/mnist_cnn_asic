#!/usr/bin/env python3
"""Generate sky130 macro LEF abstracts at realistic SRAM density.
Density target 0.4 bits/um2 (OpenRAM sky130 reference range 0.3-0.5).
Adds OBS on met1/met2 -- real SRAM macros block lower routing layers."""

PITCH, PW, PH, RAIL = 2.72, 0.32, 0.32, 4.0

def pins(name, w, h, siglist):
    L = [f"MACRO {name}", "  CLASS BLOCK ;", "  ORIGIN 0.0 0.0 ;",
         f"  FOREIGN {name} 0.0 0.0 ;", f"  SIZE {w}.0 BY {h}.00 ;",
         "  SYMMETRY X Y ;"]
    for pn, use, d in [("VDD","POWER","INOUT"), ("VSS","GROUND","INOUT")]:
        y0, y1 = (h-RAIL, h) if pn=="VDD" else (0.0, RAIL)
        L += [f"  PIN {pn}", f"    DIRECTION {d} ;", f"    USE {use} ;",
              "    PORT", "      LAYER met1 ;",
              f"        RECT 0.0 {y0} {w}.0 {y1} ;", "    END", f"  END {pn}"]
    y = RAIL + 0.28
    for sig, direction in siglist:
        L += [f"  PIN {sig}", f"    DIRECTION {direction} ;", "    USE SIGNAL ;",
              "    PORT", "      LAYER met1 ;",
              f"        RECT 0.0 {y:.2f} {PW} {y+PH:.2f} ;", "    END", f"  END {sig}"]
        y += PITCH
    # OBS: block met1/met2 over the macro body, leaving the pin strip clear
    L += ["  OBS", "    LAYER met1 ;",
          f"      RECT 3.0 {RAIL} {w}.0 {h-RAIL} ;",
          "    LAYER met2 ;",
          f"      RECT 3.0 {RAIL} {w}.0 {h-RAIL} ;", "  END"]
    L += [f"END {name}", ""]
    return L, y

def bus(base, hi, d):  return [(f"{base}[{i}]", d) for i in range(hi+1)]

SPECS = {
 "weight_rom": (540, [("clk","INPUT")] + bus("addr",15,"INPUT")
                     + bus("data_out",7,"OUTPUT")),
 "image_buffer": (130, [("clk","INPUT"),("rst","INPUT"),("wr_en","INPUT"),
                     ("rd_en","INPUT")] + bus("wr_addr",9,"INPUT")
                     + bus("rd_addr",9,"INPUT") + bus("wr_data",7,"INPUT")
                     + bus("rd_data",7,"OUTPUT")),
 "feature_buffer": (580, [("clk","INPUT"),("rst","INPUT"),("wr_en","INPUT"),
                     ("wr_bank_sel","INPUT"),("rd_en","INPUT"),
                     ("rd_bank_sel","INPUT")] + bus("wr_addr",12,"INPUT")
                     + bus("rd_addr",12,"INPUT") + bus("wr_data",7,"INPUT")
                     + bus("rd_data",7,"OUTPUT")),
}
BITS = {"weight_rom":114752, "image_buffer":6272, "feature_buffer":131072}

print("VERSION 5.7 ;\nBUSBITCHARS \"[]\" ;\nDIVIDERCHAR \"/\" ;\n")
for nm,(sz,sigs) in SPECS.items():
    lines, yend = pins(nm, sz, sz, sigs)
    open(f"pnr/openlane/macro_views_v2/{nm}.lef","w").write("\n".join(lines))
    print(f"{nm:16s} {sz}x{sz}  {len(sigs)} sig pins  "
          f"pin extent {yend:.1f}um (fits: {yend < sz-RAIL})  "
          f"{BITS[nm]/(sz*sz):.2f} bits/um2")
