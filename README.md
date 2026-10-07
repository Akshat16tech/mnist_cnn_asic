# MNIST CNN inference ASIC, sky130, RTL to GDS with open-source tools

An INT8 convolutional network that classifies MNIST digits, taken from RTL through placement, routing and signoff with OpenLane 2.3.10 on sky130A (open_pdks 0fe599b2). Every number below comes from a tracked file; the path is given next to it.

## Quality of results

The full table, one row per run, is `docs/qor.csv`, generated from `forensics/ledger.csv` by `scripts/qor_table.py`. The rows that matter:

| Run | What changed | Result | Source |
|---|---|---|---|
| fp_base_707e3eb | 9 SRAM macros, weights as a ROM in logic, density 62 | Global route failed: 35,759 overflow after 5 iterations | docs/evidence/grt_probe_fp_base_2026-09-25/ |
| p3_die2200_rsz_8e8feb4 | 11 SRAM macros (weights in SRAM), die 2,200 ring, density 40 | Global route overflow 0, total utilization 55.1% | docs/evidence/floorplan_2026-09-26/decision_die2200.md |
| drt_a068e00 | Winning floorplan, synthesis through detailed routing in one run | 0 routing violations at iteration 5, 21.8 min <!-- derived: 21.8 = runtime.txt 00:21:49.780 --> | docs/evidence/detailed_route_drt_a068e00/summary.txt |
| so_ef854d9_eco2 | Run 10 (full OCV derate, repair at 4 corners) plus two post-route antenna and slew ECOs | Signoff: route DRC 0, KLayout DRC 0, hybrid Magic DRC 0, LVS 0, XOR 0, antenna 0 nets; worst setup +1.446 ns (max_ss), worst hold +0.089 ns (max_ff), 9 corners | docs/evidence/signoff_run10_eco_2026-09-30/README.txt; docs/evidence/signoff_checks_eco2_2026-09-30/packB/paths_summary.txt |

Clock: 30 ns, timed at all 9 PDK corners (ss, tt, ff at min, nom, max RC). The smallest passing period is 28.55 ns at max_ss (docs/evidence/clock_period_eco2_2026-09-30/min_period_table.txt). The SRAM is timed with TT data at every corner (LIM-01).

Power grid: worst static IR drop 0.773 mV against a 90 mV budget (5% of 1.8 V); worst wire EM usage 2.57%, vias at most 15.85% assuming a single cut (docs/evidence/ir_em_eco2_2026-09-30/README.txt). Metal density: 6 of 6 layers pass (docs/evidence/density_eco2_2026-09-30/density_table.txt).

## Function

- Python INT8 model on 10,000 test images: 9,903 correct, 99.03% (docs/evidence/accuracy_int8_10k_2026-09-24/summary.txt).
- RTL on the first 500 images at commit d4b43f6: 497/500, all 7 testbench tests passing (docs/evidence/weights_sram_exit_2026-09-26/src/regression_500_d4b43f6.log).
- Gate-level simulation of the signoff netlist: a 48-image subset (including the golden-model misses 340, 449 and 460) matches the RTL in unit-delay simulation; with SDF delays at max_ss and min_ff, images 0, 340, 449 and 460 match with 0 X reads and 0 timing-check violations (D-056). The full 500-image gate-level run is planned on the final netlist.

## Block diagram (data path, simplified)
AXI4-Lite host --> axi_lite_slave --> image_buffer (1 SRAM) --> conv_engine <--> feature_buffer (8 SRAMs)
| ^ |
+-- weight words --> weight_buffer (2 SRAMs, 2 KB window) ---+--> fc_layer <----+--> pooling
|
argmax --> result register

Weights (14,344 bytes: 1,224 conv plus 13,120 fc) <!-- derived: 14,344 = 1,224 + 13,120 --> no longer sit in logic. The host streams them over AXI into a 2 KB window of two SRAM banks: conv weights are read by address, 676 times each for conv1 and 121 times each for conv2, and fc weights stream once each in address order (docs/evidence/weight_reads_2026-09-25/summary.txt).

## What was decided and why

