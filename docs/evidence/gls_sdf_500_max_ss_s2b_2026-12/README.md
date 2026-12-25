# SDF gate-level simulation of images 0 to 499 at max_ss, s2b

Images 0 to 499 ran on the routed netlist (renamed nets, sha256 e76b4211ceb53944) under OSS-CVC 7.00b at 15.5 ns with the max_ss_100C_1v60 SDF. tb/gls/run_one.sh at commit 483523b made every run.

Result: 500 of 500 digits equal the INT8 model, with 0 X reads by the host, 0 X on an SRAM chip select and 0 timing violations. The INT8 model differs from the label on images 340, 449 and 460, so 497 of the 500 equal the label.

## What the runs check

- The cell checks in the SDF, and SRAM setup and hold from the SS estimate library.
- SRAM read delay, as the flow writes it: 0.394 ns from clk1 to dout1[0]. It is the typical value and is not scaled to SS; the scaled value is 0.760 ns. On image 0 the digit still matches at 3.55 ns and fails at 4.73 ns (gls_sram_read_delay_2026-12-21).
- Reset recovery and removal are not usable in this simulator (W-GLS-RST in docs/WAIVERS.md).
- One start value is set by the testbench: the flop _29394_ (base_r[0]) is held at 0 for five clocks under reset, because the simulator cannot clear its power-up X (gls_sdf_50img_s2b_2026-11-23).

## Files

- result.csv: one row per image, with the sha256 of its simulation log.
- inputs.sha256: the 7 input files, the same for all 500 runs. pixels.sha256: the pixel file of each image.
- sim_img0.log: the log of image 0. The other 499 logs are outside git.
- MANIFEST.sha256: every file in this folder.
