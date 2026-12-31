# RTL verification, passed: layout of record p119_final_t1550_s2b

Run:      p119_final_t1550 (front end and PnR) and p119_final_t1550_s2b (signoff), 15.5 ns
GDS:      final/gds/mnist_cnn_top.gds, sha256 1fcb24d6a591cd39 (checked in the release archive 311ceaeb)
Netlist:  23871c2910780f15

## Result of record (docs/RESULTS.md at a1b6486)

### Function

| Model | Images | Correct vs label | Digit equals INT8 golden |
|---|---|---|---|
| INT8 golden model (accuracy_fp32_10k_2026-10-28) | 10,000 | 9,903 (99.03 %, [training epoch picked on the test set]) | reference |
| RTL of record, Verilator and cocotb (rtl_regression_sharded_2026-11-20) | 500 | 497 | 500 of 500 |
| RTL of record, images 500 to 9,999 (rtl_regression_10k_s2b_2026-11-24) | 9,500 | 9,406 | 9,500 of 9,500 |
| RTL of record, both runs together | 10,000 | 9,903 (99.03 %, [training epoch picked on the test set]) | 10,000 of 10,000 |
| RTL of record, layer scoreboard on every feature-buffer write, FC1, FC2 (scoreboard_500_s2b_2026-11-23) | 500 | - | 500 of 500, 0 mismatches in any layer |
| s2b final netlist, SDF at max_ss (gls_sdf_50img_s2b_2026-11-23) | 50 (1 to 50) | - | 50 of 50, 0 X reads, 0 violations of the standard-cell checks; SRAM checks, reset checks and the SRAM read delay of the SDF not applied |
| s2b final netlist, SDF at min_ff (gls_sdf_minff_50img_s2b_2026-11-24) | 50 (1 to 50) | - | 50 of 50, 0 X reads, 0 violations of the standard-cell checks; SRAM checks, reset checks and the SRAM read delay of the SDF not applied |
| s2b final netlist, SDF at max_ss and min_ff (gls_sdf_s2b_2026-11-03) | 4 (0, 340, 449, 460) | - | 4 of 4 at both corners, 0 X reads, 0 violations of the standard-cell checks; SRAM checks, reset checks and the SRAM read delay of the SDF not applied |
| s2b final netlist, SDF at min_ff (gls_sdf_500_s2b_2026-12-04, gls_sdf_img180_interp_s2b_2026-12-21) | 500 (0 to 499) | 497 | 500 of 500, image 180 in interpreted mode, 0 X reads, 0 violations of the standard-cell checks; SRAM checks, reset checks and the SRAM read delay of the SDF not applied |
| s2b final netlist, SDF with SRAM and reset checks applied (gls_sdf_sram_sample_s2b_2026-12-05) | 20 (0, 1, 2, 40, 78, 117, 155, 180, 193, 231, 270, 308, 340, 346, 384, 423, 449, 460, 461, 499) | - | 40 of 40 across max_ss and min_ff, 0 X reads, 0 violations of the SRAM checks; max_ss 0 reports from the standard-cell and reset checks; min_ff 4 reports per run on the reset synchroniser, all simulator errors (W-GLS-RST); the SRAM read delay of the SDF not applied |
| s2b final netlist, SDF at max_ss with SRAM checks and SRAM read delay applied (gls_sdf_500_max_ss_s2b_2026-12) | 500 (0 to 499) | 497 | 500 of 500, 0 X reads, 0 violations of the standard-cell checks and of the SRAM setup and hold checks |
| s2b final netlist, SDF at min_ff with SRAM checks and SRAM read delay applied (gls_sdf_minff_delay_s2b_2026-12-27) | 4 (0, 340, 449, 460) | 1 | 4 of 4, 0 X reads, 0 violations of the standard-cell checks and of the SRAM setup and hold checks |

The three label misses (340, 449, 460) are errors of the INT8 model, so 497 of the 500 equal the label. A 12 ns clock gives 71,046 violations of the standard-cell checks (gls_sdf_s2b_2026-11-03). Two SRAM setup limits raised to 15 ns give 13,894, all on SRAM checks (gls_sdf_checks_s2b_2026-12-04).

### Bugs found

