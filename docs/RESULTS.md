# Results

Layout of record: p119_final_t1550_s2b, clock 15.5 ns (64.5 MHz), built from the RTL with the AXI fix. Every number on this page comes from the evidence folder named in its section, under docs/evidence. The page for the earlier 19 ns layout p63_19ns_eco is docs/history/RESULTS_19ns_p63.md.

## Design

INT8 CNN: conv 3x3x1x8, max pool, conv 3x3x8x16, max pool, FC 400x32, FC 32x10, argmax; 14,344 weights. Five MAC units, an AXI4-Lite port (docs/HOST_INTERFACE.md), one clock, eleven sky130_sram_1kbyte_1rw1r_8x1024_8 macros: eight feature banks, the image buffer and two weight banks. Die 2084.08 x 2058.56 um with the macros in a ring, 47,448 standard cells, 22,782 of them taps and 615 diodes (final/metrics.json, docs/evidence/final_layout_p119_t1550_s2b_2026-10-30, docs/evidence/tap_reach_s2b_2026-11-19). OpenLane 2.3.10, sky130A, open_pdks 0fe599b2; the other tool versions are in docs/TOOLS.md.

## Signoff checklist

One row per check on p119_final_t1550_s2b. Limit is what the check has to meet; Waiver
names the row in WAIVERS.md that covers anything the result leaves open.

| Check | Tool and deck | Corners | Limit | Result | Status | Waiver | Evidence |
|---|---|---|---|---|---|---|---|
| Detailed-route DRC | OpenROAD detailed router | - | 0 | 0 on the ECO route, down from 14,618 at iteration 0 to 0 at iteration 6; both antenna repair passes after it also end at 0 | Met | LIM-02 | eco_chain_s2b_2026-11-17/eco.log, drc_record_s2b_2026-11-20 |
| KLayout DRC in the flow | KLayout 0.29.8, sky130A_mr.drc, front-end, back-end, off-grid and seal rules on, floating metal off | - | 0 | 0, with the SRAM areas left out of some rules | Met | - | drc_record_s2b_2026-11-20 |
| KLayout flow deck, SRAMs included | KLayout 0.29.8, sky130A_mr.drc | - | 0 outside the SRAM macros | 21 items, all nsdm or psdm inside the SRAM cells | Waived, MAJOR | W-DRC-SRAM | drc_mr_sram_noexclude_s2b_2026-11-19 |
| KLayout sky130A.lydrc, SRAMs included, front-end rules off (deck default) | sky130A.lydrc | - | 0 outside the SRAM macros | 79,522 items, all inside OpenRAM cells; the SRAM GDS alone gives the same | Waived, MAJOR | W-DRC-SRAM | drc_klayout_full_s2b_2026-11-19, drc_sram_alone_s2b_2026-12-19 |
| Magic DRC from the DEF and from the GDS | Magic 8.3.489, SRAMs as LEF abstracts | - | 0 | COUNT 0; a planted met1 shape gives 24 | Met | LIM-11 to LIM-18 | magic_drc_hybrid_s2b_2026-11-17, magic_drc_gds_s2b_2026-11-17 |
| XOR, Magic against KLayout stream-out | flow | - | 0 | 0, layers 235/4 (prBoundary.boundary) and 81/14 (areaid.lowTapDensity) ignored; the full XOR gives 16 differences, all on 81/14 | Met | - | drc_record_s2b_2026-11-20, gds_xor_full_s2b_2026-12-19 |
| Antenna | OpenROAD check_antennas, SRAM gate area annotated | - | 0 | 0 nets, 0 pins, 615 diodes | Met | W-ANT | drc_record_s2b_2026-11-20 |
| Maximum and minimum metal density | KLayout, met_min_ca_density.lydrc | - | 0 | maximum 0 items, 3.69 % (met3) to 26.31 % (li1); minimum not run, no fill | Maximum met; minimum open, MINOR | W-DENSITY | density_s2b_2026-11-19 |
| LVS | Magic 8.3.489 extraction from the GDS, Netgen 1.5.322 | - | match | 24,468 devices and 24,320 nets match, with the fill_1, fill_2 and tap cells left out; SRAMs, tie cells and diodes matched by pins; a one-net canary is caught | Met; SRAM interior waived, MAJOR | W-LVS-SRAM | lvs_transistor_s2b_2026-11-20 |
| Setup | OpenSTA in OpenROAD, 9 corners, propagated clock, derate 0.95 / 1.05 with CRPR, 0.5 ns uncertainty | 9 | 0 | +0.7534 ns at max_ss, TNS 0 | Met; SRAM models open, MAJOR | LIM-01 | sta_est_9corner_s2b_2026-10-30 |
| Hold | same, 0.25 ns uncertainty | 9 | 0 | +0.0643 ns at max_ff, TNS 0; -0.0119 ns there with CRPR off | Met; SRAM models open, MAJOR | LIM-01 | sta_est_9corner_s2b_2026-10-30, derate_crpr_s2b_2026-11-18 |
| Crosstalk bound | OpenSTA, all coupling capacitance x 2, max_ss | max_ss | none set | setup -0.7838 ns, hold -0.1283 ns | Open, MAJOR (W-XTALK) | see Limits | si_coupling_s2b_2026-11-19 |
| Max slew, standard-cell pins | Liberty, 9 corners | 9 | 0.75 ns | 0 pins over | Met | W-DRV | sram_breakeven_waivers_s2b_2026-11-17 |
| Max slew, SRAM address pins | SRAM Liberty table 0.04 ns, target 0.077 ns | 9 | 0.077 ns | 220 over 0.04 ns at each ss corner, 60 / 45 / 27 at max / nom / min tt, 0 at ff; 0 over 0.077 ns, worst 0.0689 ns | Open, MINOR | LIM-15 / W-SLEW | sram_breakeven_waivers_s2b_2026-11-17 |
| Max slew, SRAM clock pins | SRAM Liberty default_max_transition, max_ss only | max_ss | 0.5 ns | 2 of 22 over, worst 0.5164 ns (u_feat_buf.g_sram[6].u_sram/clk0); all 22 over the 0.04 ns table; other 8 corners not measured | Open, MINOR | W-CLKSLEW | clock_tree_s2b_2026-11-17 |
| Max cap, max fanout | Liberty, 9 corners | 9 | 0 | 0 | Met | - | sta_est_9corner_s2b_2026-10-30 |
| Min pulse width | OpenSTA, 9 corners, TT SRAM library at every corner | 9 | 0 | worst slack 6.5956 ns at max_ss, on an SRAM clk1 pin, against 0.9405 ns required | Met | - | pulse_width_sram_clock_s2b_2026-11-17 |
| Unconstrained endpoints | check_timing | 9 | 0 outside tie cells | 44, all tie cells | Met | LIM-14 | sta_est_9corner_s2b_2026-10-30 |
| Reset recovery and removal | OpenSTA | 10 | timed | not timed in signoff: rst is a false path to the 2 SET_B pins of the synchroniser; measured without it, the removal check fails at all 10 corners: -1.1424 ns at min_ff to -3.1478 ns at max_ss over the 9 PDK corners, worst pin at each corner, recovery +10.04 to +11.81 ns, and -3.6693 ns at -40 C and 1.60 V, a corner not claimed, recovery +12.27 ns | Waived | W-RSTSYNC | reset_synchroniser_s2b_2026-11-17, reset_timing_10corners_s2b_2026-12-25 |
| Static IR | OpenROAD PSM, ff 1.95 V, 210 met5 sources, 200 at the strap ends on the two edges and 10 further in | ff, 1.95 V | 30 mV static share of a 90 mV budget, VDD drop plus VSS bounce | 3.99 mV at 52.68 mW (1.99 VDD, 2.00 VSS); 3.52 mV with the earlier 224-source model | Static met; dynamic open, MAJOR | W-IR | ir_em_s2b_210_2026-11-28, ir_em_s2b_2026-10-30, ir_budget_s2b_2026-11-19 |
| EM, power grid and signal nets | OpenROAD PSM; RMS bound per net | ff, 1.95 V | under the limit | via4 26.9 % of one cut on VSS, 22.9 % on VDD, 210-source model; 0 of 24,031 nets over 0.854 mA | Met | - | pg_checks_s2b_2026-12-22, em_signal_clock_s2b_2026-11-22 |
| Equivalence, synthesis to routed netlist | Yosys and ABC, flop-cut miter | - | UNSAT | UNSAT, one-gate canary SAT | Met | - | equivalence_s2b_2026-10-29 |
| Equivalence, RTL to synthesis | Yosys and ABC, case split | - | all checks proven | 6,092 of 6,092 | Met | LIM-05 / LIM-09 | equiv_casesplit2_1454_1462_s2b_2026-11-24 |
| Tap distance for latch-up | tap_reach.py on the final DEF | - | 15 um | 0 of 154,043 cells over, worst 14.62 um | Met | - | tap_reach_s2b_2026-11-19 |
| Gate-level simulation with SDF | OSS-CVC, SDF of the final layout | max_ss, min_ff | digit equals the INT8 model | 500 of 500 at max_ss, with SRAM setup and hold checks and the SRAM read delay of the SDF; 500 of 500 at min_ff without them, 499 compiled and image 180 in interpreted mode; 0 X reads, 0 violations from the checks applied, the standard cells at both corners and SRAM setup and hold at max_ss; a 40-run sample with SRAM and reset checks at both corners gives 40 of 40, and its 4 reports in each min_ff run are simulator errors | Met; the 4 reset reports at min_ff are simulator errors (closed). The SRAM read delay is the typical 0.394 ns; image 0 still matches at 3.55 ns and fails at 4.73 ns | W-GLS-RST | gls_sdf_500_max_ss_s2b_2026-12, gls_sdf_500_s2b_2026-12-04 (min_ff), gls_sdf_img180_interp_s2b_2026-12-21, gls_sdf_sram_sample_s2b_2026-12-05 |

