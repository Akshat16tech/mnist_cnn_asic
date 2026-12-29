# RTL tests on 8fa4a30, 2026-12-30

Comments in the test files changed after the run of 2026-11-26, and tb/test_hostx is newer than that run. So the RTL tests ran again on a fresh clone of 8fa4a30, one entry at a time, with make clean before each. cocotb 2.0.1, Verilator 5.048, Icarus 11.0. The 37 input files have the hashes of tb_rerun_49170e8_2026-11-26.

| Entry | Folder | make argument | Tests | Passed | Skipped | Time, s |
|---|---|---|---|---|---|---|
| test_mac | test_mac | none | 7 | 7 | 0 | 3 |
| test_mac_trace | test_mac_unit | MODULE=test_mac_trace | 1 | 1 | 0 | 19 |
| test_mac_unit | test_mac_unit | MODULE=test_mac_unit | 1 | 1 | 0 | 5 |
| test_axi | test_axi | MODULE=test_axi | 8 | 8 | 0 | 1 |
| test_axi_protocol | test_axi | MODULE=test_axi_protocol | 4 | 4 | 0 | 5 |
| test_weight_buffer | test_weight_buffer | none | 2 | 2 | 0 | 6 |
| test_conv | test_conv | none | 5 | 5 | 0 | 10 |
| test_fc | test_fc | none | 4 | 4 | 0 | 9 |
| test_pool | test_pool | none | 5 | 5 | 0 | 49 |
| test_scoreboard | test_scoreboard | none | 1 | 1 | 0 | 61 |
| test_assert | test_assert | none | 1 | 1 | 0 | 53 |
| test_layer_cycles | test_top | MODULE=test_layer_cycles | 1 | 1 | 0 | 43 |
| test_coverage_gaps | test_top | MODULE=test_coverage_gaps | 3 | 3 | 0 | 178 |
| test_real_mnist | test_top | N_IMAGES=50 | 7 | 6 | 1 | 1,677 |

49 of 50 tests pass and none fails. The skipped test is test_trace_conv1_timing, which carries skip=True in the source. The RTL digit equals the label on 50 of 50 images (real_mnist_images.txt). No cocotb run prints a SHADOW MISMATCH line.

tb/test_hostx has no Makefile. It ran with the command in directed_hostx_s2b_2026-12-24/compile.log, and its four result lines are those of 24 December (test_hostx.log). The SHADOW MISMATCH line there comes from the force in the bench.

Not run: tb/gls, tb/formal/axi, tb/test_rtlx, and test_back_to_back, test_directed, test_directed2, test_random_init and test_gls_list in tb/test_top.
