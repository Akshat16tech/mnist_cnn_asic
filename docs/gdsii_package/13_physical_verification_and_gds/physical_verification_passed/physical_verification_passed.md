# Physical verification and GDS, passed: layout of record p119_final_t1550_s2b

Run:      p119_final_t1550 (front end and PnR) and p119_final_t1550_s2b (signoff), 15.5 ns
GDS:      final/gds/mnist_cnn_top.gds, sha256 1fcb24d6a591cd39 (checked in the release archive 311ceaeb)
Netlist:  23871c2910780f15

## Result of record (docs/RESULTS.md at a1b6486)

### Signoff checklist

One row per check on p119_final_t1550_s2b. Limit is what the check has to meet; Waiver
names the row in WAIVERS.md that covers anything the result leaves open.

| Check | Tool and deck | Corners | Limit | Result | Status | Waiver | Evidence |
|---|---|---|---|---|---|---|---|
| Detailed-route DRC | OpenROAD detailed router | - | 0 | 0 on the ECO route, down from 14,618 at iteration 0 to 0 at iteration 6; both antenna repair passes after it also end at 0 | Met | [router skips some enclosure rules] | eco_chain_s2b_2026-11-17/eco.log, drc_record_s2b_2026-11-20 |
| KLayout DRC in the flow | KLayout 0.29.8, sky130A_mr.drc, front-end, back-end, off-grid and seal rules on, floating metal off | - | 0 | 0, with the SRAM areas left out of some rules | Met | - | drc_record_s2b_2026-11-20 |
| KLayout flow deck, SRAMs included | KLayout 0.29.8, sky130A_mr.drc | - | 0 outside the SRAM macros | 21 items, all nsdm or psdm inside the SRAM cells | Waived, MAJOR | W-DRC-SRAM | drc_mr_sram_noexclude_s2b_2026-11-19 |
| KLayout sky130A.lydrc, SRAMs included, front-end rules off (deck default) | sky130A.lydrc | - | 0 outside the SRAM macros | 79,522 items, all inside OpenRAM cells; the SRAM GDS alone gives the same | Waived, MAJOR | W-DRC-SRAM | drc_klayout_full_s2b_2026-11-19, drc_sram_alone_s2b_2026-12-19 |
| Magic DRC from the DEF and from the GDS | Magic 8.3.489, SRAMs as LEF abstracts | - | 0 | COUNT 0; a planted met1 shape gives 24 | Met | [Magic reader messages on the SRAM GDS checked by an allowlist] to [OpenLane Magic DRC step off from run 6] | magic_drc_hybrid_s2b_2026-11-17, magic_drc_gds_s2b_2026-11-17 |
| XOR, Magic against KLayout stream-out | flow | - | 0 | 0, layers 235/4 (prBoundary.boundary) and 81/14 (areaid.lowTapDensity) ignored; the full XOR gives 16 differences, all on 81/14 | Met | - | drc_record_s2b_2026-11-20, gds_xor_full_s2b_2026-12-19 |
| Antenna | OpenROAD check_antennas, SRAM gate area annotated | - | 0 | 0 nets, 0 pins, 615 diodes | Met | W-ANT | drc_record_s2b_2026-11-20 |
| Maximum and minimum metal density | KLayout, met_min_ca_density.lydrc | - | 0 | maximum 0 items, 3.69 % (met3) to 26.31 % (li1); minimum not run, no fill | Maximum met; minimum open, MINOR | W-DENSITY | density_s2b_2026-11-19 |
| LVS | Magic 8.3.489 extraction from the GDS, Netgen 1.5.322 | - | match | 24,468 devices and 24,320 nets match, with the fill_1, fill_2 and tap cells left out; SRAMs, tie cells and diodes matched by pins; a one-net canary is caught | Met; SRAM interior waived, MAJOR | W-LVS-SRAM | lvs_transistor_s2b_2026-11-20 |
| Setup | OpenSTA in OpenROAD, 9 corners, propagated clock, derate 0.95 / 1.05 with CRPR, 0.5 ns uncertainty | 9 | 0 | +0.7534 ns at max_ss, TNS 0 | Met; SRAM models open, MAJOR | [SRAM timed with TT data at every corner] | sta_est_9corner_s2b_2026-10-30 |
| Hold | same, 0.25 ns uncertainty | 9 | 0 | +0.0643 ns at max_ff, TNS 0; -0.0119 ns there with CRPR off | Met; SRAM models open, MAJOR | [SRAM timed with TT data at every corner] | sta_est_9corner_s2b_2026-10-30, derate_crpr_s2b_2026-11-18 |
| Crosstalk bound | OpenSTA, all coupling capacitance x 2, max_ss | max_ss | none set | setup -0.7838 ns, hold -0.1283 ns | Open, MAJOR (W-XTALK) | see Limits | si_coupling_s2b_2026-11-19 |
| Max slew, standard-cell pins | Liberty, 9 corners | 9 | 0.75 ns | 0 pins over | Met | W-DRV | sram_breakeven_waivers_s2b_2026-11-17 |
| Max slew, SRAM address pins | SRAM Liberty table 0.04 ns, target 0.077 ns | 9 | 0.077 ns | 220 over 0.04 ns at each ss corner, 60 / 45 / 27 at max / nom / min tt, 0 at ff; 0 over 0.077 ns, worst 0.0689 ns | Open, MINOR | [SRAM input timing arcs are extrapolated] / W-SLEW | sram_breakeven_waivers_s2b_2026-11-17 |
| Max slew, SRAM clock pins | SRAM Liberty default_max_transition, max_ss only | max_ss | 0.5 ns | 2 of 22 over, worst 0.5164 ns (u_feat_buf.g_sram[6].u_sram/clk0); all 22 over the 0.04 ns table; other 8 corners not measured | Open, MINOR | W-CLKSLEW | clock_tree_s2b_2026-11-17 |
| Max cap, max fanout | Liberty, 9 corners | 9 | 0 | 0 | Met | - | sta_est_9corner_s2b_2026-10-30 |
| Min pulse width | OpenSTA, 9 corners, TT SRAM library at every corner | 9 | 0 | worst slack 6.5956 ns at max_ss, on an SRAM clk1 pin, against 0.9405 ns required | Met | - | pulse_width_sram_clock_s2b_2026-11-17 |
| Unconstrained endpoints | check_timing | 9 | 0 outside tie cells | 44, all tie cells | Met | [44 unconstrained endpoints are tie-cell driven] | sta_est_9corner_s2b_2026-10-30 |
| Reset recovery and removal | OpenSTA | 10 | timed | not timed in signoff: rst is a false path to the 2 SET_B pins of the synchroniser; measured without it, the removal check fails at all 10 corners: -1.1424 ns at min_ff to -3.1478 ns at max_ss over the 9 PDK corners, worst pin at each corner, recovery +10.04 to +11.81 ns, and -3.6693 ns at -40 C and 1.60 V, a corner not claimed, recovery +12.27 ns | Waived | W-RSTSYNC | reset_synchroniser_s2b_2026-11-17, reset_timing_10corners_s2b_2026-12-25 |
| Static IR | OpenROAD PSM, ff 1.95 V, 210 met5 sources, 200 at the strap ends on the two edges and 10 further in | ff, 1.95 V | 30 mV static share of a 90 mV budget, VDD drop plus VSS bounce | 3.99 mV at 52.68 mW (1.99 VDD, 2.00 VSS); 3.52 mV with the earlier 224-source model | Static met; dynamic open, MAJOR | W-IR | ir_em_s2b_210_2026-11-28, ir_em_s2b_2026-10-30, ir_budget_s2b_2026-11-19 |
| EM, power grid and signal nets | OpenROAD PSM; RMS bound per net | ff, 1.95 V | under the limit | via4 26.9 % of one cut on VSS, 22.9 % on VDD, 210-source model; 0 of 24,031 nets over 0.854 mA | Met | - | pg_checks_s2b_2026-12-22, em_signal_clock_s2b_2026-11-22 |
| Equivalence, synthesis to routed netlist | Yosys and ABC, flop-cut miter | - | UNSAT | UNSAT, one-gate canary SAT | Met | - | equivalence_s2b_2026-10-29 |
| Equivalence, RTL to synthesis | Yosys and ABC, case split | - | all checks proven | 6,092 of 6,092 | Met | [RTL-to-netlist equivalence: partial by EQY, proved by a register cut] / [RTL-to-netlist equivalence not checked inside the flow] | equiv_casesplit2_1454_1462_s2b_2026-11-24 |
| Tap distance for latch-up | tap_reach.py on the final DEF | - | 15 um | 0 of 154,043 cells over, worst 14.62 um | Met | - | tap_reach_s2b_2026-11-19 |
| Gate-level simulation with SDF | OSS-CVC, SDF of the final layout | max_ss, min_ff | digit equals the INT8 model | 50

