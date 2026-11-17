# SDF gate-level simulation of the signed-off 19 ns netlist under OSS-CVC (2026-10-09)

Phase 1 harness (docs/evidence/sdf_gls_cvc_2026-10-05 and sdf_gls_cvc_images_2026-10-05: run_gls3.sh and tb_gls.v, both
byte-identical to the committed copies; scripts/run_sdf_gls.out) on p63_19ns_eco at a 19 ns testbench clock. The netlist and
both SDF files are renamed copies (22 escaped instance names, 491 SDF references each; ren/), weights from
weights/hex/weights_all.hex (the file the cocotb testbench reads; inputs_sha256.txt), golden digits from the Python INT8
model (golden_check.txt).

| image | max_ss_100C_1v60 @ 19 ns | min_ff_n40C_1v95 @ 19 ns |
|---|---|---|
| 0 (golden 7) | MATCH | MATCH |
| 340 (golden 3) | MATCH | MATCH |
| 449 (golden 5) | MATCH | MATCH |
| 460 (golden 9) | MATCH | MATCH |

All eight: 0 X reads, 0 timing-check violations, 68,867 status polls (result.csv). Timing canary, max_ss at 12 ns on
image 0: 6510 timing violations, digit X, MISMATCH: the timing checks fire with this SDF.

SDF entries not applied, as in Phase 1: SRAM macros (behavioural model, no specify block) and dfstp_1 recovery/removal
(2,340 SDF errors, runs/*/sim.log). SRAM read delay in simulation is the model's 3 ns, not the Liberty value.

Mistake recorded (attempt1_stale_weights/): the first attempt streamed tb/test_top/weights_all.hex, a stale file from
before the weight requantization fix (0ae198d), and returned digit 5 for image 0 at both corners with 0 X and 0
violations. The testbench caught the wrong input; the design was not at fault. The second attempt checks the weights
sha and the cocotb WEIGHT_HEX path before running.