Not claimed: operation at -40 C and 1.60 V, where setup closes at 16.6 ns (DEC-21), and operation at 1.40 V, where setup fails by 5.2999 ns at ss_100C_1v40. The crosstalk row is negative with all coupling capacitance doubled: setup -0.7838 ns, hold -0.1283 ns.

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

## Slack by path group

Evidence: path_groups_s2b_2026-11-18, with the estimate SRAM libraries at the SS and FF corners. Worst slack in ns. There are no paths from an input to an SRAM or from an SRAM to an output.

![Worst setup and hold slack per path group at the 9 corners](evidence/stage_slack_correlation_s2b_2026-11-20/slack_bars.png)

| Path group | Setup, max_ss | Hold, max_ss | Setup, max_ff | Hold, max_ff |
|---|---|---|---|---|
| register to register | +0.7534 | +0.8296 | +10.2010 | +0.0643 |
| register to SRAM | +7.1302 | +0.9182 | +12.1530 | +0.1703 |
| SRAM to register | +1.8718 | +8.4955 | +5.4007 | +7.8987 |
| input to register | +1.1251 | +0.1748 | +4.4578 | +0.4072 |
| register to output | +3.8964 | +3.6484 | +6.9409 | +1.3459 |

## Design rule violations per corner

From checks.rpt and metrics.json of the flow's signoff STA (p119_final_t1550_s2b, step 11). Every pin over the max-slew limit is an SRAM address pin, and the limit is the 0.04 ns of the SRAM Liberty table (W-SLEW). Max cap and max fanout have 0 violations at all 9 corners; the report lists violated pins only, so it gives no worst value for them.

