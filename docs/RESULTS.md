# Results

Layout of record: p119_final_t1550_s2b, clock 15.5 ns (64.5 MHz), built from the RTL with the AXI fix. Every number on this page comes from the evidence folder named in its section, under docs/evidence. The page for the earlier 19 ns layout p63_19ns_eco is docs/history/RESULTS_19ns_p63.md.

## Design

INT8 CNN: conv 3x3x1x8, max pool, conv 3x3x8x16, max pool, FC 400x32, FC 32x10, argmax; 14,344 weights. Five MAC units, an AXI4-Lite port (docs/HOST_INTERFACE.md), one clock, eleven sky130_sram_1kbyte_1rw1r_8x1024_8 macros: eight feature banks, the image buffer and two weight banks. Die 2084.08 x 2058.56 um with the macros in a ring, 47,448 standard cells, 22,782 of them taps and 615 diodes (final/metrics.json). OpenLane 2.3.10, sky130A, open_pdks 0fe599b2; the other tool versions are in docs/TOOLS.md.

## Signoff checklist

One row per check on p119_final_t1550_s2b. Limit is what the check has to meet; Waiver
names the row in WAIVERS.md that covers anything the result leaves open.

| Check | Tool and deck | Limit | Result | Waiver | Evidence |
|---|---|---|---|---|---|
| Detailed-route DRC | OpenROAD detailed router | 0 | 0 on the ECO route, down from 14,618 at iteration 0 to 0 at iteration 6; both antenna repair passes after it also end at 0 | LIM-02 | eco_chain_s2b_2026-11-17/eco.log, drc_record_s2b_2026-11-20 |
| KLayout DRC in the flow | KLayout 0.29.8, sky130A_mr.drc, front-end, back-end, off-grid and seal rules on, floating metal off | 0 | 0, with the SRAM areas left out of some rules | - | drc_record_s2b_2026-11-20 |
| KLayout flow deck, SRAMs included | KLayout 0.29.8, sky130A_mr.drc | 0 outside the SRAM macros | 21 items, all nsdm or psdm inside the SRAM cells | W-DRC-SRAM | drc_mr_sram_noexclude_s2b_2026-11-19 |
| KLayout sky130A.lydrc, SRAMs included, front-end rules off (deck default) | sky130A.lydrc | 0 outside the SRAM macros | 79,522 items, all inside OpenRAM cells; the SRAM GDS alone gives the same | W-DRC-SRAM | drc_klayout_full_s2b_2026-11-19, drc_sram_alone_s2b_2026-12-19 |
| Magic DRC from the DEF and from the GDS | Magic 8.3.489, SRAMs as LEF abstracts | 0 | COUNT 0; a planted met1 shape gives 24 | LIM-11 to LIM-18 | magic_drc_hybrid_s2b_2026-11-17, magic_drc_gds_s2b_2026-11-17 |
| XOR, Magic against KLayout stream-out | flow | 0 | 0, layers 235/4 (prBoundary.boundary) and 81/14 (areaid.lowTapDensity) ignored; the full XOR gives 16 differences, all on 81/14 | - | drc_record_s2b_2026-11-20, gds_xor_full_s2b_2026-12-19 |
| Antenna | OpenROAD check_antennas, SRAM gate area annotated | 0 | 0 nets, 0 pins, 615 diodes | W-ANT | drc_record_s2b_2026-11-20 |
| Maximum and minimum metal density | KLayout, met_min_ca_density.lydrc | 0 | maximum 0 items, 3.69 % (met3) to 26.31 % (li1); minimum not run, no fill | W-DENSITY | density_s2b_2026-11-19 |
| LVS | Magic 8.3.489 extraction from the GDS, Netgen 1.5.322 | match | 24,468 devices and 24,320 nets match, with the fill_1, fill_2 and tap cells left out; a one-net canary is caught | SRAMs, tie cells and diodes by pins | lvs_transistor_s2b_2026-11-20 |
| Setup | OpenSTA in OpenROAD, 9 corners, propagated clock, derate 0.95 / 1.05 with CRPR, 0.5 ns uncertainty | 0 | +0.7534 ns at max_ss, TNS 0 | LIM-01 | sta_est_9corner_s2b_2026-10-30 |
| Hold | same, 0.25 ns uncertainty | 0 | +0.0643 ns at max_ff, TNS 0; -0.0119 ns there with CRPR off | LIM-01 | sta_est_9corner_s2b_2026-10-30, derate_crpr_s2b_2026-11-18 |
| Crosstalk bound | OpenSTA, all coupling capacitance x 2, max_ss | none set | setup -0.7838 ns, hold -0.1283 ns | see Limits | si_coupling_s2b_2026-11-19 |
| Max slew, standard-cell pins | Liberty, 9 corners | 0.75 ns | 0 pins over | W-DRV | sram_breakeven_waivers_s2b_2026-11-17 |
| Max slew, SRAM address pins | SRAM Liberty table 0.04 ns, target 0.077 ns | 0.077 ns | 220 over 0.04 ns at each ss corner, 60 / 45 / 27 at max / nom / min tt, 0 at ff; 0 over 0.077 ns, worst 0.0689 ns | LIM-15 / W-SLEW | sram_breakeven_waivers_s2b_2026-11-17 |
| Max slew, SRAM clock pins | SRAM Liberty default_max_transition, max_ss only | 0.5 ns | 2 of 22 over, worst 0.5164 ns (u_feat_buf.g_sram[6].u_sram/clk0); all 22 over the 0.04 ns table; other 8 corners not measured | W-CLKSLEW | clock_tree_s2b_2026-11-17 |
| Max cap, max fanout | Liberty, 9 corners | 0 | 0 | - | sta_est_9corner_s2b_2026-10-30 |
| Min pulse width | OpenSTA, 9 corners, TT SRAM library at every corner | 0 | worst slack 6.5956 ns at max_ss, on an SRAM clk1 pin, against 0.9405 ns required | - | pulse_width_sram_clock_s2b_2026-11-17 |
| Unconstrained endpoints | check_timing | 0 outside tie cells | 44, all tie cells | LIM-14 | sta_est_9corner_s2b_2026-10-30 |
| Reset recovery and removal | OpenSTA | timed | not timed in signoff: rst is a false path to the 2 SET_B pins of the synchroniser; measured without it, the removal check fails at all 9 corners, -1.1424 ns at min_ff to -3.1478 ns at max_ss, worst pin at each corner, recovery +10.04 to +11.81 ns | W-RSTSYNC | reset_synchroniser_s2b_2026-11-17 |
| Static IR | OpenROAD PSM, ff 1.95 V, 210 met5 strap-end sources on the left and right core edges | 30 mV static share of a 90 mV budget, VDD drop plus VSS bounce | 3.99 mV at 52.68 mW (1.99 VDD, 2.00 VSS); 3.52 mV with the earlier 224-source model | W-IR | ir_em_s2b_210_2026-11-28, ir_em_s2b_2026-10-30, ir_budget_s2b_2026-11-19 |
| EM, power grid and signal nets | OpenROAD PSM; RMS bound per net | under the limit | via4 26.9 % of one cut on VSS, 22.9 % on VDD, 210-source model; 0 of 24,031 nets over 0.854 mA | - | pg_checks_s2b_2026-12-22, em_signal_clock_s2b_2026-11-22 |
| Equivalence, synthesis to routed netlist | Yosys and ABC, flop-cut miter | UNSAT | UNSAT, one-gate canary SAT | - | equivalence_s2b_2026-10-29 |
| Equivalence, RTL to synthesis | Yosys and ABC, case split | all checks proven | 6,092 of 6,092 | LIM-05 / LIM-09 | equiv_casesplit2_1454_1462_s2b_2026-11-24 |
| Tap distance for latch-up | tap_reach.py on the final DEF | 15 um | 0 of 154,043 cells over, worst 14.62 um | - | tap_reach_s2b_2026-11-19 |
| Gate-level simulation with SDF | OSS-CVC, SDF of the final layout | digit equals the INT8 model | 500 of 500 at max_ss with SRAM checks and 50 of 50 at min_ff without them, 0 X reads, 0 timing violations from the checks applied; a 40-run sample with SRAM and reset checks at both corners gives 40 of 40, and its 4 reports at min_ff are simulator errors | W-GLS-RST | gls_sdf_500_max_ss_s2b_2026-12, gls_sdf_minff_50img_s2b_2026-11-24, gls_sdf_sram_sample_s2b_2026-12-05 |

