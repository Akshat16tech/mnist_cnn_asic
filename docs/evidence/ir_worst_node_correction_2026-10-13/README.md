# Correction: location of the worst static IR-drop node at 19 ns (2026-10-13)

This corrects one sentence of docs/evidence/ir_em_19ns_2026-10-08/README.md (commit 66ed889, line 43). That file is
evidence and is not edited; this folder and its ledger row supersede the location it gives.

What line 43 says: the worst node "is now at (796.26, 1112.48) um (clkbuf_5_21__f_clk, default)", in the paragraph
about the edge-fed VSS worst case of 1.34 mV.

What the tool output says (extract.txt, re-read from the committed files):
- default/ir_report.out line 11, from the per-instance voltage file v_edge_VSS.csv: VSS worst 0.001338 V at
  (796.2600, 1115.2000) um, clkbuf_5_21__f_clk/VGND on li1.
- (796.2600, 1112.4800) um is the VDD worst node, line 10: clkbuf_5_21__f_clk/VPWR at 1.948679 V, a 1.321 mV drop from
  1.95 V. Same cell, the other supply pin, one row height (2.72 um) away.
- 1.34 mV is the PDNSim log value printed to 3 digits (runs/ir_edge_default.log: Worstcase IR drop: 1.34e-03 V). The
  voltage file gives 1.338 mV; 1.49 % of the 90 mV budget either way.
- The next VSS nodes are 1.311 mV (TAP_TAPCELL_ROW_397_20463 and FILLER_397_1653), next to the worst cell.

Nothing else in that README changes: power, budget use, EM usage and the decision stand.

How it was found: the L13 IR-map script first gated on the README location and stopped (l13_gate/ir_map_readme_gate.sh and
l13_log.txt); gated on ir_report.out it passed (l13_gate/ir_map.sh and l13b_log.txt). Lesson: gate on the file closest to
the tool output, not on prose written from it.