- Global routing ran optimistic until run 9. GRT_ADJUSTMENT was 0.05, and raising it to 0.3 changed nothing on the metal layers, because the PDK's per-layer adjustments override it. Setting GRT_LAYER_ADJUSTMENTS to 0.3 on met1 to met5 is what reaches the metal layers ([global routing configured optimistically]).
- OpenLane's checkers skipped corners whose names did not match their pattern, so violations at those corners were never reported: runs with 24 and 21 hold violations passed while runs with 3 failed (docs/upstream/openlane_checker_corner_wildcards.md). scripts/checks/checker_audit.py now checks every corner. The max-cap and max-slew checkers still match no corner with their default setting.
- Magic's GDS put the die boundary at twice the real size because from 8.3.606 Magic reads the FIXED_BBOX property in lambda and the flow's scripts double it. Magic is pinned to 8.3.489.
- test_pool failed 3 of its 5 tests after the requantizer was pipelined. Its monitor filed writes by FSM state and lost the last two writes of each conv layer, which land after the state changes. The RTL was right; I fixed the monitor.
- The AXI slave dropped a write when AW and W came in different cycles, and a new read could overwrite a pending one. The fix adds 38 flops and is in the layout of record; the protocol monitor passes on it and fails on the old slave.
- The CI synthesis check had never passed on GitHub: GitHub's Node runtime cannot start inside the OpenLane image. The workflow now checks out on the host and runs the tools in the image. The debug journal records run 39658578253 as passed on GitHub on 2026-10-22. The workflow changed on 2026-12-05 (dce0c19) and has not run since; the repo has no remote now.

## Fixes adopted on the way

- the accuracy test can fail, and only on a changed digit, 2026-10-03

## Open items, stated

- W-AXI: s2b is built from the RTL of record, which contains the AXI fix; that RTL matches the INT8 model on 10,000 of 10,000 images
- W-HOSTBUSY: With the documented sequence the block gives the INT8 digit on 10,000 of 10,000 images. A start written while busy clears the weight count a

## Files

tool.png          real lines from the s2b evidence files listed below, with line numbers
plot_fig_confusion_s2b.png figure of record, docs/figures/01_architecture_rtl/05_fig_confusion_s2b.png

## Waveform of one inference (rendered 2026-12-30)

Run:      repo at 3a3fd70, test_real_mnist_images with N_IMAGES=1
Build:    VERILATOR_TRACE=1, EXTRA_ARGS="--trace-fst --trace-depth 3", testbench clock 10 ns
Tools:    Verilator 5.048 2026-04-26 rev v5.048-56-gc233a3905; cocotb 2.0.1; GTKWave Analyzer v3.3.104 (w)1999-2020 BSI
Result:   run_wave_img0.out: "Image 0: MATCH  true=7 rtl=7", "RTL vs Python INT8: 1/1 agree", TESTS=1 PASS=1 FAIL=0

| state (fsm_state) | from, us | clocks |
|---|---|---|
| LOAD (1) | 62.86 | 2,449 |
| CONV1 (2) | 87.35 | 95,992 |
| POOL1 (3) | 1047.27 | 5,414 |
| CONV2 (4) | 1101.41 | 217,316 |
| POOL2 (5) | 3274.57 | 1,606 |
| FC1 (6) | 3290.63 | 24,369 |
| FC2 (7) | 3534.32 | 470 |
| ARGMAX (8) | 3539.02 | 11 |
| DONE (9) | 3539.13 | 4 |

status_busy is high from 62.86 us to 3539.14 us, 347,628 clocks. In ARGMAX result_class_wire steps 1, 2, 3 and 7 as larger scores are found, and status_done rises at 3539.14 us with 7 on the output. The rise of rst_synced at 3539.24 us is the testbench reset after the test.
Times from s_wave_events.txt (fst2vcd of dump.fst); state names from rtl/control/fsm_controller.v lines 68 to 77.

| file | view | sha256 |
|---|---|---|
| tool_gtkwave_img0_full.png | 0 to 3540 us: reset, start, busy, state, pool and FC pulses, result, done | 822063281eee19d6 |
| tool_gtkwave_img0_end.png | 3538.9 to 3539.3 us with clk: FC2, ARGMAX, DONE | dcdf44d07f75766e |

Waveform: mnist_img0/dump.fst, sha256 4ba3b800fd8b026c. GTKWave printed the views to PostScript (v2\wave.tcl, v2\fsm_names.txt); ps2pdf and Ghostscript made the PNG, cropped to the signal rows.

## Source

| file | taken from | sha256 |
|---|---|---|
| RESULTS.md | repo at 3a3fd70: docs/RESULTS.md | 3d9163d53e502f6f |
| README.md | repo at 3a3fd70: docs/evidence/coverage_s2b_2026-11-22/README.md | 40de4c87bc1130d7 |
| coverage_summary.txt | repo at 3a3fd70: docs/evidence/coverage_s2b_2026-11-22/coverage_summary.txt | fd6135635f372458 |
| README.md | repo at 3a3fd70: docs/evidence/rtl_regression_10k_s2b_2026-11-24/README.md | 9779e01ca073fe93 |
| summary.txt | repo at 3a3fd70: docs/evidence/rtl_regression_10k_s2b_2026-11-24/summary.txt | 5e1ddc0bd102fb11 |
| README.md | repo at 3a3fd70: docs/evidence/tb_accuracy_canary_s2b_2026-11-21/README.md | 89b1693293133cd5 |
| plot_fig_confusion_s2b.png | repo at 3a3fd70: docs/figures/01_architecture_rtl/05_fig_confusion_s2b.png | 44b71b8c56d0aadb |
