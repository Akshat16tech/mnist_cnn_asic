#!/usr/bin/env python3
"""Pre-flight config gate for the SRAM line.

REWRITTEN 2026-08-26. The previous version encoded the RETIRED canonical-line
policy: it required the three *_bb.v blackbox stubs in VERILOG_FILES and
asserted len(EXTRA_LEFS)==3 against three hand-generated macro abstracts. That
policy is now wrong in every particular, and the check would have failed on
every invocation against the config actually being run -- the same
always-ringing-alarm failure mode flow_guard.py was rewritten to escape.

The canonical line is retired because real sky130 SRAM is 455.3 x 446.46 um per
1 kB instance, against abstracts of 580x580 / 540x540 / 130x130. Substituting
real parts needs 4,675,509 um^2 against a 3,028,040 um^2 die -- 1.54x the whole
chip. See docs/RETIRED_CANONICAL.md.

THE SRAM-LINE INVARIANT, which this file now gates:
  1. The PDK SRAM LEF is in EXTRA_LEFS. Without it the macros have no abstract.
  2. NO *_bb.v appears in VERILOG_FILES. The blackbox stubs belong to the dead
     line; with them, feature_buffer/image_buffer synthesise to nothing.
  3. The behavioural memory wrappers ARE in VERILOG_FILES, so feature_buffer and
     image_buffer instantiate real sky130_sram_1kbyte_1rw1r_8x1024_8 macros, and
     weight_buffer adds two more that hold the weights the host streams in over
     AXI (weight_rom, which synthesised the weights to logic, is history).
  4. EXTRA_LIBS is non-empty. Without Liberty the macros are STA blackboxes and
     every timing number is fabric-only, which is defect D1 of the dead line.
  5. EXTRA_VERILOG_MODELS points at rtl/sram_models/, the LOCAL copy. The PDK
     copy has no timescale (iverilog defaults to 1s/1ps and DELAY=3 becomes 3
     SECONDS) and no '/// sta-blackbox' marker (OpenSTA's Verilog reader rejects
     it at 'parameter RAM_DEPTH = 1 << ADDR_WIDTH;').
  6. Every path referenced actually exists on disk.

Usage:  python3 scripts/preflight.py [config.json]
Exits 1 on any violation.
"""
import json, os, sys

CFG = sys.argv[1] if len(sys.argv) > 1 else "pnr/openlane/config.json"

SRAM_LEF_NAME = "sky130_sram_1kbyte_1rw1r_8x1024_8.lef"
LOCAL_MODEL   = "rtl/sram_models/sky130_sram_1kbyte_1rw1r_8x1024_8.v"
WRAPPERS      = ("feature_buffer.v", "image_buffer.v", "weight_buffer.v")


def main():
    if not os.path.exists(CFG):
        print(f"PREFLIGHT FAILED:\n  - config not found: {CFG}")
        sys.exit(1)

    c = json.load(open(CFG))
    errs = []

    vfiles = c.get("VERILOG_FILES", [])
    names  = [os.path.basename(f) for f in vfiles]

    # 2. no blackboxes
    for n in names:
        if n.endswith("_bb.v"):
            errs.append(f"blackbox {n} in VERILOG_FILES -- canonical-line file, "
                        f"the sram line uses behavioural wrappers")

    # 3. wrappers present
    for w in WRAPPERS:
        if w not in names:
            errs.append(f"missing {w} in VERILOG_FILES")

    # 1. PDK SRAM LEF
    lefs = c.get("EXTRA_LEFS", [])
    if not any(os.path.basename(l) == SRAM_LEF_NAME for l in lefs):
        errs.append(f"EXTRA_LEFS does not contain {SRAM_LEF_NAME}")

    # 4. Liberty
    libs = c.get("EXTRA_LIBS") or []
    if not libs:
        errs.append("EXTRA_LIBS empty -- macros would be STA blackboxes, "
                    "every timing number fabric-only")

    # 5. local sram model, not the PDK copy
    models = c.get("EXTRA_VERILOG_MODELS") or []
    if not any(m.endswith(LOCAL_MODEL) for m in models):
        errs.append(f"EXTRA_VERILOG_MODELS must point at {LOCAL_MODEL} "
                    f"(local copy: timescale + sta-blackbox marker), not the PDK copy")

    # 6. every referenced path exists
    mpc = c.get("MACRO_PLACEMENT_CFG", "")
    pdn = c.get("FP_PDN_CFG", "")
    for f in (list(lefs) + list(vfiles) + list(libs) + list(models)
              + list(c.get("EXTRA_GDS_FILES") or [])
              + list(c.get("EXTRA_SPICE_MODELS") or [])
              + [mpc, pdn]):
        if f and not os.path.exists(f):
            errs.append(f"missing file: {f}")

    # informational: macro count declared in the placement cfg
    n_macros = 0
    if mpc and os.path.exists(mpc):
        with open(mpc) as f:
            n_macros = sum(1 for l in f if l.strip() and not l.strip().startswith("#"))

    if errs:
        print("PREFLIGHT FAILED:")
        for e in errs:
            print("  -", e)
        sys.exit(1)

    print(f"PREFLIGHT OK -- sram line: real PDK SRAM LEF + Liberty present, "
          f"no blackboxes, {n_macros} macro placement(s), all paths exist")


if __name__ == "__main__":
    main()