| Corner | Pins over 0.04 ns | Worst slew (ns) | Worst pin |
|---|---|---|---|
| max_ss_100C_1v60 | 220 | 0.0689 | u_feat_buf.g_sram[6].u_sram/addr0[3] |
| nom_ss_100C_1v60 | 220 | 0.0673 | u_weight_buf.g_sram[1].u_sram/addr0[5] |
| min_ss_100C_1v60 | 220 | 0.0657 | u_weight_buf.g_sram[1].u_sram/addr0[5] |
| max_tt_025C_1v80 | 60 | 0.0451 | u_weight_buf.g_sram[1].u_sram/addr1[5] |
| nom_tt_025C_1v80 | 45 | 0.0432 | u_weight_buf.g_sram[1].u_sram/addr1[5] |
| min_tt_025C_1v80 | 27 | 0.0417 | u_feat_buf.g_sram[6].u_sram/addr0[3] |
| max, nom and min_ff_n40C_1v95 | 0 | - | - |

## Clock tree per corner

Evidence: clock_tree_s2b_2026-11-17. 299 CTS buffers and 5 ECO buffers drive 2,775 sinks, 2,753 flops and 22 SRAM clock pins. Arrivals are late arrivals in ns; the skew columns are the clock__skew keys of metrics.json. The setup skew at max_ss is 3.3241 ns launch minus 2.4494 ns capture, plus 0.5 ns uncertainty, minus 0.0613 ns CRPR, so it is larger than the spread.

| Corner | Earliest sink | Latest sink | Spread | Setup skew | Hold skew |
|---|---|---|---|---|---|
| max_ss_100C_1v60 | 2.7072 | 3.3938 | 0.6866 | 1.3134 | -1.3460 |
| nom_ss_100C_1v60 | 2.5864 | 3.2229 | 0.6366 | 1.2390 | -1.2603 |
| min_ss_100C_1v60 | 2.4557 | 3.0618 | 0.6061 | 1.1888 | -1.1860 |
| max_tt_025C_1v80 | 1.6282 | 2.0564 | 0.4282 | 0.9897 | -0.8685 |
| nom_tt_025C_1v80 | 1.5472 | 1.9407 | 0.3936 | 0.9442 | -0.8200 |
| min_tt_025C_1v80 | 1.4644 | 1.8339 | 0.3695 | 0.9118 | -0.7782 |
| max_ff_n40C_1v95 | 1.1457 | 1.4586 | 0.3128 | 0.8556 | -0.6536 |
| nom_ff_n40C_1v95 | 1.0837 | 1.3679 | 0.2842 | 0.8163 | -0.6229 |
| min_ff_n40C_1v95 | 1.0211 | 1.2827 | 0.2616 | 0.7914 | -0.6057 |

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
| INT8 golden model (accuracy_fp32_10k_2026-10-28) | 10,000 | 9,903 (99.03 %, LIM-25) | reference |
| RTL of record, Verilator and cocotb (rtl_regression_sharded_2026-11-20) | 500 | 497 | 500 of 500 |
| RTL of record, images 500 to 9,999 (rtl_regression_10k_s2b_2026-11-24) | 9,500 | 9,406 | 9,500 of 9,500 |
| RTL of record, both runs together | 10,000 | 9,903 (99.03 %, LIM-25) | 10,000 of 10,000 |
| RTL of record, layer scoreboard on every feature-buffer write, FC1, FC2 (scoreboard_500_s2b_2026-11-23) | 500 | - | 500 of 500, 0 mismatches in any layer |
| s2b final netlist, SDF at max_ss (gls_sdf_50img_s2b_2026-11-23) | 50 (1 to 50) | - | 50 of 50, 0 X reads, 0 violations of the standard-cell checks; SRAM checks, reset checks and the SRAM read delay of the SDF not applied |
| s2b final netlist, SDF at min_ff (gls_sdf_minff_50img_s2b_2026-11-24) | 50 (1 to 50) | - | 50 of 50, 0 X reads, 0 violations of the standard-cell checks; SRAM checks, reset checks and the SRAM read delay of the SDF not applied |
| s2b final netlist, SDF at max_ss and min_ff (gls_sdf_s2b_2026-11-03) | 4 (0, 340, 449, 460) | - | 4 of 4 at both corners, 0 X reads, 0 violations of the standard-cell checks; SRAM checks, reset checks and the SRAM read delay of the SDF not applied |
| s2b final netlist, SDF at min_ff (gls_sdf_500_s2b_2026-12-04, gls_sdf_img180_interp_s2b_2026-12-21) | 500 (0 to 499) | 497 | 500 of 500, image 180 in interpreted mode, 0 X reads, 0 violations of the standard-cell checks; SRAM checks, reset checks and the SRAM read delay of the SDF not applied |
| s2b final netlist, SDF with SRAM and reset checks applied (gls_sdf_sram_sample_s2b_2026-12-05) | 20 (0, 1, 2, 40, 78, 117, 155, 180, 193, 231, 270, 308, 340, 346, 384, 423, 449, 460, 461, 499) | - | 40 of 40 across max_ss and min_ff, 0 X reads, 0 violations of the SRAM checks; max_ss 0 reports from the standard-cell and reset checks; min_ff 4 reports per run on the reset synchroniser, all simulator errors (W-GLS-RST); the SRAM read delay of the SDF not applied |
| s2b final netlist, SDF at max_ss with SRAM checks and SRAM read delay applied (gls_sdf_500_max_ss_s2b_2026-12) | 500 (0 to 499) | 497 | 500 of 500, 0 X reads, 0 violations of the standard-cell checks and of the SRAM setup and hold checks |
| s2b final netlist, SDF at min_ff with SRAM checks and SRAM read delay applied (gls_sdf_minff_delay_s2b_2026-12-27) | 4 (0, 340, 449, 460) | 1 | 4 of 4, 0 X reads, 0 violations of the standard-cell checks and of the SRAM setup and hold checks |

The three label misses (340, 449, 460) are errors of the INT8 model, so 497 of the 500 equal the label. A 12 ns clock gives 71,046 violations of the standard-cell checks (gls_sdf_s2b_2026-11-03). Two SRAM setup limits raised to 15 ns give 13,894, all on SRAM checks (gls_sdf_checks_s2b_2026-12-04).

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

