# MNIST digit classifier ASIC in sky130

A small CNN accelerator for MNIST, built to practice block-level physical design from RTL to a signed-off layout. A host loads a 28x28 image and the weights over AXI4-Lite, the design runs two conv, two pooling and two fully connected layers in INT8, and the host reads back one digit. Open-source tools: OpenLane 2.3.10, sky130A, open_pdks 0fe599b2, OpenSTA, Magic 8.3.489, KLayout and Netgen.

## What it shows

The layout of record is p119_final_t1550_s2b, tag `signoff-15p5ns-s2b`. Layout, SDC and RTL logic have not changed since that tag.

- Closure: 15.5 ns (64.5 MHz) at the 9 PDK corners with 11 SRAM macros in a ring. Worst setup +0.7534 ns (max_ss), worst hold +0.0643 ns (max_ff), TNS 0; hold is -0.0119 ns with CRPR off. max_ss reaches zero setup at 14.7466 ns (DEC-20).
- Physical checks: route DRC, KLayout DRC (flow deck), Magic DRC, XOR and antenna each give 0. The flow deck leaves the SRAM areas out of some rules, and Magic reads the SRAMs as abstracts. LVS matches at transistor level, except the fill_1, fill_2 and tap cells, with the SRAMs, tie cells and diodes matched by pins.
- Function: the RTL gives the INT8 model's digit on 10,000 of 10,000 test images. The routed netlist with SDF delays gives it on 500 of 500 images at max_ss with SRAM checks. At min_ff, without SRAM checks, 499 of 500 match (gls_sdf_500_s2b_2026-12-04); the simulator crashes on image 180, which matches in interpreted mode.
- Equivalence: RTL to synthesis, 6,092 of 6,092 register-cut checks proven; synthesis to routed netlist, miter UNSAT. The rules the first proof assumes hold after reset (docs/evidence/reset_base_case_s2b_2026-12-25).
- Checks that can fail: a one-gate change makes equivalence SAT, a one-net change breaks LVS, a planted met1 shape gives Magic DRC 24, a 12 ns clock gives 71,046 timing violations, and 9 of 9 injected faults are caught. XOR, antenna and static IR have no planted-fault run.
- Floorplan: five trials at 19 ns, each with its measured result (docs/FLOORPLAN.md).
- Energy: 221.77 uJ per image, from the activity of image 0.
- Rebuild: a fresh clone gave byte-identical netlists, ODB, DEF and SDC, and 288 of 289 equal metrics (docs/evidence/rebuild_compare_s2b_2026-11-18).
- Record: 196 evidence folders have a hash manifest, VERIFY.md runs 25 checks, and FIGURES.md gives the sources of 67 figures.

DEC-25 in docs/DECISIONS.md records why this layout stays.

## Read next

1. docs/RESULTS.md, every result with its evidence folder.
2. docs/VERIFY.md, which checks the claims against their files, except the 10,000-image run, DRC and XOR.
3. docs/DECISIONS.md, the decisions, retractions (REF) and limits (LIM).
4. docs/WAIVERS.md, what is open or bounded.
5. docs/GLOSSARY.md, the IDs.
6. docs/flow/README.md, the flow stage by stage: what was done, what came up, how it was solved.

## Numbers

| | Value | Source |
|---|---|---|
| Standard cells | 47,448, of them 22,782 taps and 615 diodes; 16.4 % of the core outside the macros | final/metrics.json, [RESULTS.md](docs/RESULTS.md), [FLOORPLAN.md](docs/FLOORPLAN.md) |
| Synthesis | 17,316 cells, 200,353 um2 | [synthesis_review_s2b_2026-11-18](docs/evidence/synthesis_review_s2b_2026-11-18) |
| Latency | 347,627 clocks, 5.3882 ms per image | [activity_power_s2b_2026-11-18](docs/evidence/activity_power_s2b_2026-11-18) |
| Power | 41.159 mW at nom_tt; 26.862 mW is SRAM | [activity_power_s2b_2026-11-18](docs/evidence/activity_power_s2b_2026-11-18), [lowpower_case_s2b_2026-11-22](docs/evidence/lowpower_case_s2b_2026-11-22) |
| Accuracy | 99.03 % on 10,000 test images, INT8 and FP32 | [accuracy_fp32_10k_2026-10-28](docs/evidence/accuracy_fp32_10k_2026-10-28) |
| Hold-fix cells | 2,810 | [hold_attribution_s2b_2026-11-20](docs/evidence/hold_attribution_s2b_2026-11-20) |

![s2b layout with the 11 SRAMs labelled](docs/figures/10_physical_verification/01_img_gds_labelled_s2b.png)

All 88 signal pins are on the north edge.

## How it works

```
AXI4-Lite host --> axi_lite_slave --> image_buffer (1 SRAM) --> conv_engine <--> feature_buffer (8 SRAMs)
       |                                                          ^       |
       +-- weight words --> weight_buffer (2 SRAMs, 2 KB window) --+--> fc_layer <--+--> pooling
                                                                          |
                                                              argmax --> result register
```

The host writes 784 pixels, starts the run, then streams 14,344 weight bytes through a 2 KB window. Five MAC units do the arithmetic. docs/HOST_INTERFACE.md has the register map and host sequence.

