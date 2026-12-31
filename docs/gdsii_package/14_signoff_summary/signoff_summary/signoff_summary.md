# Signoff summary: p119_final_t1550_s2b, 15.5 ns

GDS:      sha256 1fcb24d6a591cd39 (final/gds, Magic stream-out; release archive 311ceaeb)
Netlist:  23871c2910780f15
Corners:  9 flow corners; cold ss_n40C not claimed (DEC-21)

## Signoff checklist (docs/RESULTS.md at a1b6486)

One row per check on p119_final_t1550_s2b. Limit is what the check has to meet; Waiver
names the row in WAIVERS.md that covers anything the result leaves open.

| Check | Tool and deck | Corners | Limit | Result | Status | Waiver | Evidence |
|---|---|---|---|---|---|---|---|
| Detailed-route DRC | OpenROAD detailed router | - | 0 | 0 on the ECO route, down from 14,618 at iteration 0 to 0 at iteration 6; both antenna repair passes after it also end at 0 | Met | router skips some enclosure rules | eco_chain_s2b_2026-11-17/eco.log, drc_record_s2b_2026-11-20 |
| KLayout DRC in the flow | KLayout 0.29.8, sky130A_mr.drc, front-end, back-end, off-grid and seal rules on, floating metal off | - | 0 | 0, with the SRAM areas left out of some rules | Met | - | drc_record_s2b_2026-11-20 |
| KLayout flow deck, SRAMs included | KLayout 0.29.8, sky130A_mr.drc | - | 0 outside the SRAM macros | 21 items, all nsdm or psdm inside the SRAM cells | Waived, MAJOR | W-DRC-SRAM | drc_mr_sram_noexclude_s2b_2026-11-19 |
| KLayout sky130A.lydrc, SRAMs included, front-end rules off (deck default) | sky130A.lydrc | - | 0 outside the SRAM macros | 79,522 items, all inside OpenRAM cells; the SRAM GDS alone gives the same | Waived, MAJOR | W-DRC-SRAM | drc_klayout_full_s2b_2026-11-19, drc_sram_alone_s2b_2026-12-19 |
| Magic DRC from the DEF and from the GDS | Magic 8.3.489, SRAMs as LEF abstracts | - | 0 | COUNT 0; a planted met1 shape gives 24 | Met | Magic reader messages on the SRAM GDS checked by an allowlist to OpenLane Magic DRC step off from run 6 | magic_drc_hybrid_s2b_2026-11-17, magic_drc_gds_s2b_2026-11-17 |
| XOR, Magic against KLayout stream-out | flow | - | 0 | 0, layers 235/4 (prBoundary.boundary) and 81/14 (areaid.lowTapDensity) ignored; the full XOR gives 16 differences, all on 81/14 | Met | - | drc_record_s2b_2026-11-20, gds_xor_full_s2b_2026-12-19 |
| Antenna | OpenROAD check_antennas, SRAM gate area annotated | - | 0 | 0 nets, 0 pins, 615 diodes | Met | W-ANT | drc_record_s2b_2026-11-20 |
| Maximum and minimum metal density | KLayout, met_min_ca_density.lydrc | - | 0 | maximum 0 items, 3.69 % (met3) to 26.31 % (li1); minimum not run, no fill | Maximum met; minimum open, MINOR | W-DENSITY | density_s2b_2026-11-19 |
| LVS | Magic 8.3.489 extraction from the GDS, Netgen 1.5.322 | - | match | 24,468 devices and 24,320 nets match, with the fill_1, fill_2 and tap cells left out; SRAMs, tie cells and diodes matched by pins; a one-net canary is caught | Met; SRAM interior waived, MAJOR | W-LVS-SRAM | lvs_transistor_s2b_2026-11-20 |
| Setup | OpenSTA in OpenROAD, 9 corners, propagated clock, derate 0.95 / 1.05 with CRPR, 0.5 ns uncertainty | 9 | 0 | +0.7534 ns at max_ss, TNS 0 | Met; SRAM models open, MAJOR | SRAM timed with TT data at every corner | sta_est_9corner_s2b_2026-10-30 |
| Hold | same, 0.25 ns uncertainty | 9 | 0 | +0.0643 ns at max_ff, TNS 0; -0.0119 ns there with CRPR off | Met; SRAM models open, MAJOR | SRAM timed with TT data at every corner | sta_est_9corner_s2b_2026-10-30, derate_crpr_s2b_2026-11-18 |
| Crosstalk bound | OpenSTA, all coupling capacitance x 2, max_ss | max_ss | none set | setup -0.7838 ns, hold -0.1283 ns | Open, MAJOR (W-XTALK) | see Limits | si_coupling_s2b_2026-11-19 |
| Max slew, standard-cell pins | Liberty, 9 corners | 9 | 0.75 ns | 0 pins over | Met | W-DRV | sram_breakeven_waivers_s2b_2026-11-17 |
| Max slew, SRAM address pins | SRAM Liberty table 0.04 ns, target 0.077 ns | 9 | 0.077 ns | 220 over 0.04 ns at each ss corner, 60 / 45 / 27 at max / nom / min tt, 0 at ff; 0 over 0.077 ns, worst 0.0689 ns | Open, MINOR | SRAM input timing arcs are extrapolated / W-SLEW | sram_breakeven_waivers_s2b_2026-11-17 |
| Max slew, SRAM clock pins | SRAM Liberty default_max_transition, max_ss only | max_ss | 0.5 ns | 2 of 22 over, worst 0.5164 ns (u_feat_buf.g_sram[6].u_sram/clk0); all 22 over the 0.04 ns table; other 8 corners not measured | Open, MINOR | W-CLKSLEW | clock_tree_s2b_2026-11-17 |
| Max cap, max fanout | Liberty, 9 corners | 9 | 0 | 0 | Met | - | sta_est_9corner_s2b_2026-10-30 |
| Min pulse width | OpenSTA, 9 corners, TT SRAM library at every corner | 9 | 0 | worst slack 6.5956 ns at max_ss, on an SRAM clk1 pin, against 0.9405 ns required | Met | - | pulse_width_sram_clock_s2b_2026-11-17 |
| Unconstrained endpoints | check_timing | 9 | 0 outside tie cells | 44, all tie cells | Met | 44 unconstrained endpoints are tie-cell driven | sta_est_9corner_s2b_2026-10-30 |
| Reset recovery and removal | OpenSTA | 10 | timed | not timed in signoff: rst is a false path to the 2 SET_B pins of the synchroniser; measured without it, the removal check fails at all 10 corners: -1.1424 ns at min_ff to -3.1478 ns at max_ss over the 9 PDK corners, worst pin at each corner, recovery +10.04 to +11.81 ns, and -3.6693 ns at -40 C and 1.60 V, a corner not claimed, recovery +12.27 ns | Waived | W-RSTSYNC | reset_synchroniser_s2b_2026-11-17, reset_timing_10corners_s2b_2026-12-25 |
| Static IR | OpenROAD PSM, ff 1.95 V, 210 met5 sources, 200 at the strap ends on the two edges and 10 further in | ff, 1.95 V | 30 mV static share of a 90 mV budget, VDD drop plus VSS bounce | 3.99 mV at 52.68 mW (1.99 VDD, 2.00 VSS); 3.52 mV with the earlier 224-source model | Static met; dynamic open, MAJOR | W-IR | ir_em_s2b_210_2026-11-28, ir_em_s2b_2026-10-30, ir_budget_s2b_2026-11-19 |
| EM, power grid and signal nets | OpenROAD PSM; RMS bound per net | ff, 1.95 V | under the limit | via4 26.9 % of one cut on VSS, 22.9 % on VDD, 210-source model; 0 of 24,031 nets over 0.854 mA | Met | - | pg_checks_s2b_2026-12-22, em_signal_clock_s2b_2026-11-22 |
| Equivalence, synthesis to routed netlist | Yosys and ABC, flop-cut miter | - | UNSAT | UNSAT, one-gate canary SAT | Met | - | equivalence_s2b_2026-10-29 |
| Equivalence, RTL to synthesis | Yosys and ABC, case split | - | all checks proven | 6,092 of 6,092 | Met | RTL-to-netlist equivalence: partial by EQY, proved by a register cut / RTL-to-netlist equivalence not checked inside the flow | equiv_casesplit2_1454_1462_s2b_2026-11-24 |
| Tap distance for latch-up | tap_reach.py on the final DEF | - | 15 um | 0 of 154,043 cells over, worst 14.62 um | Met | - | tap_reach_s2b_2026-11-19 |
| Gate-level simulation with SDF | OSS-CVC, SDF of the final layout | max_ss, min_ff | digit equals the INT8 model | 500 of 500 at max_ss, with SRAM setup and hold checks and the SRAM read delay of the SDF; 500 of 500 at min_ff without them, 499 compiled and image 180 in interpreted mode; 0 X reads, 0 violations from the checks applied, the standard cells at both corners and SRAM setup and hold at max_ss; a 40-run sample with SRAM and reset checks at both corners gives 40 of 40, and its 4 reports in each min_ff run are simulator errors | Met; the 4 reset reports at min_ff are simulator errors (closed). The SRAM read delay is the typical 0.394 ns; image 0 still matches at 3.55 ns and fails at 4.73 ns | W-GLS-RST | gls_sdf_500_max_ss_s2b_2026-12, gls_sdf_500_s2b_2026-12-04 (min_ff), gls_sdf_img180_interp_s2b_2026-12-21, gls_sdf_sram_sample_s2b_2026-12-05 |