Static at ff 1.95 V, default activity (52.68 mW, ir_edge210_r2.log:11), with 210 met5 sources, 200 at the strap ends on the two edges and 10 further in (ir_em_s2b_210_2026-11-28): 1.99 mV on VDD and 2.00 mV on VSS. Over seven runs with identical inputs the worst VSS drop was 1.959 to 2.001 mV. The earlier 224-source model, which also fed 14 strap breaks inside the core, gave 1.79 and 1.73 mV; sources along the straps at a 12-track pitch give 0.284 and 0.320 mV. EM against the tech LEF limits on the 210-source model (pg_checks_s2b_2026-12-22): via4 with one cut at 26.9 % on VSS and 22.9 % on VDD, met4 wire 4.7 %, met1 rail 8.4 %.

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

## What signed off means

The layout of record is p119_final_t1550_s2b, tag `signoff-15p5ns-s2b`: 15.5 ns clock (64.5 MHz), 11 SRAM macros of 1 KB, die 2084.08 x 2058.56 um. Layout, SDC and RTL logic have not changed since that tag; one later commit edits comments in rtl/mac/mac_array.v (3fd221f). The older tag signoff-15.5ns-2026-10-30 has the same GDS, netlist and RTL.

The period is set by timing: max_ss reaches zero setup at 14.7466 ns. Seven flow runs at or near 15.5 ns, their slack adjusted to 15.5 ns where they used another period, gave +0.5531 to +0.9221 ns of max_ss setup before the ECO, a spread of about 0.37 ns (DEC-20, flow_spread_s2b_2026-12-21). At 15.5 ns the layout of record has +0.7534 ns after the ECO. One image takes 5.3882 ms, 185.6 images per second, and 221.77 uJ (DEC-16).

Signed off here means all of the following, each with its evidence folder under docs/evidence:

- Setup and hold met at the 9 PDK corners with propagated clocks and OCV derate: worst setup +0.7534 ns (max_ss), worst hold +0.0643 ns (max_ff), TNS 0. The derate is a flat 5 %; a straight line through the 5 % and 10 % results puts the first failure at 7.6 %, hold at max_ff (docs/CONSTRAINTS.md). Hold is -0.0119 ns at max_ff with CRPR off (derate_crpr_s2b_2026-11-18). The flow's signoff STA used the TT SRAM library at all 9 corners; a rerun with estimate SRAM libraries at the SS and FF corners gives the same worst setup and hold (sta_est_9corner_s2b_2026-10-30). The SRAM was never characterized at SS or FF.
- The physical checks ran on the GDS with sha256 1fcb24d6a591cd39 (layout_record_s2b_2026-12-24) and its database. Route DRC, KLayout DRC (flow deck), Magic DRC and XOR each give 0, and OpenROAD check_antennas gives 0 nets and 0 pins on the final database. The flow deck leaves the SRAM areas out of some rules, and Magic reads the SRAMs as LEF abstracts, from the DEF and from the GDS. The KLayout sky130A.lydrc deck, run with its default back-end and off-grid rules, gives 79,522 items, all inside the SRAM macros (drc_record_s2b_2026-11-20). LVS from the GDS matches at transistor level for the standard cells except the fill_1, fill_2 and tap cells, with the SRAMs, tie cells and diodes matched by pins (lvs_transistor_s2b_2026-11-20).
- Static IR is 3.99 mV, 1.99 mV of VDD drop plus 2.00 mV of VSS rise, or 13.3 % of an assumed 30 mV static share. The run uses ff 1.95 V, default activity (52.68 mW) and 210 met5 sources, 200 at the strap ends on the two edges and 10 further in (ir_em_s2b_210_2026-11-28).
- The RTL gives the INT8 model's digit on all 10,000 test images, and the routed netlist with SDF delays gives the same digit on images 0 to 499 at max_ss and at min_ff, with 0 X reads by the host. The 4 reset-release warnings at min_ff were simulator errors: it read the SDF recovery limits with the wrong sign (f9f7149). A sweep of 17 reset release times gives the right digit and no X reads at every one. The simulator gave no report for a release about 295 ps after the edge, so the sweep does not check release timing (W-RSTSYNC).
- Synthesis and routed netlists: miter UNSAT with a SAT canary (equivalence_s2b_2026-10-29). RTL to synthesis: all 6,092 register-cut checks are proven, the last 18 of them by case splits (docs/VERIFICATION.md). The rules this proof assumes hold after reset (docs/evidence/reset_base_case_s2b_2026-12-25).

## Model limits

The 9 STA corners are the tt, ss and ff cell libraries, each with min, nom and max extraction. The flow read one SRAM library at all 9 corners, the vendor's TT 1.8 V 25 C file (sha256 7cd70c91074a336d), and its tables stop at 0.04 ns of input slew. A rerun with SS and FF estimate libraries gives the same worst setup and hold. Setup out of the SRAM fails only when the TT clock-to-dout is multiplied by 6.5530 (sram_breakeven_waivers_s2b_2026-11-17). SRAM power is the library's fixed energy per clock: 26.6529 mW of the 48.6888 mW vectorless total is SRAM clock-pin energy.

## Numbers