- Weights moved from a ROM in logic into SRAM (DEC-02). The ROM logic was the reason routing failed: density changed global-route overflow by 9.4% at best, while removing the ROM cut routing demand by 79.1% on the same die and overflow went to 0 (docs/DEBUG_JOURNAL.md, D-030).
- Die 2,200 x 2,200 um, ring layout, density 40, chosen over two 2,100 um layouts that broke the power grid (docs/evidence/floorplan_2026-09-26/decision_die2200.md).
- Every decision, with its evidence and the options rejected, is in docs/DECISIONS.md.
- Every problem met on the way, with its root cause, fix and evidence: docs/PROBLEMS_SOLVED.md.

## Limitations

Stated in full in docs/DECISIONS.md:

- LIM-01: the SRAM ships one TT Liberty file, so every corner times the macro with TT data. A sweep bounds the risk: setup fails only if the SRAM clock-to-output delay reaches 16.48x TT at max_ss, and hold into the SRAM only if its hold requirement grows by 0.186 ns. SS and FF models for the macro are not characterized yet. Estimate check (2026-10-06): with SS and FF estimate copies of the TT SRAM Liberty (delays x1.93 and x0.62 from sky130_fd_sc_hd ratios; not characterized) setup from the SRAM is +6.060 ns at max_ss_100C_1v60 (fails only at 16.47 x the TT delay) and the worst hold into the SRAM +0.165 ns at min_ff_n40C_1v95; signoff slacks still use TT (D-059; docs/evidence/sram_corner_est_sta_2026-10-06). Half-cycle read (2026-10-06, D-065): on the adopted floorplan the SRAM read keeps +0.955 ns at a 19 ns period with the SS estimate (floor 17.09 ns) and +1.368 ns with TT data (floor 16.264 ns) at max_ss_100C_1v60; no deliberate SRAM clock skew is needed at 19 ns (docs/evidence/sram_halfcycle_read_2026-10-06). New RTL (2026-10-07, 2.6 checkpoint at 30 ns): the half-cycle read keeps +9.164 ns at max_ss_100C_1v60 with TT data, period floor 11.672 ns; it is now a register right after the SRAM (act_rd_data_w), so the 17.1 ns revisit trigger of D-065 no longer applies (docs/evidence/macro_halfcycle_2p6_2026-10-07).
- LIM-02: the router does not check some enclosure rules.
- LIM-03: reset tree skew is bounded by inspection, not by constraint.
- LIM-04: global routing was configured optimistically until run 9 (GRT_ADJUSTMENT 0.05 to 0.3); resolved.
- LIM-05: RTL-to-netlist equivalence by EQY alone was partial; the signed-off synthesis netlist 027c3a48 is proved equivalent to the RTL by a register cut for every input from every state reachable after reset, under stated assumptions (D-057; docs/evidence/rtl_netlist_equiv_2026-10-05), and the post-route netlist ee64e1bf is equivalent to 027c3a48 (D-054). Yosys memory_map and the arithmetic passes are trusted, not proven.
- LIM-08: antenna violations are fixed by repair, not by heuristic diodes.
- LIM-09: equivalence is not checked inside the flow.
- LIM-10: linter warnings do not stop the flow (all 442 are on OpenLane's SRAM stubs).
- No signal-integrity-aware STA. Electromigration is checked on the power grid only, not on signal nets.

## Reproduce

Tools: OpenLane 2.3.10, open_pdks 0fe599b2, formal tools from `scripts/install_formal_tools.sh`. Every flow run goes through `scripts/run_flow.sh RUN_TAG`, which refuses an existing run directory.

## Open-source flow and the industry equivalent

| Stage | This flow | Industry tool |
|---|---|---|
| Synthesis | Yosys | Genus, Design Compiler |
| Floorplan, placement, CTS, routing | OpenROAD | Innovus, ICC2 |
| Static timing | OpenSTA | Tempus, PrimeTime |
| Physical verification | Magic, KLayout, Netgen | Calibre |
| Power grid and IR drop | PDNSim | Voltus, RedHawk |
| Equivalence | EQY | Conformal, Formality |
| Simulation | Verilator with cocotb | Xcelium, VCS |