Not claimed: operation at -40 C and 1.60 V, where setup closes at 16.6 ns (DEC-21), and operation at 1.40 V, where setup fails by 5.2999 ns at ss_100C_1v40. The crosstalk row is negative with all coupling capacitance doubled: setup -0.7838 ns, hold -0.1283 ns.

Every max-slew violation the flow reports at the 9 corners is on an SRAM address pin (W-SLEW). The clock-pin row above comes from a separate check.

error.log of the signoff run holds 36 messages from Magic reading the vendor SRAM GDS: shapes on layers 33/42, 33/43, 22/21, 22/22 and 235/0, which Magic does not know, in four OpenRAM bitcell cells. The logs of steps 13 (stream-out) and 15 (LEF) hold the same kind of message.

## Timing per corner (docs/RESULTS.md)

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

## Known negatives and open items, stated

From docs/RESULTS.md at a1b6486:

Not claimed: operation at -40 C and 1.60 V, where setup closes at 16.6 ns (DEC-21), and operation at 1.40 V, where setup fails by 5.2999 ns at ss_100C_1v40. The crosstalk row is negative with all coupling capacitance doubled: setup -0.7838 ns, hold -0.1283 ns.

Every max-slew violation the flow reports at the 9 corners is on an SRAM address pin (W-SLEW). The clock-pin row above comes from a separate check.