| | Value | Source |
|---|---|---|
| Die | 2084.08 x 2058.56 um, 11 SRAM macros, 47,448 standard cells: 22,782 taps, 615 diodes and 24,051 logic, flop, buffer and clock cells. Standard cells cover 7.3 % of the core and 16.4 % of the core outside the macros. Areas in um2: die 4,290,200, core 4,033,540, macros 2,236,010, standard cells 295,468 <!-- derived: 24,051 = 47,448 - 22,782 - 615; to six digits 4,290,200 = 2084.08 x 2058.56, 4,033,540 = 2023.08 x 1993.76, 2,236,010 = 11 x 455.3 x 446.46 --> | final/metrics.json, [FLOORPLAN.md](FLOORPLAN.md), [tap_reach_s2b_2026-11-19](evidence/tap_reach_s2b_2026-11-19) |
| Synthesis | 17,316 cells, 200,353 um2 of standard cells, 2,753 flops (Yosys 0.46) <!-- derived: 2,753 = 2,751 + 2 --> | [TOOLS.md](TOOLS.md), [synthesis_review_s2b_2026-11-18](evidence/synthesis_review_s2b_2026-11-18) |
| Clock | 15.5 ns at 9 corners; worst setup reaches 0 at 14.7466 ns (max_ss, reg to reg). -40 C at 1.60 V is not claimed: setup closes at 16.6 ns there (DEC-21) | [corner_set_s2b_2026-11-20](evidence/corner_set_s2b_2026-11-20), [period_sweep_s2b_2026-11-19](evidence/period_sweep_s2b_2026-11-19) |
| Worst slack | setup +0.7534 ns (max_ss), hold +0.0643 ns (max_ff), TNS 0; hold is -0.0119 ns at max_ff with CRPR off | [sta_est_9corner_s2b_2026-10-30](evidence/sta_est_9corner_s2b_2026-10-30), [derate_crpr_s2b_2026-11-18](evidence/derate_crpr_s2b_2026-11-18) |
| Physical checks | route, KLayout flow-deck and Magic DRC, XOR 0; antenna 0 nets and 0 pins in OpenROAD check_antennas, 615 diode_2 in the DEF; KLayout sky130A.lydrc (back-end and off-grid rules) 79,522 items, all inside the SRAM macros; LVS 24,468 devices and 24,320 nets match | [drc_record_s2b_2026-11-20](evidence/drc_record_s2b_2026-11-20), [lvs_transistor_s2b_2026-11-20](evidence/lvs_transistor_s2b_2026-11-20), [sram_antenna_s2b_2026-11-19](evidence/sram_antenna_s2b_2026-11-19) |
| IR drop | 3.99 mV static (1.99 mV VDD + 2.00 mV VSS), ff 1.95 V, 210 met5 sources, 200 at the strap ends on the two edges and 10 further in, SRAM power from the TT library | [ir_em_s2b_210_2026-11-28](evidence/ir_em_s2b_210_2026-11-28) |
| Latency | 347,627 clocks, 5.3882 ms per image, 185.6 images per second <!-- derived: 185.6 = 1000 / 5.3882 --> | [activity_power_s2b_2026-11-18](evidence/activity_power_s2b_2026-11-18) |
| Power | 41.159 mW average at nom_tt from the switching activity of image 0, 221.77 uJ per image; the SRAMs take 26.862 mW of it, a fixed energy per clock in the SRAM library | [activity_power_s2b_2026-11-18](evidence/activity_power_s2b_2026-11-18), [lowpower_case_s2b_2026-11-22](evidence/lowpower_case_s2b_2026-11-22) |
| Accuracy | 99.03 % on the 10,000 test images (INT8 model, same as FP32), which also picked the training epoch (LIM-25) | [accuracy_fp32_10k_2026-10-28](evidence/accuracy_fp32_10k_2026-10-28) |
| Hold-fix cells | 2,810 | [hold_attribution_s2b_2026-11-20](evidence/hold_attribution_s2b_2026-11-20) |

## Design decisions

- The weights started as a ROM in logic, and detailed routing never converged. Moving them into two SRAM banks cut routing demand by 79.1 % on the same die. Global-route overflow was 35,759 in a 5-iteration probe of the earlier nine-macro placement (grt_probe_fp_base_2026-09-25) and 0 with the banks (DEC-02).
- At 19 ns, narrower dies on a 3 x 4 macro grid failed hold by 0.0276 ns at 1,900 um and 0.053 ns at 1,750 um, with 40 and 39 SRAM output pins over max-cap; 1,650 um did not place. The ring of SRAMs on the die edges met setup and hold with nominal 40 um channels (34.98 to 43.14 um between the side SRAMs). A 10 um macro halo instead of 20 took max-cap from 38 pins to 0.
- I calibrated pre-route RC to extraction after 246 slew violations showed up only after routing. The tech LEF wire capacitance was low by a median 2.01x.
- The hold margin at global route is the lever on hold cells. In the 19 ns runs behind this choice, 0.1 ns gave 871 fewer hold cells than 0.2 ns (2,397 against 3,268), but hold failed at the ff corners after the antenna ECO; 0.15 is the setting of record.
- The post-route ECO on the 15.5 ns run ends with two antenna repair passes, which took the nets over the limit in OpenROAD check_antennas from 47 to 0. It keeps all 220 SRAM address pins under 0.077 ns of slew; the 0.04 ns SRAM table limit is still exceeded at the ss and tt corners (W-SLEW); the ECO is replayed by one script and checked by equivalence and LVS (eco_chain_s2b_2026-11-17).

## How it was checked

- 10,000-image RTL regression against the Python INT8 model, 10,000 of 10,000 equal (rtl_regression_10k_s2b_2026-11-24); layer-by-layer scoreboard on 500 images, 0 mismatches in any layer.
- SDF gate-level simulation of the routed netlist on images 0 to 499 at max_ss with SRAM setup and hold checks: 500 of 500 equal the INT8 model, 0 X reads, 0 violations of these and of the standard-cell checks (gls_sdf_500_max_ss_s2b_2026-12). Reset recovery and removal checks are not usable in this simulator (W-GLS-RST). The SRAM read delay in that SDF is the typical 0.394 ns, not the 0.760 ns scaled to SS; image 0 still matches at 3.55 ns and fails at 4.73 ns (gls_sram_read_delay_2026-12-21). At min_ff the same 500 images match without SRAM checks, without reset recovery or removal and without the SRAM read delay of the SDF: 499 compiled (gls_sdf_500_s2b_2026-12-04), and image 180 in interpreted mode, because the compiled simulator crashes on it (gls_sdf_img180_interp_s2b_2026-12-21). That set has 0 X reads and 0 violations of the standard-cell checks; at a 12 ns clock the same set-up reports 71,046, so those checks can fail. With SRAM and reset checks applied, a 40-run sample matches 40 of 40; its 4 reset-release warnings in each min_ff run are simulator errors (W-GLS-RST).
- Equivalence: synthesis to routed netlist UNSAT; RTL to synthesis 6,092 of 6,092 checks proven. The last 6, bits 28 to 33 of one multiplier product at one constant, needed a second case split.
- 9 of 9 injected faults are caught. 13 directed host tests, a randomized host with AXI timing skew on 50 images and a 4-state X check on 50 images pass. Coverage on 5 images is line 113/125 (90.4 %), toggle 8,120/9,412 (86.3 %), branch 247/252 (98.0 %) and expression 85/90 (94.4 %); docs/VERIFICATION.md explains every low-hit line.

