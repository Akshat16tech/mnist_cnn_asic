# SRAM and reset checks in SDF gate-level simulation, s2b

The earlier SDF runs left 2,340 SDF entries unmatched at each corner: 2,332 on the SRAM model, which has no specify block, and 8 on the two reset flops. They ran without SRAM checks and without reset recovery and removal checks. Two copies made for simulation close that, an SRAM model with a specify block and a cell library with the reset check split in two. With both, 0 entries are unmatched at min_ff and at max_ss (facts.txt lines 1 to 3).

| Planted limit | Reports | Digit of image 0 |
|---|---|---|
| setup of csb0 and addr0[0] of one SRAM at 15 ns | 13,894, all on the SRAM | right |
| recovery and removal of both reset flops at 8 ns | 4, as many as with the real limits | right |

The digit stays right with a violation, so a pass needs a matching digit and 0 violations. The 4 reset reports are simulator errors (W-GLS-RST in docs/WAIVERS.md).

Correction (2026-12-27): facts.txt line 10 says the 40-run sample has not run. It ran on 2026-12-05 (gls_sdf_sram_sample_s2b_2026-12-05). Line 11 says the runs with model v2 had a zero SRAM read delay. They had 3 ns, the DELAY written in the model: with an SDF value of 5 ns the data comes 3.000 ns after the falling clock edge (gls_sram_model_delay_s2b_2026-12-27). The SDF value was not applied, as line 11 says.
