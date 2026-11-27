# Static IR and EM of s2b with two source models

ir_em_act.tcl loads the final s2b odb, the max SPEF, the flow's copy of the SDC (final/sdc), the ff_n40C_1v95 standard-cell liberty and the TT SRAM liberty and propagates the clock. It then runs analyze_power_grid with EM on for VDD and VSS at 1.95 V. ir_edge_default.tcl and ir_straps_default.tcl set its inputs and the source model. No VCD or activity file is loaded, so the currents come from the default switching activity of the tool.

cpg.tcl checks that every shape of both nets is connected (CPG VDD OK, CPG VSS OK, cpg.log) and writes the edge source files, 114 VDD and 110 VSS sources at the die edge (vsrc_edge_VDD.loc, vsrc_edge_VSS.loc). vsrc_edge.log lists the strap ports and pitches they are taken from.

| Sources | Net | Worst drop (mV) | Average drop (mV) |
|---|---|---|---|
| Die edge | VDD | 1.79 | 0.845 |
| Die edge | VSS | 1.73 | 0.859 |
| Straps, track pitch 12 | VDD | 0.284 | 0.00329 |
| Straps, track pitch 12 | VSS | 0.320 | 0.00355 |

The error reports of all 4 runs are empty. The EM files give the current in each grid segment, about 148,000 per net. With edge sources the largest segment current is 1.13 mA on VDD and 1.15 mA on VSS. No current-density limit is applied in these files.

The voltage and EM CSV files (8 files) are not committed. EXTERNAL.txt lists them with their sha256.

Not covered: currents from real switching activity and dynamic drop.

Correction: each source sits at a met5 strap end, not only at the die edge. 106 of the 114 VDD and 104 of the 110 VSS sources are within 30 um of the core edge; 8 VDD and 6 VSS sources lie inside the core. The results above are unchanged.
