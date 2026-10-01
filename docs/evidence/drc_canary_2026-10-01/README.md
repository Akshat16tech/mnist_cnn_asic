# DRC canary: a planted met1 spacing violation is caught by both signoff DRC checks (2026-10-01)

Question: do the two DRC checks that signed off so_ef854d9_eco2 report a violation when one
exists? The checks are KLayout sky130A_mr.drc on the GDS, and the hybrid Magic DRC on the DEF
(standard cells from full mag views, SRAMs from LEF; scripts/magic_drc_hybrid.sh).

Method: two met1 rectangles, 1.14 x 0.14 um each and 0.10 um apart (met1 minimum spacing is
0.14 um), at x 9.93-11.07 um, y 9.93-10.07 and 10.17-10.31 um, in an area that holds no shape
except the die boundary (plant_gds2.log). The fault is planted twice because the checks read
different inputs: into a copy of final/klayout_gds for KLayout (verify_gds.py read it back:
top-cell met1 shapes +2), and as two routed nets canary_a and canary_b in a copy of final/def
for hybrid Magic (def_patch.txt). Both checks ran unchanged (run_canary.sh): the KLayout command
from 19-klayout-drc/COMMANDS with only the input and report paths changed, and
magic_drc_hybrid.sh on a run folder holding the copied resolved.json and the planted DEF.

Result:
- KLayout: 1 violation, m1.2, the edge pair at y 10.07 / 10.17 across x 9.93-11.07; 0 elsewhere
  (816 s).
- Hybrid Magic: COUNT 2, both met1.2, at x 9.93-11.07, y 10.03-10.07 and 10.17-10.21; 0
  elsewhere (678 s).
On the unmodified database both checks report 0 (KLayout on the same GDS in Pack A;
signoff_run10_eco_2026-09-30/magic_drc_hybrid_eco2.rpt). Both checks catch the fault at its
coordinates.

Files: plant_gds2.py and plant_gds2.log (planting), verify_gds.py, def_patch.txt, run_canary.sh,
result.csv, klayout/ (report and log), magic/ (report and log), magic_console.txt, guard/,
MANIFEST.sha256 (also lists the planted GDS and DEF, kept outside the repository).