Every max-slew violation the flow reports at the 9 corners is on an SRAM address pin (W-SLEW). The clock-pin row above comes from a separate check.

error.log of the signoff run holds 36 messages from Magic reading the vendor SRAM GDS: shapes on layers 33/42, 33/43, 22/21, 22/22 and 235/0, which Magic does not know, in four OpenRAM bitcell cells. The logs of steps 13 (stream-out) and 15 (LEF) hold the same kind of message.

## Timing per corner

Evidence: sta_est_9corner_s2b_2026-10-30, corner_set_s2b_2026-11-20; library file hashes in pdk_lib_hashes_s2b_2026-12-05.

These slacks come from a rerun that uses the PDK TT SRAM library at the TT corners and the estimate libraries at SS and FF. The flow's own signoff STA (p119_final_t1550_s2b, step 11) used the TT SRAM library at all 9 corners and gives the same worst setup and hold.

| Corner | Worst setup (ns) | Worst hold (ns) |
|---|---|---|
| max_ss_100C_1v60 | 0.7534 | 0.1748 |
| nom_ss_100C_1v60 | 0.9968 | 0.3236 |
| min_ss_100C_1v60 | 0.8889 | 0.4419 |
| max_tt_025C_1v80 | 3.7417 | 0.2639 |
| nom_tt_025C_1v80 | 3.6474 | 0.2793 |
| min_tt_025C_1v80 | 3.5722 | 0.2709 |
| max_ff_n40C_1v95 | 4.4578 | 0.0643 |
| nom_ff_n40C_1v95 | 4.3836 | 0.0705 |
| min_ff_n40C_1v95 | 4.3267 | 0.0649 |
| ss_n40C_1v60, outside the set, host latency of the SDC | -1.0869 | -0.2849 |
| ss_n40C_1v60, outside the set, host latency of the cold tree (cold_host_model_s2b_2026-11-20) | -1.0869 | +0.8136 |
| ff_100C_1v95, outside the set | +4.4011 | +0.0862 |