## Bugs found

- Global routing ran optimistic until run 9. GRT_ADJUSTMENT was 0.05, and raising it to 0.3 changed nothing on the metal layers, because the PDK's per-layer adjustments override it. Setting GRT_LAYER_ADJUSTMENTS to 0.3 on met1 to met5 is what reaches the metal layers (LIM-04).
- OpenLane's checkers skipped corners whose names did not match their pattern, so violations at those corners were never reported: runs with 24 and 21 hold violations passed while runs with 3 failed (docs/upstream/openlane_checker_corner_wildcards.md). scripts/checks/checker_audit.py now checks every corner. The max-cap and max-slew checkers still match no corner with their default setting.
- Magic's GDS put the die boundary at twice the real size because from 8.3.606 Magic reads the FIXED_BBOX property in lambda and the flow's scripts double it. Magic is pinned to 8.3.489.
- test_pool failed 3 of its 5 tests after the requantizer was pipelined. Its monitor filed writes by FSM state and lost the last two writes of each conv layer, which land after the state changes. The RTL was right; I fixed the monitor.
- The AXI slave dropped a write when AW and W came in different cycles, and a new read could overwrite a pending one. The fix adds 38 flops and is in the layout of record; the protocol monitor passes on it and fails on the old slave.
- The CI synthesis check had never passed on GitHub: GitHub's Node runtime cannot start inside the OpenLane image. The workflow now checks out on the host and runs the tools in the image. The debug journal records run 39658578253 as passed on GitHub on 2026-10-22. The workflow changed on 2026-12-05 (dce0c19) and has not run since; the repo has no remote now.

## Other results

- Keeping every weight in SRAM would take 24 macros, 4.879 mm2, more than the whole 4.034 mm2 core of the layout of record, so the design uses 11 and streams the weights (DEC-02).
- Two runs of the same config wrote byte-identical netlist, DEF, ODB, SDC and SPEF through step 57, and 288 of 289 final metrics match. The Magic GDS differs only in a two-letter prefix on 156 cells inside the SRAM. A repeat can also differ: the power grid step can write another DEF on the same inputs unless PYTHONHASHSEED is fixed (rebuild_compare_s2b_2026-11-28).
- Planted faults: a one-gate change makes equivalence SAT, a one-net change breaks LVS, and a planted met1 shape gives Magic DRC 24. Netgen also reports five faults planted in the netlist extracted from this layout (lvs_canary_s2b_2026-12-28). The KLayout deck of the flow finds a planted met2 gap in a test GDS (make_pv_faults_2026-12-28), and it caught a planted met1 pair on an earlier layout (drc_canary_2026-10-01). There is no planted-fault run for XOR, for OpenROAD's antenna check or for static IR. Magic's antenna rule reports a 1,000 um met1 wire on one gate (drc_test_cells_2026-12-28).
- Six retracted claims are kept with their corrections as REF-01 to REF-06 in docs/DECISIONS.md.

## Rebuild

Rebuilding the layout of record takes hours and has two stages, the flow and then the post-route ECO (docs/REPRODUCE.md). In the checked rebuild the netlists, ODB, DEF and SDC are byte-identical, the GDS differs only in dates and Magic's cell-name prefix, and 288 of 289 metrics are equal (docs/evidence/rebuild_compare_s2b_2026-11-18). A rebuild inside the container image matched 284 of 289; the 5 that differ are LVS counts from an older Netgen (docs/evidence/rebuild_compare_s2b_2026-11-28). The earlier 19 ns layout is rebuilt from tag `signoff-19ns-2026-10-15` with `bash scripts/reproduce_19ns.sh WORKDIR`.

## Release record

Release release-15p5ns-r1 is a block layout, cut on 2026-12-27 from commit 11d6ae8. It is released for review and has not been fabricated. Owner: Bodtee Akshat Rao.

