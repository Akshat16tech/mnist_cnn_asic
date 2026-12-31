# MNIST digit classifier ASIC in sky130

A CNN accelerator for MNIST, built to practice block-level physical design from RTL to signed-off layout. It runs two conv, two pooling and two fully connected INT8 layers on a 28x28 image and returns one digit. Tools: OpenLane 2.3.10, sky130A, open_pdks 0fe599b2, OpenSTA, Magic 8.3.489, KLayout and Netgen.

## What it shows

The layout of record is p119_final_t1550_s2b, git tag `signoff-15p5ns-s2b`; s2b is the sixth ECO round. Layout, SDC and RTL logic have not changed since that tag ([release record](docs/RESULTS.md#release-record)).

- Closure: 15.5 ns (64.5 MHz) at the 9 PDK corners with 11 SRAM macros in a ring. Worst setup +0.7534 ns (max_ss), worst hold +0.0643 ns (max_ff), TNS 0, with a 5 % derate and CRPR; hold is -0.0119 ns with CRPR off and reaches zero first, at a 7.6 % derate. max_ss reaches zero setup at 14.7466 ns; seven flow runs near 15.5 ns gave +0.5531 to +0.9221 ns before the ECO. metrics.json counts 220 max-slew violations: the SRAM address pins against the vendor's 0.04 ns table, worst 0.0689 ns (limit 6) ([timing](docs/flow/08_timing.md), [derate_crpr_s2b_2026-11-18](docs/evidence/derate_crpr_s2b_2026-11-18), [RESULTS.md](docs/RESULTS.md)).
- [Physical checks](docs/flow/10_physical_verification.md): route DRC, KLayout DRC (flow deck), Magic DRC, XOR and antenna each give 0. The flow deck leaves the SRAM areas out of some rules, and Magic reads the SRAMs as abstracts. LVS matches 24,468 devices and 24,320 nets at transistor level, except the fill and tap cells, with the SRAMs, tie cells and diodes matched by pins.
- [Function](docs/flow/11_gate_level_sim.md): the RTL gives the INT8 model's digit on 10,000 of 10,000 test images. The routed netlist with SDF delays gives it on 500 of 500 images at max_ss with SRAM checks. At min_ff, without SRAM checks, 500 of 500 match, image 180 in interpreted mode; the compiled simulator crashes on it.
- Equivalence: RTL to synthesis, 6,092 of 6,092 register-cut checks proven; synthesis to routed netlist, miter UNSAT. The first proof assumes some register values; a separate check shows they are true from reset ([reset_base_case_s2b_2026-12-25](docs/evidence/reset_base_case_s2b_2026-12-25)).
- Checks that can fail: a one-gate change makes equivalence SAT, five planted faults break LVS, a planted met2 gap in a test GDS fails KLayout DRC, a planted met1 shape gives Magic DRC 24, a 12 ns clock gives 71,046 timing violations, and 9 of 9 injected faults are caught. XOR, static IR, the AXI read hold assertion and OpenROAD's antenna check, which signoff uses, have no planted-fault run; Magic's antenna rule fires on a 1,000 um met1 test wire ([VERIFICATION.md](docs/VERIFICATION.md), [physical checks](docs/flow/10_physical_verification.md), [simulation](docs/flow/11_gate_level_sim.md)).
- [Floorplan](docs/flow/03_floorplan.md): at 19 ns a 3x4 macro grid met timing on a 2,200 um die; at 1,900 and 1,750 um hold failed with 40 and 39 pins over max cap, and 1,650 um did not place. A ring met both, with channels of 34.98 to 43.14 um and a 10 um halo.
- [Energy](docs/flow/12_power_analysis.md): 221.77 uJ per image, from image 0's activity.
- Static [IR drop](docs/flow/09_power_ir.md): 3.99 mV, 1.99 VDD plus 2.00 VSS, at ff 1.95 V and 52.68 mW without simulated activity; 13.3 % of a 30 mV static share of an assumed 90 mV budget.
- [Rebuild](docs/evidence/rebuild_compare_s2b_2026-11-18): a fresh clone gave byte-equal netlists, ODB, DEF and SDC, and 288 of 289 equal metrics.
- Record: 244 evidence folders have a hash manifest, VERIFY.md runs 28 checks, and FIGURES.md gives the sources of 71 figures.



## Read next

1. [RESULTS.md](docs/RESULTS.md), every result with its evidence.
2. [VERIFY.md](docs/VERIFY.md), checks claims against their files, except the 10,000-image run, DRC and XOR.
3. [DECISIONS.md](docs/DECISIONS.md), retractions and limits.
4. [WAIVERS.md](docs/WAIVERS.md), open or bounded items.
5. [docs/README.md](docs/README.md), every page.
6. [Flow by stage](docs/flow/README.md).
7. [PROBLEMS_SOLVED.md](docs/journal/PROBLEMS_SOLVED.md).
8. [REVISION_2_PLAN.md](docs/REVISION_2_PLAN.md).
9. [GDSII package](docs/gdsii_package), one page per flow stage with the failed and passed attempts, tool views, figures and 3D layer views.

## Numbers

| | Value | Source |
|---|---|---|
| Standard cells | 47,448, with 22,782 taps and 615 diodes; 16.4 % of the core outside the macros | final/metrics.json, [RESULTS.md](docs/RESULTS.md), [FLOORPLAN.md](docs/FLOORPLAN.md) |
| Synthesis | 17,316 cells, 200,353 um2 | [synthesis_review_s2b_2026-11-18](docs/evidence/synthesis_review_s2b_2026-11-18) |
| Latency | 347,627 clocks, 5.3882 ms per image | [activity_power_s2b_2026-11-18](docs/evidence/activity_power_s2b_2026-11-18) |
| Power | 41.159 mW at nom_tt with simulated activity, image 0; 26.862 mW is SRAM; 48.6888 mW vectorless | [activity_power_s2b_2026-11-18](docs/evidence/activity_power_s2b_2026-11-18), [lowpower_case_s2b_2026-11-22](docs/evidence/lowpower_case_s2b_2026-11-22) |
| Accuracy | 99.03 % on 10,000 test images, INT8 and FP32; training epoch picked on them ([LIM-25](docs/WAIVERS.md)); INT8 98.70 % on 50,000 unused QMNIST images | [accuracy_fp32_10k_2026-10-28](docs/evidence/accuracy_fp32_10k_2026-10-28), [accuracy_qmnist_2026-12-28](docs/evidence/accuracy_qmnist_2026-12-28) |
| Hold-fix cells | 2,810 | [hold_attribution_s2b_2026-11-20](docs/evidence/hold_attribution_s2b_2026-11-20) |

![s2b layout with the 11 SRAMs labelled](docs/figures/10_physical_verification/01_img_gds_labelled_s2b.png)



## How it works

```
AXI4-Lite host --> axi_lite_slave --> image_buffer (1 SRAM) --> conv_engine <--> feature_buffer (8 SRAMs)
       |                                                          ^       |
       +-- weight words --> weight_buffer (2 SRAMs, 2 KB window) --+--> fc_layer <--+--> pooling
                                                                          |
                                                              argmax --> result register
```

The host writes 784 pixels, starts the run, then streams 14,344 weight bytes through a 2 KB window. Five MAC units do the arithmetic. Registers and sequence: [HOST_INTERFACE.md](docs/HOST_INTERFACE.md).

## Design decisions

- Weights moved from a ROM in logic, which never finished routing, to two SRAM banks. Global-route overflow went from 35,759 in an earlier placement probe to 0. All weights in SRAM would need 24 macros, 4.879 mm2 against a core of 4.034 mm2, so the design streams them ([RESULTS.md](docs/RESULTS.md), [DECISIONS.md](docs/DECISIONS.md)).
- Antenna nets: 32 after the flow, 0 after the ECO ([timing](docs/flow/08_timing.md)).

## Problems found and fixed

- OpenLane's checkers skipped corners outside their name pattern: a run with 24 hold violations passed ([upstream note](docs/upstream/openlane_checker_corner_wildcards.md)). The max-cap and max-slew checkers still match no corner by default.
- The AXI slave dropped a write when AW and W came in different cycles. s2b has the fix; the 19 ns layout does not.
- Magic from 8.3.606 on drew the GDS boundary at twice the die; pinned to 8.3.489 ([PROBLEMS_SOLVED.md](docs/journal/PROBLEMS_SOLVED.md)).
- Gate-level simulation ignored the SRAM read delay until model fix 483523b ([gls_sram_read_delay_2026-12-21](docs/evidence/gls_sram_read_delay_2026-12-21), [simulation](docs/flow/11_gate_level_sim.md)).
- Macros on the perimeter took global-route overflow from 301,158 to 0 (D-027, D-030, [PROBLEMS_SOLVED.md](docs/journal/PROBLEMS_SOLVED.md)).

[DECISIONS.md](docs/DECISIONS.md) keeps six retracted claims, corrected.

## Known limits

Highest risk first. [REDESIGN.md](docs/REDESIGN.md) has detail, [WAIVERS.md](docs/WAIVERS.md) status and tool limits.

1. [Timing against coupling](docs/flow/08_timing.md): OpenSTA has no crosstalk analysis, so all coupling capacitance was doubled at max_ss as a bound. Setup is -0.7838 ns on the requantizer multiply, reg to reg; that case needs about 16.3 ns. Hold is -0.1283 ns at the s_araddr inputs with the SDC's fixed host latency, and +0.8080 ns with the host clock measured on the same tree. Item 1 of the next revision.
2. [Cold corner](docs/flow/08_timing.md): at -40 C and 1.60 V, outside the 9 corners, operation is not claimed: setup is -1.0869 ns and closes at 16.6 ns, and hold is -0.2849 ns with the host clock of the SDC and +0.8136 ns with one that tracks the block, which a parent must supply; 15.5 ns stays because 16.6 ns would slow every other condition; the next revision adds this corner.
3. SRAM timing at SS and FF ([timing](docs/flow/08_timing.md), [clock tree](docs/flow/06_clock_tree.md)): signoff used the TT library at all corners; scaled by 1.93 and 0.62 it gives the same worst slacks, and setup out of the SRAM reaches zero at 6.5530 times the TT delay; characterizing the macro would replace the estimate.
4. [Supply droop](docs/flow/09_power_ir.md): a lumped estimate with no refill from the grid gives up to 72.28 mV on a clock edge, over the 60 mV share; a dynamic IR run would replace it.
5. [Inside the SRAMs](docs/flow/10_physical_verification.md): the full KLayout deck gives 79,522 items, as does the vendor GDS alone, and LVS does not look inside.
6. [Slew at the SRAM pins](docs/flow/08_timing.md): all 220 address pins exceed the vendor's 0.04 ns table, worst 0.0689 ns, and 2 of 22 clock pins the library's 0.5 ns, worst 0.5164 ns at max_ss.
7. [Host rules](docs/HOST_INTERFACE.md): a start while busy hangs the run until reset. A start within 4 clocks after busy falls is lost. Weights must follow start; after an image, an early word stalls the bus until reset. Writes set all 32 bits. Pixel writes are accepted during a run. Guards: item 7 of the next revision.
8. [Parent chip](docs/flow/08_timing.md): the block's timing library overstates input hold by up to 0.4241 ns, margin the parent keeps; output hold at max_ff is -0.1144 ns if the host clock carries 0.25 ns of hold uncertainty, +0.1356 ns without it.
9. [Supply of 1.40 V](docs/flow/08_timing.md), not claimed: setup is -5.2999 ns at ss_100C_1v40.
10. [Gate-level simulation](docs/flow/11_gate_level_sim.md): the SRAM read delay is the typical 0.394 ns, not the 0.760 ns scaled to SS; image 0 matches at 3.55 ns and fails at 4.73 ns. Reset recovery and removal are not checked, and the 4 reports at min_ff are simulator errors; STA covers the release. The testbench sets one flop during reset; without that, all 31 images tried read X.
11. [Power](docs/flow/12_power_analysis.md): no clock gating; the SRAMs draw 26.862 of 48.6888 mW at nom_tt whatever the chip select, a TT library figure at every corner.
12. Area ([synthesis](docs/flow/02_synthesis.md), [placement](docs/flow/05_placement.md)): 472 of the 2,753 flops hold array entries the RTL never declares, and 500 of 500 digits are right while they read X; hold cells take 9.5 % of the standard-cell area.
13. [Synthesis](docs/flow/02_synthesis.md) had no clock-period target: WNS before placement was -22.6414 ns at nom_ss; PnR closed it.
14. [Variation](docs/CONSTRAINTS.md): a flat 5 % derate, because the PDK has no variation tables; at 10 %, setup is -0.1066 ns at max_ss and hold -0.0593 ns at max_ff.
15. [Clock pin](docs/flow/06_clock_tree.md): it sits in the corner, so the root net is 2,006.6 um long, and the SRAM clock pins do not meet their 0.35 ns slew target.
16. [Scope](docs/CONSTRAINTS.md): one clock, one supply, no CDC, a 6.0 ns input delay and an assumed 0.10 ns of clock jitter; no pads, no metal fill (minimum density not checked), no DFT, no tape-out.

## Reproduce

```
bash scripts/env_check.sh            # tool and PDK versions
bash scripts/get_mnist.sh            # MNIST test set, sha256-checked
bash scripts/flow/quickstart.sh /tmp/qs   # lint, AXI proof and test, one RTL image, under a minute
```

Rebuilding the layout takes hours ([REPRODUCE.md](docs/REPRODUCE.md)); `scripts/reproduce_19ns.sh` rebuilds the 19 ns layout. The rebuild above used host tools; the container image matched 284 of 289 metrics; the other 5 are LVS counts from its older Netgen. A new rebuild can differ, because repeat runs of the power grid step wrote at least 10 different files unless the Python hash seed is fixed ([rebuild_compare_s2b_2026-11-28](docs/evidence/rebuild_compare_s2b_2026-11-28)).

On GitHub, the formal, synthesis-check and unit-tests workflows passed on 2026-12-31 at commit be06c46.
