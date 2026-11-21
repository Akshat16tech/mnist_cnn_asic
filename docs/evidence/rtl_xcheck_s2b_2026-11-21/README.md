# 4-state RTL X check with the address shadow checks on (2026-11-21)

tb/test_rtlx/tb_rtlx.v is the X-checking testbench of the 3 November RTL Icarus runs (156 lines, sha16 c135aaa3f0cf11cc). It drives the RTL top over AXI4-Lite with the real weight stream, counts every s_rdata read that holds an X bit (x_reads), and at two points lists the registers of its X list that hold an X bit (rtl xlist). The X list is the set of RTL registers behind the flops that were X in the gate-level runs; the script that wrote it is not in the repo.

tb/test_rtlx/run_x.sh is rtl_icarus_v1.sh from rq_prod_toggle_2026-11-17 with one change: -DADDR_SHADOW on the iverilog line, which turns on the address shadow checks in mnist_cnn_top and conv_engine. The write-collision check stops the run on a hit; the others print SHADOW MISMATCH. Icarus 11.0, RTL of record, 15.5 ns clock. The work folder must hold weights_all.hex and pixels_N.hex (inputs.sha256; weights_all.hex is the repo's weights/hex/weights_all.hex).

| Image | Expected | Digit | x_reads | SHADOW MISMATCH lines | Sim time (s) |
|---|---|---|---|---|---|
| 0 | 7 | 7 | 0 | 0 | 48.6 |
| 340 | 3 | 3 | 0 | 0 | 49.4 |
| 449 | 5 | 5 | 0 | 0 | 41.9 |
| 460 | 9 | 9 | 0 | 0 | 36.0 |

All four MATCH (runs.log, summary_i*.txt). These are the first runs with ADDR_SHADOW defined; no test or script defined it before. The w_block shadow check is under ifndef SYNTHESIS and so already runs in every Verilator regression.

Can it fail: the same set-up without weights_all.hex in the work folder gave digit 0 and MISMATCH on all four images.

Not covered: bind-file assertions and layer scoreboards; only 4 images.