## Clock period

Evidence: period_sweep_s2b_2026-11-19.

From 15.5 to 13.5 ns, worst setup falls by 1.0000 ns per ns of period at every corner and hold does not move. Period at which worst setup reaches zero:

| Corner | Limiting group | Period, ns |
|---|---|---|
| max_ss_100C_1v60 | reg2reg | 14.7466 |
| min_ss_100C_1v60 | in2reg | 14.6111 |
| nom_ss_100C_1v60 | in2reg | 14.5032 |
| max_tt_025C_1v80 | in2reg | 11.7583 |
| min_tt_025C_1v80 | in2reg | 11.9278 |
| nom_tt_025C_1v80 | in2reg | 11.8526 |
| max_ff_n40C_1v95 | in2reg | 11.0422 |
| min_ff_n40C_1v95 | in2reg | 11.1733 |
| nom_ff_n40C_1v95 | in2reg | 11.1164 |

Values below 13.5 ns are extrapolated and assume the same path stays worst in its group.

## Slack per flow stage

Evidence: stage_slack_correlation_s2b_2026-11-20. All rows are at tt, 25 C, 1.80 V. Steps 30 to 56 are in the parent run p119_final_t1550. Steps 30 to 44 use estimated parasitics.

| Stage (step) | Worst setup, ns | Worst hold, ns | Setup limiter |
|---|---|---|---|
| global placement, before repair (30) | -66.8158 | -1.8653 | _29162_ to _30240_ |
| after CTS (35) | +4.3063 | -0.6925 | u_feat_buf.g_sram[3].u_sram to _29783_ |
| after CTS resizer, hold repair (37) | +3.7731 | +0.2651 | s_araddr[1] to _31727_ |
| after GRT resizer (44) | +3.6435 | +0.3293 | s_araddr[1] to _31727_ |
| post-route, before ECO (56) | +3.6044 | +0.2917 | s_araddr[1] to _31727_ |
| s2b signoff (ECO) | +3.6474 | +0.2793 | s_araddr[1] to _31727_ |

## Function

