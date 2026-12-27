# SDF gate-level simulation of 20 images with SRAM and reset checks, s2b

20 images ran at max_ss and at min_ff with a 15.5 ns clock. SRAM setup and hold were checked with the values of the SS and FF estimate libraries, and the reset checks were applied. 40 of 40 digits equal the INT8 model, with 0 X reads by the host (facts.txt).

| Corner | Runs | SRAM violations | Reset reports per run |
|---|---|---|---|
| max_ss | 20 | 0 | 0 |
| min_ff | 20 | 0 | 4 |

The 4 reports are the same lines in all 21 min_ff run folders (violations/md5_check.txt). The log puts the reset release 23 ps before the clock edge (runs/job1_stopped_sim_tail.txt), which the SDF allows. The simulator applied the negative limits as positive ones, so the reports are simulator errors (W-GLS-RST in docs/WAIVERS.md). Image 180 at min_ff ran in interpreted mode.

Correction (2026-12-27): facts.txt line 11 says these runs had a zero SRAM read delay. They had 3 ns, the DELAY written in the model: with an SDF value of 5 ns the data comes 3.000 ns after the falling clock edge (gls_sram_model_delay_s2b_2026-12-27). The SDF value was not applied, so this sample does not test SRAM read timing. gls_sdf_500_max_ss_s2b_2026-12 does, at max_ss and with the typical value.