The ss_n40C_1v60 rows of the timing table above (setup -1.0869 ns) are the cold-corner case named here.

## All open items by stage (27)

- architecture_and_rtl: Linter warnings do not stop the flow
- architecture_and_rtl: The training epoch was picked on the test set
- rtl_verification: W-AXI s2b is built from the RTL of record, which contains the AXI fix; that RTL matches the INT8 model on 10,000 of 10,000 images
- rtl_verification: W-HOSTBUSY With the documented sequence the block gives the INT8 digit on 10,000 of 10,000 images. A start written while busy clears the weight count a
- synthesis_and_constraints: RTL-to-netlist equivalence is not checked inside the flow
- clock_tree_and_reset: W-CLKSLEW SRAM clock pin slew at max_ss: 2 of the 22 clk0 and clk1 pins are over the 0.5 ns default_max_transition of the SRAM Liberty, g_sram[6] clk0
- clock_tree_and_reset: W-RSTSYNC 2 asynchronous pins on the final netlist 23871c2910780f15, SET_B of _29161_ (dfstp_1) and _29162_ (dfstp_2). _29161_ D is tied low by a conb
- routing_and_antenna: The router does not check some enclosure rules
- routing_and_antenna: W-ANT Gate areas annotated in the database; OpenROAD check_antennas 0 nets and 0 pins; 339 signal nets have only SRAM gates, 2 of them with a diod
- routing_and_antenna: W-LONGWIRE 91 routed nets over 1,000 um on the s2b DEF (24,075 nets, 1,260,074.8 um in total). Longest clk 2,006.57 um, then 3 clock leaf nets at 1,603
- routing_and_antenna: W-TIEANT Of the 90 pins in the block LEF, the 32 tie-driven outputs carry neither gate nor diffusion area, 9 other outputs carry diffusion area only,
- eco: W-DONTUSE 7 buf_16 placed by the post-route ECO slew pass on feature-SRAM din0 drivers (wire150, wire151, max_length1181, wire1182, wire108, max_lengt
- eco: W-ECOMET s2b final metrics.json keeps the parent's route__net 23,881 and route__wirelength 1,225,395; the s2b DEF has 24,075 nets and 1,260,074.8 um.
- timing_signoff: The flow times the SRAM with TT data at every corner
- timing_signoff: SRAM input timing arcs are extrapolated (vendor tables stop at 0.04 ns input slew)
- timing_signoff: W-BLOCKLIB The Liberty files of the block show more slack at its pins than the flat layout: up to 0.4682 ns of input setup and 0.4241 ns of input hold 
- timing_signoff: W-DRV Pins other than SRAM address pins over 0.75 ns: 0 at all 9 corners
- timing_signoff: W-XTALK OpenSTA has no delta-delay analysis and uses no aggressor timing windows. Doubled coupling at max_ss: setup -0.7838 ns reg to reg, -0.6219 n
- ir_drop_and_power: W-IR Static at ff 1.95 V: 1.99 mV VDD and 2.00 mV VSS with 210 met5 sources, 200 at the strap ends on the two edges and 10 further in, 3.99 mV at
- ir_drop_and_power: W-POWER SRAM power at SS and FF uses the TT library, the only one with power data. Its internal part, 26.6529 mW, is charged every cycle whatever th
- gate_level_simulation: W-GLS-RST SDF gate-level simulation at min_ff_n40C_1v95, 15.5 ns, with the GLS-only cell library copy a3c1700b that splits $recrem into $recovery and 
- physical_verification_and_gds: Magic's reader messages on the vendor SRAM GDS are checked by an allowlist, not treated as fatal
- physical_verification_and_gds: Magic DRC checks the SRAM macros as abstracts; KLayout DRC reads their full layout
- physical_verification_and_gds: W-DENSITY Maximum-density deck: 0 items; no fill, minimum density not checked
- physical_verification_and_gds: W-DRC-SRAM KLayout sky130A.lydrc (back-end and off-grid rules; sha256 81cf4f998fc6fb69 in PDK 0fe599b2) on the full GDS (sha256 1fcb24d6a591cd39): 79,5
- physical_verification_and_gds: W-LVS-SETUP The Netgen set-up of the PDK (sky130A_setup.tcl, sha256 7a33f3f54fab57a9, lines 177 to 185) adds the widths of parallel transistors, accepts
- physical_verification_and_gds: W-LVS-SRAM Magic extraction gives 43 warnings of port pairs shorted inside the OpenRAM cells, 11 different pairs: GND and gnd, VDD and vdd, BL0 and bl0

## Files

tool.png                 the signoff checklist of record
tool_layout.png          KLayout render of the GDS of record 1fcb24d6, full die
plot_fig_negatives_s2b.png, plot_fig_qor_closure_s2b.png, plot_fig_corner_grid_s2b.png   figures of record, docs/figures/08_timing/

## Source

| file | taken from | sha256 |
|---|---|---|
| RESULTS.md | repo at 3a3fd70: docs/RESULTS.md | 3d9163d53e502f6f |
| mnist_cnn_top.gds (rendered) | run archive mnist_cnn_top_s2b_15p5ns_r1.tar.gz | 1fcb24d6a591cd39 |
