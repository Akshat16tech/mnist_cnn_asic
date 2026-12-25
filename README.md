# MNIST digit classifier ASIC in sky130

A small CNN accelerator for MNIST, built to practise block-level physical design end to end. A host loads a 28x28 image and the weights over AXI4-Lite, the design runs two conv layers, two pooling layers and two fully connected layers in INT8, and the host reads back one digit.

I took it from RTL to a signed-off layout with open-source tools only: OpenLane 2.3.10, sky130A, open_pdks 0fe599b2, OpenSTA, Magic 8.3.489, KLayout and Netgen.

## Status

The layout of record is p119_final_t1550_s2b, tag `signoff-15p5ns-s2b`: 15.5 ns clock (64.5 MHz), 11 SRAM macros of 1 KB, die 2084.08 x 2058.56 um. Layout, SDC and RTL logic have not changed since that tag; one later commit edits comments in rtl/mac/mac_array.v (3fd221f). The older tag signoff-15.5ns-2026-10-30 has the same GDS, netlist and RTL.

The period is set by timing: max_ss reaches zero setup at 14.7466 ns. Seven flow runs at or near 15.5 ns, their slack adjusted to 15.5 ns where they used another period, gave +0.5531 to +0.9221 ns of max_ss setup before the ECO, a spread of about 0.37 ns (DEC-20, flow_spread_s2b_2026-12-21). At 15.5 ns the layout of record has +0.7534 ns after the ECO. One image takes 5.3882 ms, 185.6 images per second, and 221.77 uJ (DEC-16).

Signed off here means all of the following, each with its evidence folder under docs/evidence:

- Setup and hold met at the 9 PDK corners with propagated clocks and OCV derate: worst setup +0.7534 ns (max_ss), worst hold +0.0643 ns (max_ff), TNS 0. The derate is a flat 5 %; a straight line through the 5 % and 10 % results puts the first failure at 7.6 %, hold at max_ff (docs/CONSTRAINTS.md). Hold is -0.0119 ns at max_ff with CRPR off (derate_crpr_s2b_2026-11-18). The flow's signoff STA used the TT SRAM library at all 9 corners; a rerun with estimate SRAM libraries at the SS and FF corners gives the same worst setup and hold (sta_est_9corner_s2b_2026-10-30). The SRAM was never characterized at SS or FF.
- The physical checks ran on the GDS with sha256 1fcb24d6a591cd39 (layout_record_s2b_2026-12-24) and its database. Route DRC, KLayout DRC (flow deck), Magic DRC and XOR each give 0, and OpenROAD check_antennas gives 0 nets and 0 pins on the final database. The flow deck leaves the SRAM areas out of some rules, and Magic reads the SRAMs as LEF abstracts, from the DEF and from the GDS. The KLayout sky130A.lydrc deck, run with its default back-end and off-grid rules, gives 79,522 items, all inside the SRAM macros (drc_record_s2b_2026-11-20). LVS from the GDS matches at transistor level for the standard cells except the fill_1, fill_2 and tap cells, with the SRAMs, tie cells and diodes matched by pins (lvs_transistor_s2b_2026-11-20).
- Static IR is 3.99 mV, 1.99 mV of VDD drop plus 2.00 mV of VSS rise, or 13.3 % of an assumed 30 mV static share. The run uses ff 1.95 V, default activity (52.68 mW) and 210 sources at the met5 strap ends on the left and right core edges (ir_em_s2b_210_2026-11-28).
- The RTL gives the INT8 model's digit on all 10,000 test images, and the routed netlist with SDF delays gives the same digit on images 0 to 499 at max_ss and on 50 of them at min_ff, with 0 X reads by the host. The 4 reset-release warnings at min_ff were simulator errors: it read the SDF recovery limits with the wrong sign (f9f7149). A sweep of 17 reset release times gives the right digit and no X reads at every one. The simulator gave no report for a release about 295 ps after the edge, so the sweep does not check release timing (W-RSTSYNC).
- Synthesis and routed netlists: miter UNSAT with a SAT canary (equivalence_s2b_2026-10-29). RTL to synthesis: all 6,092 register-cut checks are proven, the last 18 of them by case splits (docs/VERIFICATION.md). The reset base case was last run on 2026-10-05, on the earlier synthesis netlist 027c3a48 (docs/evidence/rtl_netlist_equiv_2026-10-05).

## Model limits

