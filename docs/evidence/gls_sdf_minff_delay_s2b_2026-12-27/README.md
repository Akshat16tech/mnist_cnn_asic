# SDF gate-level simulation at min_ff with the SRAM read delay, 4 images, s2b

Images 0, 340, 449 and 460 ran on the routed netlist (e76b4211ceb53944, the final netlist with 22 names changed) under OSS-CVC 7.00b at 15.5 ns with the SDF of min_ff_n40C_1v95. tb/gls/run_one.sh at commit 2414837 made the runs.

4 of 4 digits equal the INT8 model, with 0 X reads by the host, 0 X on an SRAM chip select, 0 timing violations and 0 SDF errors (result.csv). The INT8 model itself reads 340, 449 and 460 wrong, so the label is met on image 0.

These are the first runs at min_ff that apply the SRAM read delay of the SDF. The earlier min_ff runs read the SRAM at a delay fixed in the simulation model (gls_sram_model_delay_s2b_2026-12-27).

- Checked: the standard cells, and SRAM setup and hold with the values of the FF estimate library.
- The read delay is the typical one, about 0.39 ns from clk1 to dout1[0], and is not scaled to FF.
- Reset recovery and removal are not usable in this simulator (W-GLS-RST in docs/WAIVERS.md).

Files: result.csv has one row per image with the sha256 of its log, inputs.sha256 the input files of each run, sim_img0.log the log of image 0. The other three logs are outside git.
