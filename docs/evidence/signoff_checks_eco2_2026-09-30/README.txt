Signoff checks on so_ef854d9_eco2 (2026-09-30)

Database: pnr/openlane/runs/so_ef854d9_eco2/final. Scripts: scripts/signoff/pack_a (database checks) and scripts/signoff/pack_b (timing tables). Standalone STA reads the Liberty paths from docs/evidence/signoff_run10_eco_2026-09-30/sta_standalone/so_ef854d9_eco_max.tcl, the final ODB, the SPEF of each RC corner and syn/constraints.sdc, with propagated clocks, at all 9 corners.

Pack A, database checks (packA/results.txt): 10 PASS, 1 INFO.
- Unconstrained endpoints: 44, all driven by sky130_fd_sc_hd__conb_1 tie cells. The drivers were found by OpenDB connectivity (the endpoint's net and the cell output on it). The timing graph cannot name them because constant nets are not propagated, which is also why these endpoints are unconstrained. The 2026-09-27 list (run so_6345dd7) names 33 of the 44 the same way; the other 11 are the SRAM wmask0[0] pins under different names.
- DRV: 0 standard-cell max slew, cap or fanout violations at 9 corners. SRAM pin rows are in packA/drv_summary.txt (address slew, LIM-15).
- ERC: yosys check on final/nl reports 0 problems.
- PDN: check_power_grid returns 1 for VDD and VSS with 0 PSM warnings; 0 floating nets.
- GDS hygiene on the deliverable final/klayout_gds: one top cell mnist_cnn_top, dbu 0.001 um, bbox 0 to 2200 um, 420 cells, 0 empty cells, 52 layers.
- Netlist consistency: both LVS design inputs are byte-identical to files in final/; all 214,730 nl.v instances are in pnl.v with the same masters.
- Manifest: sha256 of all 36 files in final/ (packA/manifest_sha256.txt).
- Cell counts from the DEF: 214,730 components, 11 SRAM macros (packA/cell_counts.txt).
- Pins: all 88 signal pins touch the die edge. The 2 pins off the edge are VDD and VSS, whose ports are core straps.
- power__total in metrics.json (22.813 mW) is the max_ff_n40C_1v95 power report.

Deliverable GDS and the Magic prBoundary finding:
- final/gds, the Magic stream-out (sha256 d085c598d74fafb15f910b5ee2ed0d00767ab6a7aea5c1c6d4f4b59b65c44d06), draws its prBoundary box (layer 235/4) at 0 to 4400 um, twice the die. The .mag file has magscale 1 2.
- final/klayout_gds (sha256 4fee39b8537e47f606bc2fbc560672629b46d2f3256b44ac1550be7f1662f375) draws it at 0 to 2200 um.
- In both files every instance and drawn layer is inside the die, and the KLayout XOR between them is 0. The XOR ignores only 235/4 (prBoundary) and 81/14 (areaid.lowTapDensity), both markers.
- Decision (user, 2026-09-30): final/klayout_gds is the deliverable. KLayout DRC with the signoff deck (sky130A_mr.drc; feol, beol, offgrid and seal on; floating_metal off) on it: 0 violations in 15 min 21 s (drc_klayout_gds/). The flow's DRC on the Magic GDS also has 0 (13 min 33 s). LVS ran on the Magic extraction of final/gds.
- The cause of the 2x box inside Magic stream-out is not investigated yet; a 30-minute timebox is planned for packaging.

Pack B, timing tables (packB/results.txt): 6 PASS, 1 INFO.
- Standalone STA against the flow: worst setup and hold slack equal within 0.001 ns at all 9 corners, TNS 0 (packB/sta_table.txt). Worst setup +1.446 ns at max_ss, worst hold +0.089 ns at max_ff.
- Clock skew against the flow's skew metrics: equal within 0.005 ns at 9 corners (packB/cts_table.txt). Worst setup skew 1.302 ns at max_ss. Insertion delay at max_ss, rise edge: 2.383 ns (SRAM clk1 pin) to 3.411 ns (flop clock pin). The 0.769 ns skew in LIM-21 was measured at the CTS stage of the earlier clustering test, without routed parasitics or derate, and is not comparable.
- Clock tree by connectivity (packB/clock_tree_connectivity.txt): 286 buffers (253 clkbuf_8, 33 clkbuf_16) on 287 clock nets, the same count run 10's CTS log reports ("Created 286 clock buffers"); 108 load-only cells with no output net (CTS dummy loads); 2,615 clock sink pins (2,583 flop clocks, 22 SRAM clock pins, 10 antenna diodes). The 394 cells matched by the clkbuf_/clkload name prefix are the 286 plus the 108. The 285 in LIM-21 comes from the earlier clustering test, not run 10.
- Worst paths with slew, cap and fanout: packB/worst_setup_max_ss_100C_1v60.rpt, worst_hold_max_ff_n40C_1v95.rpt, worst_hold_min_ff_n40C_1v95.rpt. Reset synchronizer: paths from its 2 flops have +20.911 ns setup at max_ss and +0.193 ns hold at min_ff (_40827_ to _41049_), in packB/sync_*.rpt.
- Clock period: the smallest passing period at a corner is the SDC period (30 ns) minus the worst setup slack there, with uncertainty and derate included. It is 28.554 ns at max_ss, 19.797 to 19.947 ns at tt and 18.452 to 18.591 ns at ff (packB/clock_period.txt).
- rst: syn/constraints.sdc sets input delays on rst (max 6.0, min 0.3 ns) and a false path from rst. A comment in the same file says the input delay was removed; that comment is stale.
- Stage runtimes (packB/stage_runtimes.txt, packB/wall_time.txt): run 10 ran from 11:27:41 to 13:47:05, 139.4 min wall against 139.3 min of summed step runtimes. The eco2 signoff chain took 40.0 min. Longest steps: detailed routing 2,420 s, Magic write LEF 1,846 s, KLayout DRC 1,235 s.

Not covered here: IR drop with real source positions and EM, metal density, congestion map, iteration-0 DRC marker map (next pack), SRAM slow and fast Liberty (LIM-01).