## Design decisions

- The weights moved from a ROM in logic, which never finished routing, to two SRAM banks. Global-route overflow was 35,759 in a probe of the earlier placement and 0 with the banks (DEC-02). All weights in SRAM would need 24 macros, more than the whole core, so the design streams them.
- At 19 ns, narrower dies on a 3 x 4 macro grid failed hold and max-cap or did not place. A ring of SRAMs on the die edges, with a 10 um halo, met both.
- The post-route ECO takes antenna from 47 nets to 0 and is replayed by one script.

## Bugs found

- OpenLane's checkers skipped corners whose names did not match their pattern: a run with 24 hold violations passed (docs/upstream/openlane_checker_corner_wildcards.md). The max-cap and max-slew checkers still match no corner by default.
- The AXI slave dropped a write when AW and W came in different cycles. The layout of record has the fix; the 19 ns layout does not.
- The CI synthesis check first passed on GitHub on 2026-10-22 and has not run since the workflow changed on 2026-12-05.

docs/DECISIONS.md keeps six retracted claims, REF-01 to REF-06, with their corrections.

## Known limits

Highest risk first. docs/REDESIGN.md and docs/OPEN_SOURCE_LIMITS.md have the detail.

1. Hold against coupling. Hold closes at all 9 corners, with +0.1748 ns at max_ss. With all coupling capacitance doubled it is -0.1283 ns there, and setup -0.7838 ns (si_coupling_s2b_2026-11-19). This is a bracket, because OpenSTA has no crosstalk analysis. The layout is kept (DEC-25); the repair costs hold cells and a new layout, and is item 1 of the next revision.
2. Cold corner. At -40 C and 1.60 V, outside the 9 corners, operation is not claimed: setup is -1.0869 ns and closes at 16.6 ns, and hold is -0.2849 ns with the host latency of the SDC and +0.8136 ns with the latency measured on the cold tree. 15.5 ns stays because 16.6 ns would slow the block in every condition to cover one corner outside the signoff set. At that corner hold depends on the parent's clock, so a parent must give the block a clock that tracks it. The next revision adds this corner.
3. SRAM timing at SS and FF. The libraries are the TT one scaled by 1.93 and 0.62; with them worst setup and hold are unchanged, and setup out of the SRAM reaches zero at 6.5530 x the TT clock-to-dout. The flow's signoff STA used the TT library at all corners. Characterizing the macro would close it (LIM-01).
4. Supply droop. Static IR is 3.99 mV of a 30 mV share. A lumped estimate with no refill from the grid gives up to 72.28 mV on a clock edge, over the 60 mV share; a dynamic IR run would replace it (W-IR).
5. Inside the SRAMs. KLayout's sky130A.lydrc gives 79,522 items there, as does the vendor GDS alone, and LVS does not look inside (W-DRC-SRAM, W-LVS-SRAM).
6. Slew at the SRAM pins. All 220 address pins exceed the vendor's 0.04 ns table, worst 0.0689 ns (W-SLEW); 2 of 22 clock pins exceed the library's 0.5 ns, worst 0.5164 ns at max_ss (W-CLKSLEW).
7. Host rules. A start written while busy hangs the run until rst, weights must follow start, and every write acts on all 32 bits (docs/HOST_INTERFACE.md).
8. Parent chip. The block's timing library shows more slack than the flat layout, so a parent keeps up to 0.4241 ns of extra input hold margin (W-BLOCKLIB).
9. Supply of 1.40 V, not claimed: setup is -5.2999 ns at ss_100C_1v40 (sta_supply_1v40_s2b_2026-12-23).
10. Gate-level simulation. The SRAM read delay is the typical 0.394 ns, not the 0.760 ns scaled to SS; image 0 matches at 3.55 ns and fails at 4.73 ns. Reset recovery and removal are not checked, and its 4 reports at min_ff are simulator errors (W-GLS-RST); in STA the release meets setup and hold at 10 corners (reset_timing_10corners_s2b_2026-12-25). The testbench sets one flop during reset; without that, all 31 images tried read X.
11. Power. No clock gating. The SRAMs draw 26.862 mW whatever the chip select, a TT library figure.
12. Area. 472 of the 2,753 flops hold array entries the RTL never declares; the netlist gives the right digit on 500 of 500 images while those flops read X. Hold-fix cells take 9.5 % of the standard-cell area.
13. Synthesis had no clock-period target; timing was closed in placement, CTS and routing.
14. Scope. One clock, one supply, no CDC, and an assumed 0.10 ns of clock jitter. No pads, no metal fill (minimum density not checked), no DFT, no tape-out.

## Reproduce

```
bash scripts/env_check.sh            # tool and PDK versions must match the record
bash scripts/get_mnist.sh            # MNIST test set, sha256-checked
bash scripts/flow/quickstart.sh /tmp/qs   # lint, AXI proof, AXI test and one image on the RTL, under a minute
```

Rebuilding the layout takes hours (docs/REPRODUCE.md). The byte-identical rebuild used the host tools. One in the container image matched 284 of 289 metrics; the other 5 are LVS counts from its older Netgen. A new rebuild can differ from the record, because repeat runs of the power grid step wrote different DEFs (docs/evidence/rebuild_compare_s2b_2026-11-28).
