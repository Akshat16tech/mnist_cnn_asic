# EM of the s2b power grid against the tech LEF limits

em_check.py reads the per-segment currents of the static IR run in ir_em_s2b_2026-10-30, which had sources at the die edge, ff_n40C_1v95 and default activity. The two CSVs are not in the repo; that folder's EXTERNAL.txt gives em_edge_VDD.csv as b5c5a66474c81787 and em_edge_VSS.csv as 8425b6e205a52ecb, and both were checked before this run. Currents in the CSVs are in A.

The limits are the DCCURRENTDENSITY AVERAGE values of sky130_fd_sc_hd__nom.tlef, given at Tj = 90 C. They are 2.8 mA/um on met1, 6.8 on met4, 10.17 on met5, and per cut 0.29 for via, 0.48 for via2 and via3, 2.49 for via4. Each wire segment is checked at the narrowest width its layer has in the grid: 0.48 um for the met1 rails and 1.6 um for the met4 and met5 core ring, where the straps are 3.0 um.

vias.tcl lists the power vias of the final odb (vias.txt). The generated names carry the cut array, 1 x 9 for via, 1 x 7 for via2 and via3, 1 x 1 for via4. The via counts equal the via segment counts in the CSVs, 7,680 rail stacks and 1,326 via4 on VDD, so each via segment is one array and its current is taken as shared by its cuts.

| Segment | Worst VDD (mA) | Worst VSS (mA) | Limit (mA) | Worst share |
|---|---|---|---|---|
| via4, 1 cut | 1.1280 | 1.1540 | 2.490 | 46.3 % |
| met4 wire at 1.6 um | 0.8058 | 0.9495 | 10.880 | 8.7 % |
| met1 rail at 0.48 um | 0.1130 | 0.0409 | 1.344 | 8.4 % |
| via, 9 cuts | 0.1570 | 0.0490 | 2.610 | 6.0 % |
| met5 wire at 1.6 um | 0.6581 | 0.7600 | 16.272 | 4.7 % |
| via2, 7 cuts | 0.1570 | 0.0490 | 3.360 | 4.7 % |
| via3, 7 cuts | 0.1570 | 0.0490 | 3.360 | 4.7 % |

Every segment is inside its limit. The tightest is a single-cut via4 near the middle of the die, at (1531.38, 1028.16) on VSS and (1526.68, 1025.10) on VDD, at 46.3 percent.

Not covered: currents from real switching activity, RMS and peak limits, the difference between the -40 C corner of the currents and the 90 C of the limits, and EM on signal and clock nets. em_check.txt is the script output.

Correction, 2026-12-24: the grid has no core ring (FP_PDN_CORE_RING False, pdn_summary_s2b_2026-11-21/README.md:12). Its met4 and met5 straps are 3.0 um wide, so the two rows at 1.6 um overstate the share. At 3.0 um the worst is 4.7 % on met4, 0.9495 of 20.400 mA, and 2.5 % on met5, 0.7600 of 30.510 mA. The rows for met1 and the vias do not change.
