# MNIST digit classifier ASIC in sky130

A small CNN accelerator for MNIST, built to practise block-level physical design end to end. A host loads a 28x28 image and the weights over AXI4-Lite, the design runs two conv layers, two pooling layers and two fully connected layers in INT8, and the host reads back one digit.

I took it from RTL to a signed-off GDS with open-source tools only: OpenLane 2.3.10, sky130A, open_pdks 0fe599b2. The signed-off layout is tag `signoff-19ns-2026-10-15`: 19 ns clock, 11 SRAM macros, setup and hold met at all 9 corners, DRC and LVS clean.

One thing to know before the numbers. After signoff I found that the AXI slave could lose a write when the address and the data came in different cycles. The fix is in the RTL and passes its tests and the 500-image regression, but it has not been through place and route yet, so the layout numbers below are for the RTL before the fix.

## Numbers

| | Value | Source |
|---|---|---|
| Die | 2084.08 x 2058.56 um, 11 SRAM macros of 1 KB, 47,448 standard cells | final/metrics.json of p119_final_t1550_s2b |
| Clock | 15.5 ns (64.5 MHz) at all 9 corners; ss_n40C_1v60, outside that set, fails setup by 1.0869 ns | docs/evidence/corner_set_s2b_2026-11-20 |
| Worst slack | setup +0.7534 ns (max_ss), hold +0.0643 ns (max_ff), TNS 0 | docs/evidence/corner_set_s2b_2026-11-20 |
| Physical checks | route DRC, KLayout DRC, Magic DRC, XOR and antenna all 0; LVS matches | docs/evidence/drc_record_s2b_2026-11-20, docs/evidence/lvs_scope_s2b_2026-11-19 |
| IR drop | 1.79 mV worst static (VDD, edge-fed, ff 1.95 V), 1.99% of a 90 mV budget | docs/evidence/ir_em_s2b_2026-10-30 |
| Latency | 347,627 clocks, 5.3882 ms per image at 15.5 ns | docs/evidence/activity_power_s2b_2026-11-18 |
| Power | 41.159 mW average at nom_tt from switching activity, 221.77 uJ per image | docs/evidence/activity_power_s2b_2026-11-18 |
| Accuracy | 99.03% on the 10,000 test images (INT8 model); RTL gives the model's digit on the first 500, SDF gate level on 4 images at max_ss and min_ff | docs/evidence/accuracy_fp32_10k_2026-10-28, docs/evidence/rtl_regression_sharded_2026-11-20, docs/evidence/gls_sdf_s2b_2026-11-03 |
| Equivalence | synthesis netlist and routed netlist proven equivalent; RTL to synthesis 6,074 of 6,092 checks proven, 18 timed out, none failed | docs/evidence/equivalence_s2b_2026-10-29 |

![Layout](docs/figures/img_gds_labelled.png)

The SRAMs sit in a 3 x 4 grid; the logic is in the strip on the west side.

## How it works

```
AXI4-Lite host --> axi_lite_slave --> image_buffer (1 SRAM) --> conv_engine <--> feature_buffer (8 SRAMs)
       |                                                          ^       |
       +-- weight words --> weight_buffer (2 SRAMs, 2 KB window) --+--> fc_layer <--+--> pooling
                                                                          |
                                                              argmax --> result register
```

The host writes the 784 pixels, starts the run and streams all 14,344 weight bytes as 3,586 32-bit words into a 2 KB window across two SRAM banks. Five MAC units do the convolutions and the fully connected layers. The digit ends up in a 4-bit status register.

## Decisions that shaped it

- The weights started as a ROM in logic, and detailed routing never converged. Changing placement density moved global-route overflow by 9.4% at best. Moving the weights into two SRAM banks cut routing demand by 79.1% on the same die, and overflow went from 35,759 to 0 (D-030, DEC-02).
- I moved the SRAMs from a ring at the die edge to a grid. Routed length on the macro nets dropped 31.1%, from 88,777 to 61,149 um (docs/evidence/macro_19ns_2026-10-09).
- I calibrated pre-route RC to extraction after 246 slew violations showed up only after routing. The tech LEF wire capacitance was low by a median 2.01x (D-032).
- I cut the hold margin at global route from 0.8 ns to 0.2 ns. At 0.8 ns the flow inserted 8,543 hold buffers (D-037). 3,195 hold cells remain, which is still too many (see limits).
- 19 ns is where the post-route ECO closed; 18 ns also passes. The input paths are the limit there; register to register alone would allow about 15.4 to 15.9 ns.