## Fixes adopted on the way

- the signoff checkers were tested with planted faults, 2026-10-02
- OpenLane's Magic DRC step is off from run 6; the hybrid Magic DRC is the signoff check

## Open items, stated

- Magic's reader messages on the vendor SRAM GDS are checked by an allowlist, not treated as fatal
- Magic DRC checks the SRAM macros as abstracts; KLayout DRC reads their full layout
- W-DENSITY: Maximum-density deck: 0 items; no fill, minimum density not checked
- W-DRC-SRAM: KLayout sky130A.lydrc (back-end and off-grid rules; sha256 81cf4f998fc6fb69 in PDK 0fe599b2) on the full GDS (sha256 1fcb24d6a591cd39): 79,5
- W-LVS-SETUP: The Netgen set-up of the PDK (sky130A_setup.tcl, sha256 7a33f3f54fab57a9, lines 177 to 185) adds the widths of parallel transistors, accepts
- W-LVS-SRAM: Magic extraction gives 43 warnings of port pairs shorted inside the OpenRAM cells, 11 different pairs: GND and gnd, VDD and vdd, BL0 and bl0

## Files

tool.png          real lines from the s2b evidence files listed below, with line numbers
tool_layout.png   KLayout render of the GDS of record 1fcb24d6 , full die, all drawn layers
plot_img_gds_labelled_s2b.png figure of record, docs/figures/10_physical_verification/01_img_gds_labelled_s2b.png

