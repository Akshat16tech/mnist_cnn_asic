IR drop and EM on the signoff database so_ef854d9_eco2 (2026-09-30)

Setup: PDNSim (analyze_power_grid) in OpenROAD ad808fd on final/odb with the max SPEF, the sky130_fd_sc_hd ff_n40C_1v95 Liberty plus the SRAM TT Liberty, syn/constraints.sdc and propagated clocks. VDD at 1.95 V, VSS at 0 V. Static analysis with the default (vectorless) activity. Total power 22.813 mW, the same as power__total in metrics.json; the macros draw 13.980 mW (61.3 %) and each of the 11 SRAMs 1.271 mW (power_max_ff.rpt, power_sram_max_ff.rpt). Scripts: scripts/signoff/pack_c.

Decision (user, 2026-09-30): bound the IR drop with two source models and run EM in both.
- STRAPS: -source_type STRAPS with set_pdnsim_source_settings -strap_track_pitch 12. The block's met5 power straps are 40 um apart and the met5 track pitch is 3.4 um, so the real pitch is 11.76 tracks; 12 tracks (40.8 um) is the nearest whole value.
- Edge-fed: -vsrc files with 106 sources per net, one at each end of the 53 met5 power straps (3 um), written from the DEF power pins by vsrc_edge.py. The straps are 2,139.5 um long and stop about 30 um inside the die, so the sources sit at the strap ends. PDNSim read both files (PSM-0015).
- Budget: 90 mV, 5 % of 1.8 V.

IR drop (ir_em_summary.txt):
- STRAPS: worst 0.150 mV on VDD and on VSS, 0.17 % of the budget.
- Edge-fed: worst 0.773 mV on VDD and 0.767 mV on VSS, 0.86 % of the budget; average 0.396 and 0.398 mV.
- Worst nodes: edge-fed VDD at (1305.94, 1270.24) um on clkbuf_5_18__f_clk, VSS at (1305.48, 1267.52) um on hold2147, near the die centre, the point farthest from the strap ends. STRAPS VDD on the vccd1 pin of u_weight_buf.g_sram[1] at (1891.47, 1667.55) um, VSS on the vssd1 pin of u_feat_buf.g_sram[6] at (308.15, 835.23) um.
- Maps: ir_map_straps_VDD.png, ir_map_straps_VSS.png, ir_map_edge_VDD.png, ir_map_edge_VSS.png.
- Check by hand: 22.813 mW at 1.95 V is about 11.7 mA in total, or about 0.22 mA per met5 strap, which fits a sub-millivolt drop on 3 um straps fed from both ends.

EM: PDNSim segment currents (amps; the file maximum equals the log maximum) against the tech LEF DCCURRENTDENSITY AVERAGE at Tj 90 C (sky130_fd_sc_hd__nom.tlef), using the narrowest PDN wire of each layer in the DEF (met1 0.48 um, met4 and met5 3.0 um).
- Wires: worst usage 2.57 %, met4 in the edge-fed VSS run (0.525 mA against 20.4 mA). Worst met1 rail usage 1.43 %.
- Vias: PDNSim gives the current of each via segment but not its cut count. Assuming a single cut everywhere, the worst usage is 15.85 % for via4 (met4 to met5, 0.395 mA against 2.49 mA per cut), 5.97 % for via, 3.60 % for via2 and via3. Real stacks have more cuts, so these are upper bounds.
- In the STRAPS model the met5 segments carry no current, because the sources are placed on the straps themselves.

Limits:
- The SRAM Liberty is TT only (1.8 V), so the macro current at 1.95 V comes from the TT tables (LIM-01).
- Vectorless default activity. A rerun of the edge-fed case with switching activity from the gate-level simulation is planned.
- Static IR drop only; dynamic drop is not analysed.
- The flow's IR number in metrics.json (0.162 mV at nom_tt with default sources) is not used.

Files: ir_straps.log.txt, ir_edge.log.txt, ir_straps.tcl, ir_edge.tcl, run_ir.sh, times.txt (straps 36 s, edge 45 s), vsrc_edge_VDD.loc, vsrc_edge_VSS.loc, power_max_ff.*, ir_em_summary.txt, the 4 maps, worst200_*.csv (the 200 worst nodes and the 200 largest EM segments of each run) and full_files_sha256.txt. The full voltage and EM files (about 83 MB) stay in ~/scratch/packC_eco2 and are identified by those hashes.
