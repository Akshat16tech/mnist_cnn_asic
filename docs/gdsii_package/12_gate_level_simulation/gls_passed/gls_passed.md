# Gate-level simulation, passed: layout of record p119_final_t1550_s2b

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

## Fixes adopted on the way

- none recorded for this stage

## Open items, stated

- W-GLS-RST: SDF gate-level simulation at min_ff_n40C_1v95, 15.5 ns, with the GLS-only cell library copy a3c1700b that splits $recrem into $recovery and 

## Files

tool.png          real lines from the s2b evidence files listed below, with line numbers
plot_fig_gls500_grid_s2b.png figure of record, docs/figures/11_gate_level_sim/01_fig_gls500_grid_s2b.png

## Source

| file | taken from | sha256 |
|---|---|---|
| RESULTS.md | repo at 3a3fd70: docs/RESULTS.md | 3d9163d53e502f6f |
| README.md | repo at 3a3fd70: docs/evidence/gls_checks_rerun_s2b_2026-12/README.md | 4f8af3ece725082f |
| summary.txt | repo at 3a3fd70: docs/evidence/gls_checks_rerun_s2b_2026-12/summary.txt | 28c2d3858220788a |
| README.md | repo at 3a3fd70: docs/evidence/gls_inputs_s2b_2026-12-25/README.md | 30d65359d3db1560 |
| README.md | repo at 3a3fd70: docs/evidence/gls_reset_sweep_s2b_2026-12-20/README.md | 393aa7d751eddc94 |
| reports.txt | repo at 3a3fd70: docs/evidence/gls_reset_sweep_s2b_2026-12-20/reports.txt | 663735353113991a |
| README.md | repo at 3a3fd70: docs/evidence/gls_sdf_500_max_ss_s2b_2026-12/README.md | b497ca9e1d5242ea |
| plot_fig_gls500_grid_s2b.png | repo at 3a3fd70: docs/figures/11_gate_level_sim/01_fig_gls500_grid_s2b.png | dfdc5b579c64dab1 |