The 9 STA corners are the tt, ss and ff cell libraries, each with min, nom and max extraction. The flow read one SRAM library at all 9 corners, the vendor's TT 1.8 V 25 C file (sha256 7cd70c91074a336d), and its tables stop at 0.04 ns of input slew. A rerun with SS and FF estimate libraries gives the same worst setup and hold. Setup out of the SRAM fails only when the TT clock-to-dout is multiplied by 6.5530 (sram_breakeven_waivers_s2b_2026-11-17). SRAM power is the library's fixed energy per clock: 26.6529 mW of the 48.6888 mW vectorless total is SRAM clock-pin energy.

## Read in this order

1. This page.
2. docs/RESULTS.md, the signoff checklist and every result, each with its evidence folder.
3. docs/VERIFY.md, a list of claims with the file and line behind each, and a block that checks them. The 10,000-image RTL run, DRC and XOR are not in that list.
4. docs/DECISIONS.md, the short decision table, then the decisions, retractions (REF) and limits (LIM) in full.
5. docs/WAIVERS.md, what is open or bounded, with the bound.

IDs such as DEC-20, LIM-03 and W-SLEW are explained in
docs/GLOSSARY.md.

The other pages are under docs/. Start with ARCHITECTURE, CONSTRAINTS, FLOORPLAN and HOST_INTERFACE. The working records are docs/journal and docs/evidence, and the earlier 19 ns layout is in docs/history.

## Numbers

| | Value | Source |
|---|---|---|
| Die | 2084.08 x 2058.56 um, 11 SRAM macros, 47,448 standard cells: 22,782 taps, 615 diodes and 24,051 logic, flop, buffer and clock cells. Standard cells cover 7.3 % of the core and 16.4 % of the core outside the macros. Areas in um2: die 4,290,200, core 4,033,540, macros 2,236,010, standard cells 295,468 <!-- derived: 24,051 = 47,448 - 22,782 - 615; to six digits 4,290,200 = 2084.08 x 2058.56, 4,033,540 = 2023.08 x 1993.76, 2,236,010 = 11 x 455.3 x 446.46 --> | final/metrics.json, [RESULTS.md](docs/RESULTS.md), [FLOORPLAN.md](docs/FLOORPLAN.md), [tap_reach_s2b_2026-11-19](docs/evidence/tap_reach_s2b_2026-11-19) |
| Synthesis | 17,316 cells, 200,353 um2 of standard cells, 2,753 flops (Yosys 0.46) <!-- derived: 2,753 = 2,751 + 2 --> | [TOOLS.md](docs/TOOLS.md), [synthesis_review_s2b_2026-11-18](docs/evidence/synthesis_review_s2b_2026-11-18) |
| Clock | 15.5 ns at 9 corners; worst setup reaches 0 at 14.7466 ns (max_ss, reg to reg). -40 C at 1.60 V is not claimed: setup closes at 16.6 ns there (DEC-21) | [corner_set_s2b_2026-11-20](docs/evidence/corner_set_s2b_2026-11-20), [period_sweep_s2b_2026-11-19](docs/evidence/period_sweep_s2b_2026-11-19) |
| Worst slack | setup +0.7534 ns (max_ss), hold +0.0643 ns (max_ff), TNS 0; hold is -0.0119 ns at max_ff with CRPR off | [sta_est_9corner_s2b_2026-10-30](docs/evidence/sta_est_9corner_s2b_2026-10-30), [derate_crpr_s2b_2026-11-18](docs/evidence/derate_crpr_s2b_2026-11-18) |
| Physical checks | route, KLayout flow-deck and Magic DRC, XOR 0; antenna 0 nets and 0 pins in OpenROAD check_antennas, 615 diode_2 in the DEF; KLayout sky130A.lydrc (back-end and off-grid rules) 79,522 items, all inside the SRAM macros; LVS 24,468 devices and 24,320 nets match | [drc_record_s2b_2026-11-20](docs/evidence/drc_record_s2b_2026-11-20), [lvs_transistor_s2b_2026-11-20](docs/evidence/lvs_transistor_s2b_2026-11-20), [sram_antenna_s2b_2026-11-19](docs/evidence/sram_antenna_s2b_2026-11-19) |
| IR drop | 3.99 mV static (1.99 mV VDD + 2.00 mV VSS), ff 1.95 V, 210 core-edge sources, SRAM power from the TT library | [ir_em_s2b_210_2026-11-28](docs/evidence/ir_em_s2b_210_2026-11-28) |
| Latency | 347,627 clocks, 5.3882 ms per image, 185.6 images per second <!-- derived: 185.6 = 1000 / 5.3882 --> | [activity_power_s2b_2026-11-18](docs/evidence/activity_power_s2b_2026-11-18) |
| Power | 41.159 mW average at nom_tt from the switching activity of image 0, 221.77 uJ per image; the SRAMs take 26.862 mW of it, a fixed energy per clock in the SRAM library | [activity_power_s2b_2026-11-18](docs/evidence/activity_power_s2b_2026-11-18), [lowpower_case_s2b_2026-11-22](docs/evidence/lowpower_case_s2b_2026-11-22) |
| Accuracy | 99.03 % on the 10,000 test images (INT8 model, same as FP32) | [accuracy_fp32_10k_2026-10-28](docs/evidence/accuracy_fp32_10k_2026-10-28) |
| Hold-fix cells | 2,810 | [hold_attribution_s2b_2026-11-20](docs/evidence/hold_attribution_s2b_2026-11-20) |