| Model | Images | Correct vs label | Digit equals INT8 golden |
|---|---|---|---|
| INT8 golden model (accuracy_fp32_10k_2026-10-28) | 10,000 | 9,903 (99.03 %) | reference |
| RTL of record, Verilator and cocotb (rtl_regression_sharded_2026-11-20) | 500 | 497 | 500 of 500 |
| RTL of record, images 500 to 9,999 (rtl_regression_10k_s2b_2026-11-24) | 9,500 | 9,406 | 9,500 of 9,500 |
| RTL of record, both runs together | 10,000 | 9,903 (99.03 %) | 10,000 of 10,000 |
| RTL of record, layer scoreboard on every feature-buffer write, FC1, FC2 (scoreboard_500_s2b_2026-11-23) | 500 | - | 500 of 500, 0 mismatches in any layer |
| s2b final netlist, SDF at max_ss (gls_sdf_50img_s2b_2026-11-23) | 50 (1 to 50) | - | 50 of 50, 0 X reads, 0 timing violations (SRAM and reset checks not applied) |
| s2b final netlist, SDF at min_ff (gls_sdf_minff_50img_s2b_2026-11-24) | 50 (1 to 50) | - | 50 of 50, 0 X reads, 0 timing violations (SRAM and reset checks not applied) |
| s2b final netlist, SDF at max_ss and min_ff (gls_sdf_s2b_2026-11-03) | 4 (0, 340, 449, 460) | - | 4 of 4 at both corners, 0 X reads, 0 timing violations (SRAM and reset checks not applied) |
| s2b final netlist, SDF with SRAM and reset checks applied (gls_sdf_sram_sample_s2b_2026-12-05) | 20 (0, 1, 2, 40, 78, 117, 155, 180, 193, 231, 270, 308, 340, 346, 384, 423, 449, 460, 461, 499) | - | 40 of 40 across max_ss and min_ff, 0 X reads; max_ss 0 timing violations; min_ff 4 reports per run on the reset synchroniser, all simulator errors (W-GLS-RST) |
| s2b final netlist, SDF at max_ss with SRAM checks and SRAM read delay applied (gls_sdf_500_max_ss_s2b_2026-12) | 500 (0 to 499) | 497 | 500 of 500, 0 X reads, 0 timing violations |

The three label misses (340, 449, 460) are errors of the INT8 model. With a 12 ns clock the SDF set-up gives 71,046 timing violations, so the checks can fail.

## Equivalence

Evidence: equivalence_s2b_2026-10-29.

Synthesis netlist against the final s2b netlist, cut at the flops: the miter is UNSATISFIABLE, and a canary with one gate changed is not. RTL against the synthesis netlist: 6,074 of 6,092 checks proven, 18 timed out, none SAT. A case split on the requantizer multiplier constant then proved 12 of the 18 (equiv_casesplit_s2b_2026-11-22), leaving 6: the D inputs of rq_prod_r[28] to [33] at multiplier 27743, each stopped at 3,600 s. A second split, on bits 27 and 28 of rq_x_r with the multiplier fixed at 27743, proved all 6, 24 of 24 sub-cases UNSAT (equiv_casesplit2_1452_s2b_2026-11-24, equiv_casesplit2_1454_1462_s2b_2026-11-24), so 6,092 of 6,092 are proven.

## Power and energy

Evidence: activity_power_s2b_2026-11-18, activity_power_corners_s2b_2026-11-18.

From the SDF simulation of image 0, five activity windows weighted by their phase clocks. 347,627 clocks start to done, 5.3882 ms.

| Corner | Average mW | Energy uJ per inference |
|---|---|---|
| SS | 38.378 | 206.79 |
| TT (nom_tt) | 41.159 | 221.77 |
| FF | 43.209 | 232.82 |

The SS and FF rows keep the SRAMs at the TT library, the only one with power data (activity_power_corners_s2b_2026-11-18/README.md:3). The 11 SRAMs take 26.862 mW in every window; in the conv1 window that is 64.8 % (power_breakdown_s2b_2026-11-18). The vectorless total on the same inputs is 48.6888 mW. There is no clock gating.

Energy by phase, TT (activity_power_phases_s2b_2026-11-21/energy.txt):

| Phase | Clocks | Average mW | Energy uJ |
|---|---|---|---|
| load | 2,449 | 40.356 | 1.5319 |
| conv1 | 95,992 | 41.483 | 61.7222 |
| pool1 | 5,414 | 41.299 | 3.4657 |
| conv2 | 217,316 | 41.027 | 138.1957 |
| pool2 | 1,606 | 41.239 | 1.0266 |
| fc1 | 24,369 | 41.099 | 15.5239 |
| fc2 | 470 | 41.313 | 0.3010 |
| argmax | 11 | 41.313 | 0.0070 |
| start to done | 347,627 | 41.1591 | 221.7740 |

argmax uses the power of the fc2 window. The pixel load before start is not included. It takes 3.8969 uJ more, 39.989 mW over 6,287 clocks (pixel_load_power_s2b_2026-12-25).

