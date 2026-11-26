# Testbench rerun on 49170e8, 2026-11-26

Every tb/* Makefile, run on a fresh clone of 49170e8 (the rtl tree equals 0c99b5e apart from the mode of rtl/README.md), one entry at a time with scripts/tb_run.sh, stopping at the first failure. cocotb 2.0.1, Verilator 5.048 or Icarus as each Makefile sets. Inputs outside git (tb/test_top/data/MNIST, the model/data/MNIST images, model/*_golden_full_img*.json) were copied from the working tree; inputs.sha256 lists their hashes. test_real_mnist ran 50 images (excerpts/test_real_mnist_images.txt).

| entry | tb folder | tests | pass | fail | skip |
|---|---|---|---|---|---|
| test_mac | test_mac | 7 | 7 | 0 | 0 |
| test_mac_trace | test_mac_unit | 1 | 1 | 0 | 0 |
| test_mac_unit | test_mac_unit | 1 | 0 | 1 | 0 |
| test_axi | test_axi | 8 | 8 | 0 | 0 |
| test_weight_buffer | test_weight_buffer | 2 | 2 | 0 | 0 |
| test_conv | test_conv | 5 | 5 | 0 | 0 |
| test_fc | test_fc | 4 | 4 | 0 | 0 |
| test_pool | test_pool | 5 | 5 | 0 | 0 |
| test_real_mnist | test_top | 7 | 6 | 0 | 1 |
| test_coverage_gaps | test_top | 3 | 3 | 0 | 0 |
| test_layer_cycles | test_top | 1 | 1 | 0 | 0 |
| test_scoreboard | test_scoreboard | 1 | 1 | 0 | 0 |
| test_assert | test_assert | 1 | 1 | 0 | 0 |

test_mac_unit failed as written. Its drain loop read the accumulator right after RisingEdge, one cycle before the value its golden model gives: golden -27382, RTL -27391 at 140 ns (excerpts/test_mac_unit_before.txt). scripts/test_mac_unit_trace.py reads all 16 cycles both ways: right after the edge the RTL trails the golden model by one cycle, at ReadOnly they are equal (excerpts/test_mac_unit_trace.txt). The commit that adds this folder adds await ReadOnly() in that loop (excerpts/test_mac_unit_readonly.gitdiff); with it the test passes, 6 of 6 drain cycles equal (excerpts/test_mac_unit_after.txt). The RTL is unchanged.
