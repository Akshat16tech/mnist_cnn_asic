# RTL code coverage (s2b RTL)

`cov.sh` runs the top-level test on 5 images with Verilator `--coverage --coverage-fsm`
(2,022 s, `run.log`). `verilator_coverage` on `coverage.dat` gives 8,565 covered
points of 9,879 (`coverage_summary.txt`): line 113/125 (90.4 %), toggle 8,120/9,412 (86.3 %),
branch 247/252 (98.0 %) and expression 85/90 (94.4 %). Annotated sources are in
`annotated/`: `%` marks a line with a point hit fewer than 10 times, `~` a line with some points
covered. FSM arc coverage reports 0 of 0 (no FSM was extracted).

The 29 lines marked `%`:

| Lines | Where | Why |
|---|---|---|
| 11 | `default:` branches: fsm_controller 7, conv_engine 2, fc_layer 1, mnist_cnn_top 1 | Unreachable: every state value is decoded |
| 4 | `s_bresp`, `s_rresp` in axi_lite_slave and mnist_cnn_top | Tied to 0 (OKAY), never toggle |
| 1 | `SHADOW MISMATCH w_block` display in mnist_cnn_top | Must never fire on a correct design |
| 10 | bias_rom `initial` and `$readmemh` (7); axi_lite_slave lines 124, 142, 145 (3) | Hit 1 or 2 times: run once at start, or rare register reads |
| 3 | SRAM behavioural model | Model lines outside the design |

The 135 lines marked `~` have some of their points covered; most are toggle points on bits that
never change in this workload.
