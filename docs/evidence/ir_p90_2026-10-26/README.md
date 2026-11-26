# Static IR and EM on p90_19ns_ring_c40h10_ant

p90_19ns_ring_c40h10_ant is the ring floorplan with the 10 um macro halo after the antenna ECO, the Stage 2 layout
picked in ring_floorplan_2026-10-25. That folder measured static IR only on p87_19ns_ring_c40. This one measures it
on p90's final database with the same scripts and settings as ir_p87c40.

Inputs are final/odb and final/spef/max of p90_19ns_ring_c40h10_ant, sky130_fd_sc_hd__ff_n40C_1v95 (the highest
current corner) and the TT SRAM library, open_pdks 0fe599b2. Two source models: sources on the strap tracks
(pitch 12), and an edge feed from a vsrc file with 106 VDD and 110 VSS points.

check_power_grid reports VDD and VSS connected (ir/cpg.log) with the 59 PDN-0110 vias at the halo lines missing.
All four err_*.rpt files are empty.

| sources | net | worst drop mV | average drop mV | of 90 mV |
|---------|-----|---------------|-----------------|----------|
| straps  | VDD | 0.345 | 0.0020 | 0.38 % |
| straps  | VSS | 0.271 | 0.0021 | 0.30 % |
| edge    | VDD | 1.62  | 0.606  | 1.80 % |
| edge    | VSS | 1.39  | 0.558  | 1.54 % |

p87_19ns_ring_c40 gave 1.41 mV edge-fed and 0.339 mV with strap sources on VDD; p63 gave 1.34 and 0.236 mV. The
edge-fed worst nodes are at (1171.62, 1993.76) um on wire3056/VPWR and (1261.32, 1996.48) um on wire3044/VGND, both
in the top cell rows. Their distance from the dropped vias was not measured for p90.

EM is checked per layer against DCCURRENTDENSITY AVERAGE in sky130_fd_sc_hd__nom.tlef, using the narrowest PDN wire
of each layer from the DEF. The worst wire is a met1 rail on edge-fed VDD: 0.1109 mA against 1.344 mA for 0.48 um,
8.25 %. Edge-fed met4 is 3.63 % on VDD and 3.10 % on VSS, met5 1.95 % and 2.25 %. Via segments are not checked
because the EM file has no cut count. The largest via current is 0.7571 mA on met4-met5 (edge VDD), 30 % of the
2.49 mA one via4 cut is allowed, so a single cut would still pass.

Files: ir/ (check_power_grid tcl and log, IR tcl and logs for both source models, the EM tcl, vsrc log and point
files, ir_report.out, ir_em_summary.txt, err reports), maps/ (IR maps for both nets and both source models),
scripts/ir_p90.sh (the driver). The per-node voltage and current CSVs, about 70 MB, are not kept; ir_p90.sh
regenerates them from the p90 run.