![s2b layout with the 11 SRAMs labelled](docs/figures/10_physical_verification/01_img_gds_labelled_s2b.png)

The SRAMs sit on the die edges with the logic in the middle and all 88 signal pins on the north edge.

## How it works

```
AXI4-Lite host --> axi_lite_slave --> image_buffer (1 SRAM) --> conv_engine <--> feature_buffer (8 SRAMs)
       |                                                          ^       |
       +-- weight words --> weight_buffer (2 SRAMs, 2 KB window) --+--> fc_layer <--+--> pooling
                                                                          |
                                                              argmax --> result register
```

The host writes the 784 pixels, starts the run and streams all 14,344 weight bytes as 3,586 32-bit words into a 2 KB window across two SRAM banks. Five MAC units do the convolutions and the fully connected layers. The register map and the legal host sequence are in docs/HOST_INTERFACE.md.

## Design decisions

- The weights started as a ROM in logic, and detailed routing never converged. Moving them into two SRAM banks cut routing demand by 79.1 % on the same die. Global-route overflow was 35,759 in a 5-iteration probe of the earlier nine-macro placement (grt_probe_fp_base_2026-09-25) and 0 with the banks (DEC-02).
- At 19 ns, narrower dies on a 3 x 4 macro grid failed hold by 0.0276 ns at 1,900 um and 0.053 ns at 1,750 um, with 40 and 39 SRAM output pins over max-cap; 1,650 um did not place. The ring of SRAMs on the die edges met setup and hold with nominal 40 um channels (34.98 to 43.14 um between the side SRAMs). A 10 um macro halo instead of 20 took max-cap from 38 pins to 0.
- I calibrated pre-route RC to extraction after 246 slew violations showed up only after routing. The tech LEF wire capacitance was low by a median 2.01x.
- The hold margin at global route is the lever on hold cells. In the 19 ns runs behind this choice, 0.1 ns gave 871 fewer hold cells than 0.2 ns (2,397 against 3,268), but hold failed at the ff corners after the antenna ECO; 0.15 is the setting of record.
- The post-route ECO on the 15.5 ns run ends with two antenna repair passes, which took the nets over the limit in OpenROAD check_antennas from 47 to 0. It keeps all 220 SRAM address pins under 0.077 ns of slew; the 0.04 ns SRAM table limit is still exceeded at the ss and tt corners (W-SLEW); the ECO is replayed by one script and checked by equivalence and LVS (eco_chain_s2b_2026-11-17).

## How it was checked

- 10,000-image RTL regression against the Python INT8 model, 10,000 of 10,000 equal (rtl_regression_10k_s2b_2026-11-24); layer-by-layer scoreboard on 500 images, 0 mismatches in any layer.
- SDF gate-level simulation of the routed netlist on images 0 to 499 at max_ss with SRAM setup and hold checks: 500 of 500 equal the INT8 model, 0 X reads, 0 timing violations (gls_sdf_500_max_ss_s2b_2026-12). The SRAM read delay in that SDF is the typical 0.394 ns, not the 0.760 ns scaled to SS; image 0 still matches at 3.55 ns and fails at 4.73 ns (gls_sram_read_delay_2026-12-21). An earlier set ran 50 images at max_ss and the same 50 at min_ff (gls_sdf_minff_50img_s2b_2026-11-24) without SRAM checks and without reset recovery or removal: 100 of 100 matches, 0 X reads, 0 timing violations; at a 12 ns clock that set-up reports 71,046 violations, so the check can fail. With those checks applied, a 40-run sample matches 40 of 40; its 4 reset-release warnings at min_ff are simulator errors (W-GLS-RST).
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
- Planted faults: a one-gate change makes equivalence SAT, a one-net change breaks LVS, and a planted met1 shape gives Magic DRC 24. KLayout DRC caught a planted met1 pair on an earlier layout (drc_canary_2026-10-01). There is no planted-fault run for XOR, antenna or static IR.
- Six retracted claims are kept with their corrections as REF-01 to REF-06 in docs/DECISIONS.md.

