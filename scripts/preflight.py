#!/usr/bin/env python3
"""Pre-flight config gate. Exits non-zero if the PnR config would
infer memories as flops instead of instantiating macros (the defect
that produced golden_v1: 894,741 instances, 674,597 DRC violations)."""
import json,sys,os
c=json.load(open('pnr/openlane/config.json'))
errs=[]
v=c.get("VERILOG_FILES",[])
names=[f.split('/')[-1] for f in v]
for m in ("weight_rom","feature_buffer","image_buffer"):
    if f"{m}.v" in names:   errs.append(f"behavioral {m}.v in VERILOG_FILES")
    if f"{m}_bb.v" not in names: errs.append(f"missing {m}_bb.v")
if len(c.get("EXTRA_LEFS",[]))!=3: errs.append("EXTRA_LEFS != 3")
for f in c.get("EXTRA_LEFS",[])+v+[c.get("MACRO_PLACEMENT_CFG","")]:
    if f and not os.path.exists(f): errs.append(f"missing file: {f}")
if errs:
    print("PREFLIGHT FAILED:"); [print("  -",e) for e in errs]; sys.exit(1)
print("PREFLIGHT OK — macros blackboxed, 3 LEFs present, all paths exist")