## Problems I found on the way

- Global routing ran optimistic until run 9. GRT_ADJUSTMENT was 0.05, and raising it to 0.3 changed nothing on the metal layers, because the PDK's per-layer adjustments override it. Setting the layer adjustments directly fixed it.
- OpenLane's checkers skipped corners whose names did not match their pattern, so violations at those corners were never reported. forensics/checker_audit.py now checks every corner.
- Magic's GDS put the die boundary at 4,400 um, twice the real 2,200 um, because of a unit mismatch between the flow and Magic. Magic is pinned to 8.3.489 (D-050, D-062).
- test_pool failed 3 of its 5 tests after the requantizer was pipelined. Its monitor filed writes by FSM state and lost the last two writes of each conv layer, which land after the state changes. The RTL was right; I fixed the monitor.
- The AXI slave dropped a write when AW and W came in different cycles, and a new read could overwrite a pending one. Four new tests showed both on the old RTL. The fix adds 38 flops, 0.58% of the area.
- The CI synthesis check had never passed on GitHub: GitHub's Node runtime cannot start inside the OpenLane image. Checkout now runs on the host and the tools run in the image.

## Known limits

- The signed-off layout has the old AXI slave. The fixed RTL synthesizes to 2,753 flops and passes all tests; it needs a new place and route.
- SRAM timing at the slow and fast corners comes from scaled estimates of the TT Liberty, not from characterization.
- All 220 SRAM address pins exceed the vendor's 0.04 ns slew table (worst 0.0739 ns). The tables are flat across slew, so this is waived with a bound in docs/WAIVERS.md.
- The input delay is a fixed 6.0 ns with no clock latency modelled. That puts hold cells on every input and makes the inputs the limit on the clock period.
- Standard cells use 12.8% of the core. The die is sized by the 11 macros and is bigger than it needs to be.
- The clock pin sits at the die corner, which gives long clock routes to the far SRAMs.
- 3,195 hold cells, 13.0% of the placed logic cells, come from stacked margins.
- No scan or other DFT, no clock gating, no SI analysis and no metal fill.

## What I'm doing next

Re-floorplan on a smaller die, move the clock pin, model the input latency, sweep the hold margin, then sign off again with the AXI fix in.

## Reproduce

```
scripts/run_flow.sh my_synth --to Yosys.Synthesis      # synthesis only, as CI runs it
python3 scripts/ci/check_synth.py pnr/openlane/runs/my_synth
make -C tb/test_top                                    # 50 MNIST images on the RTL
```

The signed-off layout is rebuilt from its tag: `git checkout signoff-19ns-2026-10-15`, then `bash scripts/reproduce_19ns.sh WORKDIR`. Details in docs/REPRODUCE.md.

## Open-source tools and their commercial counterparts

| Stage | This flow | Commercial tool |
|---|---|---|
| Synthesis | Yosys | Genus, Design Compiler |
| Floorplan, placement, CTS, routing | OpenROAD | Innovus, ICC2 |
| Static timing | OpenSTA | Tempus, PrimeTime |
| Physical verification | Magic, KLayout, Netgen | Calibre |
| Power grid and IR drop | PDNSim | Voltus, RedHawk |
| Equivalence | EQY | Conformal, Formality |
| Simulation | Verilator with cocotb | Xcelium, VCS |

## Where to look

- docs/ARCHITECTURE.md: the network, the blocks, the buffers, the register map and bring-up
- docs/RESULTS.md: every signoff number with its evidence folder
- docs/PROBLEMS_SOLVED.md: one row per problem found, what it was and how it was closed
- docs/IMPLEMENTATION.md: the flow and every setting chosen, with the reason
- docs/FLOORPLAN.md: die, macro placement, pins and power grid
- docs/CONSTRAINTS.md: every SDC line and why
- docs/VERIFICATION.md: the testbenches, what each asserts, and gate-level simulation
- docs/MODEL.md: training, quantization and the golden model
- docs/DECISIONS.md: decisions and the options I rejected
- docs/WAIVERS.md: every waiver with its bound
- docs/DEBUG_JOURNAL.md: problems, wrong first guesses and fixes, dated
- docs/REPRODUCE.md: tool versions and full rebuild
- docs/evidence/README.md: index of all evidence