The decision for a tape-out is no-go: the block has no pad ring, seal ring, metal fill or shuttle precheck (DEC-15). A go needs a new layout, the list in [VERIFICATION.md, Bring-up plan](VERIFICATION.md#bring-up-plan), and these rows closed:

| Row | Closed by |
|---|---|
| LIM-01, SRAM timing at SS and FF | a library characterized at those corners |
| W-XTALK | a delta-delay analysis that meets setup and hold |
| W-IR, dynamic | a measured droop inside its budget |
| W-DRC-SRAM | a macro that passes both decks |
| W-LVS-SRAM | an LVS that reads the macro's own netlist |

### Tags and hashes

The older tag signoff-15.5ns-2026-10-30 is on 1cc2665, created 2026-11-17. The current tag signoff-15p5ns-s2b is on d2ce806, created 2026-11-20 and 116 commits later on the same branch. Both hold rtl tree 568846fc. The release commit holds 068e4c16, after a comment-only change (3fd221f). The config file and the resolved configuration differ in no value (config_provenance_s2b_2026-11-21).

Paths are in the run folder p119_final_t1550_s2b unless the row names another place. Rows with 16 characters have the start of the sha256.

| File | sha256 |
|---|---|
| GDS, final/gds | 1fcb24d6a591cd39beda2079b42b8aed89eec0ac06df544972b762984c313e35 |
| Netlist, final/nl | 23871c2910780f15058c5d05a90b85a28aa390988094d942f6be66d46908db25 |
| Netlist with power pins, final/pnl | 1e871711309ef3ee |
| LEF, final/lef | 53796169cabe82a0 |
| DEF, final/def | be593eb9765b4790 |
| ODB, final/odb | ed0ce8b332ab6f4a |
| SPICE, final/spice | d8d013566c03a1b3 |
| SPEF, max, final/spef | fb02344a16aedc6e |
| Metrics, final/metrics.json. It says 443 antenna diodes, carried over from the parent run; the DEF has 615 | ec12422e34d381c1 |
| Synthesis netlist, p119_final_t1550 step 06 | a0bf2e0802fbd65d |
| ODB after the ECO, eco.odb in the ECO folder | 57594d684d7097bd |
| Netlist for gate-level simulation, 22 names changed (gls_inputs_s2b_2026-12-25) | e76b4211ceb53944 |
| Signoff SDC, syn/constraints_t1550.sdc, the one to use | 7d0387b302947613 |
| Place-and-route SDC, syn/constraints_pnr_t1550.sdc, not for signoff: 0.6 ns max transition and max fanout 10 | a7b78bbe71e38e75 |
| final/sdc/mnist_cnn_top.sdc, written by the flow from the row above, not for signoff | 6ff3320c12428f13 |
| Run configuration, pnr/openlane/config_final_t1550.json | 96b1c59800b8e5b8 |

[final_views.sha256](release/final_views.sha256) has the sha256 of the 36 files under final/ and of the two SDC files. In the repo root, with the run folder present, `sha256sum -c docs/release/final_views.sha256` checks them.

| Git object | Hash |
|---|---|
| tree of rtl/ at both signoff tags | 568846fc4e874b8c52d70a17780250d0d8a90523 |
| tree of rtl/ at the release commit | 068e4c166492f3311414558b861824a11958c005 |
| blob of syn/constraints_t1550.sdc | c41475ce8e29e5a63c3736fd4ec17ae327b9e57f |
| blob of syn/constraints_pnr_t1550.sdc | 90cedfb6bdeeddc73aa45cd518de88533c2521c3 |

### Archives

All four are outside git, and so is the GDS. Rows two to four were read back from OneDrive on 2026-12-27.

| Archive | What it holds | sha256 |
|---|---|---|
| mnist_cnn_top_s2b_15p5ns_r1.tar.gz, 79,762,819 bytes | the release: 37 files with GDS, LEF, DEF, ODB, netlists, Liberty, SPICE, SPEF, SDF, SDC and a MANIFEST.sha256 | 311ceaebe673cc5dd1653ac598166e0bc9f37a2d67dff81f9225c9db05328703 |
| mnist_s2b_db_2026-11-17.tar.gz, 382,733,038 bytes | the run database: 789 files, 36 of them under final/ | 5c1501aba32051cfe43221190f92384cea49f3616f884417a2ee0089ccfb14be |
| run_p119_final_t1550.tar.gz, 469,193,117 bytes | the parent run: 1,320 files, 36 of them under final/. Step-43 ODB 766918bb6af7921f, GDS 6fbe93dffe87fd80, metrics.json 75c11b57a0c7e82d. File list compared in full, three files compared byte for byte | b331af51f3a91a566bc3881b93f7f26be871aca39786668243359d21cd77706d |
| run_p119_final_t1550_s2b.tar.gz, 324,577,526 bytes | the run of the layout of record: 729 files, 36 of them under final/. Names and sizes match the disk; GDS and netlist are equal byte for byte | a2117156244c4d2ccc525103e7ac88c09a7f106b237b4819d6edc375f25e67b5 |

### Runs

| Run folder under pnr/openlane/runs | Date | Parent | Hash | Role |
|---|---|---|---|---|
| p119_final_t1550 | 2026-10-28 | RTL commit 0c99b5e | step 06 netlist a0bf2e08, step 43 ODB 766918bb | flow run before the ECO, 74 steps |
| p119_final_t1550_s2b | 2026-10-29 | p119_final_t1550, through the ECO | GDS 1fcb24d6 | signoff layout, 29 steps after the ECO |
| r23_image_flow | 2026-11-26 | none, a run from the RTL | step 20 DEF f68a902fe5b0aa30 | first flow run in the OpenLane image, stopped at step 25 by a Python package version |
| r23_image_flow2 | 2026-11-26 | none, a run from the RTL | step 20 DEF 09bc866be3c26c2a | second flow run in the OpenLane image, all 74 steps, 53 LVS errors with the Netgen 1.5.278 of the image |
| r23n_post | 2026-11-28 | replay of the ECO with the host tools | resolved.json d117a48dda3c0d53 | resumed signoff, stopped by its time limit in step 19 |
| r23n_post2 | 2026-11-28 | r23n_post, step 18 | GDS 35b18c9f4de54cb4 | the 11 remaining steps of the replay; same netlist as the record, and an XOR of the two GDS files finds 0 differing shapes on 52 layers (gds_xor_replay_s2b_2026-12-25) |

The ECO ran in OpenROAD outside OpenLane (eco_chain_s2b_2026-11-17). Folder names with ede98fd carry the hash that commit 0c99b5e had before the history rewrite of 17 November; the tree is the same (s2b_record_counts_2026-11-17).

### Against the 19 ns layout

| Item | 19 ns layout | 15.5 ns layout, release r1 |
|---|---|---|
| Run | p63_19ns_eco | p119_final_t1550_s2b |
| Tag | signoff-19ns-2026-10-15 | signoff-15p5ns-s2b |
| AXI write | dropped when AW and W arrive in different cycles | AW and W in any order |
| Flip-flops | 2,715 | 2,753 |
| SRAM placement | 3 x 4 grid, 2,200 um die | ring, 2,084.08 x 2,058.56 um die |
| Worst setup | +2.9342 ns (max_ss) | +0.7534 ns (max_ss) |
| Worst hold, SRAM SS and FF estimate libraries | +0.0458 ns (max_ff) | +0.0643 ns (max_ff) |
| GDS sha256, first 16 | eb52d9123cbb14a0 | 1fcb24d6a591cd39 |

### Changes from signoff-15p5ns-s2b to the release

642 commits up to 11d6ae8. The layout, both SDC files and config_final_t1550.json are unchanged. In rtl/, 3fd221f edits comments in mac/mac_array.v and bb728eb removes the executable bit from README.md. In syn/, pnr/ and weights/ the README is the one file that changed.

## Limits

README.md lists the limits, highest risk first. The numbered list below has its own order and gives each one at length. The next step for each is in [REVISION_2_PLAN.md](REVISION_2_PLAN.md), except limit 11, which s2b has fixed, and limit 13, which has no planned fix.

1. SRAM timing at the SS and FF corners is an estimate, the TT library scaled by 1.93 and 0.62. The tightest SRAM path is setup from dout at +1.8718 ns at max_ss; with the SS estimate arcs doubled it is still +1.0904 ns (LIM-01). Hold into the SRAM fails if the real hold requirement reaches +0.1054 ns (sram_breakeven_waivers_s2b_2026-11-17).
2. The cold corner ss_n40C_1v60 is outside the 9 and fails setup by 1.0869 ns at 15.5 ns. Operation at -40 C and 1.60 V is not claimed: setup closes at 16.6 ns, and hold is -0.2849 ns with the host latency of the SDC (DEC-21). That hold is on an input-to-register path (RESULTS.md, timing per corner) and does not change at 16.6 ns (cold_16p6_s2b_2026-12-20/README.md:4); with the host latency measured at the cold corner, input hold is +1.6529 ns and the worst hold is +0.8136 ns, register to register (cold_host_model_s2b_2026-11-20/README.md:8).
3. No crosstalk-aware timing. Doubling all coupling capacitance takes setup to -0.7838 ns and hold to -0.1283 ns at max_ss (si_coupling_s2b_2026-11-19/README.md:22). That hold path starts at the input s_araddr[0]. With a host clock that tracks this tree, worst hold is +0.8080 ns and setup is unchanged (coupling_host_model_s2b_2026-12-29).
4. No dynamic IR analysis, and the static run uses default activity instead of simulated switching. A lumped estimate gives a droop of 6.85 to 52.62 mV per clock edge with grid resistance, and 72.28 mV with no refill, over the 60 mV share (droop_s2b_2026-12-22).
5. All 220 SRAM address pins exceed the vendor's 0.04 ns slew table (worst 0.0689 ns). The tables are flat across slew, so this is waived with a bound (W-SLEW in docs/WAIVERS.md).
6. The clock pin sits at the north-edge corner, so the root net is about 2,000 um; moving it above the root buffer moved the mean flop clock arrival by about 0.01 ns at most. SRAM clock-pin slew is 0.5164 ns at max_ss, over the SRAM Liberty default_max_transition of 0.5 ns on 2 of 22 pins (W-CLKSLEW) and over a 0.35 ns target that was never given to the flow (clock_record_s2b_2026-11-20).
7. No clock gating. The 11 SRAMs draw 26.862 mW whatever the chip select, 55.2 % of the vectorless total, 26.6529 mW of it clock-pin energy (lowpower_case_s2b_2026-11-22). The SRAM figure comes from the TT 1.8 V library.
8. One clock and one supply. The AXI host must run on the same clock; there is no CDC. The input delay is a fixed 6.0 ns against a virtual host clock. The block has no clock source of its own: the 0.10 ns of jitter inside the 0.5 ns setup uncertainty is assumed, not measured (clock_uncertainty_basis_2026-11-19).
9. This is a block: no pads, no metal fill (minimum density not checked), no scan or other DFT, no tape-out.
10. Hold-fix cells take 9.5 % of the standard-cell area.
11. The earlier 19 ns layout (tag signoff-19ns-2026-10-15) has the old AXI slave that drops a write when AW and W arrive in different cycles. The layout of record has the fix.
12. Synthesis mapping had no clock-period target: ABC ran the DELAY 3 recipe with the period placeholder `{D}` unfilled. Timing was closed in placement, CTS and routing.
13. 1.40 V is not claimed: at ss_100C_1v40 setup fails by 5.2999 ns, TNS -224.6143 ns (logic only; the SRAM library stays at 1.60 V) (sta_supply_1v40_s2b_2026-12-23).
14. The block's own timing library shows more hold slack at the inputs than the flat layout. A parent chip should keep up to 0.4241 ns of extra input hold margin (W-BLOCKLIB).
15. The gate-level simulator cannot check reset recovery and removal on this design. Release at the SET_B pins rests on the synchroniser structure (W-RSTSYNC); the deassert after it is timed at 10 corners (LIM-03).
16. In gate-level simulation the testbench sets one flop, _29394_ (base_r[0]), to a known value during reset. The flop powers up X and its input logic feeds back on itself, so the simulator cannot clear the X; without this, all 31 images tried read X (gls_sdf_50img_s2b_2026-11-23). A real flop starts at 0 or 1, and image 0 gives the right digit with either start value (gls_checks_rerun_s2b_2026-12).
17. The host must follow five rules (docs/HOST_INTERFACE.md). A start written while busy hangs the run, and only rst recovers it. A start in the first 4 clocks after busy falls is lost. Weight words must come after start; after an image, an early word stalls the bus until rst. There is no WSTRB input, so every write acts on all 32 bits. Pixel writes are not blocked during a run.
18. 472 of the 2,753 flops (17.1 %) hold array entries the RTL never declares. Four weight banks and act_bank are declared 0 to 8 and fc2_buf 0 to 9, and the netlists hold flops for 0 to 15 of each (ledger_checks_s2b_2026-12-01c). They take 3.2 % of the standard-cell area.

One more applies here:

- Gate-level timing simulation covers images 0 to 499 of the 10,000 at max_ss and at min_ff. SRAM setup and hold checks ran on all 500 at max_ss and on 20 images at each corner in the sample, and on 4 images at min_ff in a later set; the other min_ff runs had none. The SRAM read delay of the SDF is applied in the 500-image max_ss set and in that later min_ff set, at its typical value. The older 4-image, 50-image and 500-image min_ff sets and the sample read the SRAM at the 3 ns fixed in their models, inside the 3.55 ns at which image 0 still matches at max_ss (gls_sram_model_delay_s2b_2026-12-27).
