# Gate-level simulation of 500 images with SDF delays, s2b

At max_ss all 500 images give the expected digit, with 0 timing violations and 0 X reads. At min_ff 499 do; image 180 stops the compiled simulator, and gls_sdf_img180_interp_s2b_2026-12-21 has its run in interpreted mode.

The scripts in scripts/ ran the sweep from 22 November to 4 December 2026. results_15p5.csv has the row of record per image and corner, summary.txt the counts, facts.txt the source of each count, and tb_sha.txt the hash of the testbench in each run folder. The SRAM read delay of the SDF has no effect in this set (gls_sram_read_delay_2026-12-21). The 500 images at max_ss were run again with that delay and with the SRAM checks in gls_sdf_500_max_ss_s2b_2026-12.