## GDS layers (counted 2026-12-31)

Tool:     KLayout batch, klayout -b -r layers.py (in this folder); output layers.txt (in this folder)
GDS:      final/gds/mnist_cnn_top.gds of p119_final_t1550_s2b, sha256 1fcb24d6a591cd39
Routing:  met1 to met5 (RT_MIN_LAYER and RT_MAX_LAYER in resolved.json)

The GDS holds 52 layer and datatype pairs. Shape counts are over the whole hierarchy, the 11 SRAM macros included.

| group | layer | GDS layer/datatype | shapes |
|---|---|---|---|
| Transistors | nwell | 64/20 | 349,899 |
| Transistors | diff | 65/20 | 1,137,568 |
| Transistors | tap | 65/44 | 372,308 |
| Transistors | poly | 66/20 | 2,051,475 |
| Transistors | nsdm | 93/44 | 753,831 |
| Transistors | psdm | 94/20 | 560,759 |
| Contacts | licon | 66/44 | 5,378,061 |
| Contacts | mcon | 67/44 | 5,104,711 |
| Local wiring | li1 | 67/20 | 4,437,932 |
| Metal | met1 | 68/20 | 4,491,887 |
| Metal | met2 | 69/20 | 2,943,712 |
| Metal | met3 | 70/20 | 336,477 |
| Metal | met4 | 71/20 | 66,647 |
| Metal | met5 | 72/20 | 118 |
| Vias | via | 68/44 | 1,417,213 |
| Vias | via2 | 69/44 | 153,183 |
| Vias | via3 | 70/44 | 139,905 |
| Vias | via4 | 71/44 | 2,660 |

Label layers (datatype 5): 64/5, 65/5, 66/5, 67/5, 68/5, 69/5, 70/5, 71/5, 72/5. Pin layers (datatype 16): 122/16, 64/16, 67/16, 68/16, 69/16, 71/16, 72/16.
Other pairs without a name in the map of layers.py: 22/21, 22/22, 33/42, 33/43, 64/18, 64/59, 66/15, 66/83, 78/44, 81/2, 81/4, 81/14, 81/23, 83/44, 95/20, 235/0, 236/0.
So the chip has li1 and five metal layers, 68 to 72 in GDS numbers, met1 to met5; met5 carries 118 shapes, the power straps.