## Known limits

1. SRAM timing at the SS and FF corners is an estimate, the TT library scaled by 1.93 and 0.62. The tightest SRAM path is setup from dout at +1.8718 ns at max_ss; with the SS estimate arcs doubled it is still +1.0904 ns (LIM-01). Hold into the SRAM fails if the real hold requirement reaches +0.1054 ns (sram_breakeven_waivers_s2b_2026-11-17).
2. The cold corner ss_n40C_1v60 is outside the 9 and fails setup by 1.0869 ns at 15.5 ns. Operation at -40 C and 1.60 V is not claimed: setup closes at 16.6 ns, and hold is -0.2849 ns with the host latency of the SDC (DEC-21). That hold is on an input-to-register path (RESULTS.md, timing per corner) and does not change at 16.6 ns (cold_16p6_s2b_2026-12-20/README.md:4); with the host latency measured at the cold corner, input hold is +1.6529 ns and the worst hold is +0.8136 ns, register to register (cold_host_model_s2b_2026-11-20/README.md:8).
3. No crosstalk-aware timing. Doubling all coupling capacitance takes setup to -0.7838 ns and hold to -0.1283 ns at max_ss (si_coupling_s2b_2026-11-19/README.md:22). That hold path starts at the input s_araddr[0].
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
15. The gate-level simulator cannot check reset recovery and removal on this design. Release at the SET_B pins rests on the synchroniser structure (W-RSTSYNC); the deassert after it is timed at 9 corners (LIM-03).
16. In gate-level simulation the testbench sets one flop, _29394_ (base_r[0]), to a known value during reset. The flop powers up X and its input logic feeds back on itself, so the simulator cannot clear the X; without this, all 31 images tried read X (gls_sdf_50img_s2b_2026-11-23). A real flop starts at 0 or 1, and image 0 gives the right digit with either start value (gls_checks_rerun_s2b_2026-12).
17. The host must follow four rules (docs/HOST_INTERFACE.md). A start written while busy hangs the run, and only rst recovers it. Weight words must come after start; after an image, an early word stalls the bus until rst. There is no WSTRB input, so every write acts on all 32 bits. Pixel writes are not blocked during a run.
18. 472 of the 2,753 flops (17.1 %) hold array entries the RTL never declares. Four weight banks and act_bank are declared 0 to 8 and fc2_buf 0 to 9, and the netlists hold flops for 0 to 15 of each (ledger_checks_s2b_2026-12-01c). They take 3.2 % of the standard-cell area.

What I would do differently, and the next version, are in docs/REDESIGN.md. How each step compares with a commercial signoff flow is in docs/OPEN_SOURCE_LIMITS.md.

## Reproduce

```
bash scripts/env_check.sh            # tool and PDK versions must match the record
bash scripts/get_mnist.sh            # MNIST test set, sha256-checked
bash scripts/flow/quickstart.sh /tmp/qs   # lint, AXI proof, AXI test and one image on the RTL, under a minute
```

Rebuilding the layout of record takes hours and has two stages, the flow and then the post-route ECO (docs/REPRODUCE.md). In the checked rebuild the netlists, ODB, DEF and SDC are byte-identical, the GDS differs only in dates and Magic's cell-name prefix, and 288 of 289 metrics are equal (docs/evidence/rebuild_compare_s2b_2026-11-18). A rebuild inside the container image matched 284 of 289; the 5 that differ are LVS counts from an older Netgen (docs/evidence/rebuild_compare_s2b_2026-11-28). The earlier 19 ns layout is rebuilt from tag `signoff-19ns-2026-10-15` with `bash scripts/reproduce_19ns.sh WORKDIR`.
