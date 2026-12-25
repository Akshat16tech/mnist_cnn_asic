# PD details of the s2b layout

Six measurements on the layout of record p119_final_t1550_s2b (final netlist sha256 23871c2910780f15), all read-only on its run files: SRAM read data timing, the synchronised reset tree, SRAM power hookup, SRAM routing obstructions, the cells the flow keeps out, and useful skew. Scripts are in scripts/, outputs in excerpts/.

## SRAM read data and the synchronised reset: timing per corner

scripts/sta_dout_rst.tcl, run by scripts/sta_run.sh, loads the step-09 odb, the step-10 SPEF of each RC corner, final/sdc/mnist_cnn_top.sdc, the standard-cell liberty of the corner and the TT SRAM liberty (the one the flow signs off with), propagates the clocks, and reports the worst path through the 176 SRAM output pins (11 macros) and through net rst_synced, for hold and setup. Slack in ns; logs in excerpts/sta_corners/.

| Corner | dout hold | dout setup | rst_synced hold | rst_synced setup |
|---|---|---|---|---|
| max_ss_100C_1v60 | 8.1186 | 2.2497 | 1.2641 | 2.4644 |
| max_ff_n40C_1v95 | 8.0526 | 5.2469 | 0.3371 | 10.7200 |
| max_tt_025C_1v80 | 8.0457 | 4.4645 | 0.6170 | 8.3963 |
| min_ss_100C_1v60 | 8.1719 | 2.3714 | 1.1860 | 2.9753 |
| min_ff_n40C_1v95 | 8.0362 | 5.3610 | 0.2651 | 11.0590 |
| min_tt_025C_1v80 | 8.0553 | 4.5716 | 0.5402 | 8.7838 |
| nom_ss_100C_1v60 | 8.1535 | 2.2951 | 1.2269 | 2.7341 |
| nom_ff_n40C_1v95 | 8.0443 | 5.3085 | 0.2973 | 10.9093 |
| nom_tt_025C_1v80 | 8.0521 | 4.5113 | 0.5764 | 8.6091 |

The worst dout hold is 8.0362 ns at min_ff; the read is half-cycle, so the hold check sits about half a period from the data launch (inferred from the clocking). The worst dout setup is 2.2497 ns at max_ss with the TT SRAM liberty; with the SS estimate liberty, sta_est_9corner_s2b_2026-10-30 records 1.8718 ns. Through rst_synced the worst hold is 0.2651 ns at min_ff and the worst setup 2.4644 ns at max_ss; at max_ff both paths start at _29162_, the register that launches rst_synced. Every value is above the signoff worst of the layout (setup +0.7534 ns, hold +0.0643 ns).

## Synchronised reset tree

scripts/reset_tree.py walks the final netlist from net rst_synced (launched by the second synchroniser flop, whose D comes through hold buffer hold148) through every buffer and inverter. 236 buffers and inverters in 11 stages drive 237 nets including rst_synced, at most 15 loads per net, mostly clkbuf_4 (110). The tree ends at 1,775 sink pins, all logic-gate inputs (o211a_1 B1 439 and C1 335, a31o_1 A1 184, and2_1 A 105, nor2_1 A 101, o221a_1 C1 82, a21oi_1 B1 63, o21a_1 B1 59, and others), so the reset is synchronous and folded into the D logic. Output in excerpts/reset_tree.txt.

Correction, 2026-12-25: 27 of the 1,775 sink pins are antenna diodes, and 2 of the others are inputs of delay cells where this walk stops. Walked through the delay cells and without the diodes, the tree has 239 nets, 1,756 logic inputs and at most 10 gate loads per net (reset_timing_10corners_s2b_2026-12-25/summary.txt:51).

## SRAM power hookup

In final/def the power nets are global connections: VDD is ( PIN VDD ) ( * VPB ) ( * VPWR ) ( * vccd1 ) and VSS is ( PIN VSS ) ( * VNB ) ( * VGND ) ( * vssd1 ), so every SRAM vccd1 is on VDD and every vssd1 on VSS. The special nets vccd1 and vssd1 are declared with no connections (excerpts/def_power_nets.txt). Each SRAM power pin is a met3/met4 ring just inside the macro (LEF: met4 strips 1.74 um wide at x 4.76 and 448.8 um, met3 strips at y 4.76 and 439.96 um). scripts/sram_pdn_count.tcl counts on the final odb, per macro and net, 11 or 12 met5 straps (3 um at a 40 um pitch) crossing the macro and 22 to 24 met4-to-met5 vias landing on its met4 strips. No core met4 strap crosses a macro; 18 to 24 met4 strap ends per net stop inside the 10 um halo, and no other via lands within the halo (excerpts/sram_pdn_counts.txt). All 11 macros connect the same way.

## SRAM routing obstructions

The SRAM LEF (455.3 x 446.46 um) blocks met1 and met2 with one rectangle each over the whole macro (0.62 to 454.68 by 0.62 to 445.84 um), and met3 and met4 with 64 and 73 rectangles covering 96.8 % and 96.9 % of the macro area (areas summed, overlaps counted twice). It has no met5 obstruction, so met5 is the only layer that crosses the macros freely, which is how the power grid reaches them. Counts in excerpts/sram_lef_obs.txt.

## Cells kept out of the flow

OpenLane 2.3.10 maps synthesis without the union of the PDK lists no_synth.cells (199 entries) and drc_exclude.cells (53), and every OpenROAD step sets drc_exclude.cells as dont_use. The synthesis netlist holds none of dfxtp_1, a22o_1 or buf_16. By step 43 the flow resizer has sized in dfxtp_1 (2,344) and a22o_1 (836), which only the synthesis list excludes. The post-route ECO, which runs outside OpenLane and sets no dont_use, upsized 7 buf_12 drivers of feature-buffer SRAM din0 pins to buf_16 for slews of 0.60 to 0.64 ns at max_ss (7 lines in eco_chain_s2b_2026-11-17/eco.log); buf_16 is the one place-and-route-excluded cell on the layout. No reason for excluding buf_16 was found in the PDK: drc_exclude.cells has no comments and the PDK config only calls it the default DRC exclude list. Counts in excerpts/cell_lists.txt.

## Useful skew

Neither resolved.json (s2b and its parent run) nor pnr/openlane/config_final_t1550.json has a key containing SKEW or USEFUL; the only related keys are RSZ_DONT_TOUCH_RX "$^" and RSZ_DONT_TOUCH_LIST []. No useful-skew setting was given to CTS or repair (excerpts/skew_keys.txt).