## Source

| file | taken from | sha256 |
|---|---|---|
| RESULTS.md | repo at 3a3fd70: docs/RESULTS.md | 3d9163d53e502f6f |
| README.md | repo at 3a3fd70: docs/evidence/drc_klayout_full_s2b_2026-11-19/README.md | a92a7cc5e7189f52 |
| README.md | repo at 3a3fd70: docs/evidence/drc_mr_sram_noexclude_s2b_2026-11-19/README.md | d3bbe72f4cbda503 |
| README.md | repo at 3a3fd70: docs/evidence/drc_record_s2b_2026-11-20/README.md | 04b614efab0ff781 |
| README.md | repo at 3a3fd70: docs/evidence/drc_sram_alone_s2b_2026-12-19/README.md | 371f4415c2a8b181 |
| README.md | repo at 3a3fd70: docs/evidence/drc_zeroarea_pinlabel_s2b_2026-11-19/README.md | 9f460d62fe4720fa |
| README.md | repo at 3a3fd70: docs/evidence/floating_metal_drc_s2b_2026-11-19/README.md | 59c443e9082f8b8e |
| plot_img_gds_labelled_s2b.png | repo at 3a3fd70: docs/figures/10_physical_verification/01_img_gds_labelled_s2b.png | 66d040cfc8d88afe |
| mnist_cnn_top.gds (rendered) | run archive mnist_cnn_top_s2b_15p5ns_r1.tar.gz, gds/mnist_cnn_top.gds | 1fcb24d6a591cd39 |


## 3D views (2026-12-31)

Folder:   views3d (in this folder). Details in views3d/NOTES.txt, check with sha256sum -c views3d/SHA256SUMS.txt.
GDS:      final/gds/mnist_cnn_top.gds of p119_final_t1550_s2b, sha256 1fcb24d6a591cd39
Shapes:   clipped with KLayout 0.29.8 batch (views3d/scripts/extract3d.py, extract3d_sram.py)
Heights:  "height" lines of sky130A.tech lines 4915 to 4944 (open_pdks 0fe599b2), Magic 3D display values, not foundry cross-section data

| window | area | layers | stills | video |
|---|---|---|---|---|
| w30_acc7 | x 1112.92 to 1142.92, y 1389.88 to 1419.88 um, flop _30437_ at centre | nwell to met5 (16) | 9 stages and exploded, at z1 and z4 | w30_acc7_buildup_z1.mp4 |
| sram_inner | x 248.50 to 268.50, y 327.846 to 347.846 um, inside sky130_sram_1kbyte_1rw1r_8x1024_8 | nwell to met2, met5 (11 with shapes) | 9 stages and exploded, at z1 and z4 | sram_inner_buildup_z1.mp4 |
| die_coarse | whole die 2084.08 x 2058.56 um | met4, via4, met5 and 11 SRAM outlines | 3 stages and exploded, at z1 and z40 | die_coarse_buildup_z40.mp4 |

z1 is real height, z4 and z40 stretch heights only. Exploded views add a display gap between layers and do not change shapes.
In die_coarse the SRAMs are boxes up to the met4 top and standard cells are not drawn.

Decap check, w30 window: 160 instances from the final ODB (views3d/scripts/cells_w30.tcl). decap_4 to decap_12 hold 63.3% of the 367.82 um2 of poly (views3d/data/decap_check.txt).

| file | sha256 (first 16) |
|---|---|
| views3d/mnist_cnn_asic_3d_stack.html | 0bbb86347b223ec1 |
| views3d/video/w30_acc7_buildup_z1.mp4 | 53787c345965e5ed |
| views3d/video/sram_inner_buildup_z1.mp4 | c2e09fbdf8aba985 |
| views3d/video/die_coarse_buildup_z40.mp4 | 173dbda26d55678d |
| views3d/SHA256SUMS.txt | d746fa579a6849d5 |