The SRAM library charges every port in every clock, selected or not. That is 143.6117 uJ of the 221.7740 uJ. In RTL simulation 791,102 of 7,647,794 port cycles are selected, 10.3 %. Charging only those gives 14.8555 uJ, if a port that is not selected costs nothing, which is not measured (sram_port_counts_s2b_2026-12-25).

| Other power figures | Corner | mW | Source |
|---|---|---|---|
| Data activity zero, clock running | TT | 39.6744 | lowpower_idle_s2b_2026-11-21/idle.log |
| Data activity zero, clock running | FF | 41.5610 | power_checks_s2b_2026-12-15/b_ff_zero.log |
| Data activity zero, clock running | SS | 37.1585 | power_checks_s2b_2026-12-15/c_ss_zero.log |
| conv1 window, image 0 | FF | 43.5665 | activity_power_corners_s2b_2026-11-18/corners/pw_ff_conv1.log |
| conv1 window, image 0 | SS | 38.6407 | activity_power_corners_s2b_2026-11-18/corners/pw_ss_conv1.log |
| Vectorless, input of the IR and EM runs | FF | 52.6824 | ir_em_s2b_2026-10-30/ir_edge_default.log |

## IR drop and EM

Evidence: ir_em_s2b_210_2026-11-28, ir_em_s2b_2026-10-30, em_limits_s2b_2026-11-19, ir_layout_compare_s2b_2026-11-21.

Static at ff 1.95 V, default activity (52.68 mW, ir_edge210_r2.log:11), with the 210 sources at the met5 strap ends on the left and right core edges (ir_em_s2b_210_2026-11-28): 1.99 mV on VDD and 2.00 mV on VSS. Over seven runs with identical inputs the worst VSS drop was 1.959 to 2.001 mV. The earlier 224-source model, which also fed 14 strap breaks inside the core, gave 1.79 and 1.73 mV; sources along the straps at a 12-track pitch give 0.284 and 0.320 mV. EM against the tech LEF limits on the 210-source model (pg_checks_s2b_2026-12-22): via4 with one cut at 26.9 % on VSS and 22.9 % on VDD, met4 wire 4.7 %, met1 rail 8.4 %.

## Keys in metrics.json

What the main keys of final/metrics.json count on the layout of record. Folders are under docs/evidence.

| Key | Value | Meaning | Source |
|---|---|---|---|
| design__instance__count | 47,459 | 47,448 standard cells and 11 SRAMs. Taps and diodes are counted; the 25,920 fill and 103,457 decap cells are not | eco_chain_s2b_2026-11-17/README.md:17, via_counts_s2b_2026-11-18/README.md:16 |
| design__instance__area__stdcell | 295,468 um2 | the same cells without the SRAMs | area_hier_s2b_2026-12-20/README.md:5 |
| design__instance__utilization | 0.627607 | cell and SRAM area over core area | ledger_checks_s2b_2026-11-30b/README.md:38 |
| design__instance__utilization__stdcell | 0.164375 | standard-cell area over the core area outside the SRAMs | ledger_checks_s2b_2026-11-30b/README.md:38 |
| timing__setup__ws, timing__hold__ws | +0.7534 ns, +0.0643 ns | worst of the 9 corners, max_ss for setup and max_ff for hold | rebuild_compare_s2b_2026-11-28/README.md:22 |
| design__max_slew_violation__count | 220 | pins at one ss corner, not a sum over corners | rebuild_compare_s2b_2026-11-28/README.md:22 |
| power__total | 52.68 mW | the max_ff corner at default activity, not the 41.159 mW TT average of image 0. That the key holds max_ff was checked on an earlier run | hand_calcs_2026-09-29/README.md:5, rebuild_compare_s2b_2026-11-28/README.md:22 |
| route__wirelength | 1,225,395 um | the parent run before the ECO; the final DEF has 1,260,074.8 um | W-ECOMET in WAIVERS.md |
| antenna_diodes_count | 443 | written at step 42 of the parent run; the final DEF has 615 diodes | drc_record_s2b_2026-11-20/README.md:34 |

## Limits

The limits are listed once, in README.md under "Known limits". One more applies here:

- Gate-level timing simulation covers images 0 to 499 of the 10,000 at max_ss and 50 images at min_ff. The SRAM read delay in the SDF is applied only in the max_ss set, at its typical value.
