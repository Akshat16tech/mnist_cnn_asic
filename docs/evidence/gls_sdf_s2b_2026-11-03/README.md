# SDF gate-level simulation of s2b at 15.5 ns

OSS-CVC simulated the final netlist of s2b with the max_ss and min_ff SDF of the signoff run, 15.5 ns clock, images 0, 340, 449 and 460, on 3 November (runs.log, result.csv). The expected digits (golden_*.txt) come from the INT8 golden model; 340, 449 and 460 are images that model itself gets wrong. prediction_v1.txt was written before the runs.

| Image | Expected | max_ss digit | min_ff digit | X reads | Timing violations | Sim time max_ss / min_ff (s) |
|---|---|---|---|---|---|---|
| 0 | 7 | 7 | 7 | 0 | 0 | 618 / 606 |
| 340 | 3 | 3 | 3 | 0 | 0 | 607 / 779 |
| 449 | 5 | 5 | 5 | 0 | 0 | 638 / 584 |
| 460 | 9 | 9 | 9 | 0 | 0 | 918 / 751 |

All 8 runs MATCH. Two control runs came first. The same set-up on the 19 ns netlist (r19/) at 19 ns reproduced the 9 October result for image 0. The s2b netlist at max_ss with a 12 ns clock gave 71,046 timing violations and digit x, so the checks can fail.

The simulated files are the s2b files with 22 SRAM instance names renamed, because CVC does not take the escaped names. ren_check.py applies map.tsv to the final netlist and SDFs and compares the result with the copies the simulator read (ren_check.txt): netlist 23871c2910780f15 gives e76b4211ceb53944, max_ss SDF c954acbc36cbfe89 gives aad571bccae03e82, min_ff SDF aa975bf40116d1b6 gives 54838c36e977d756, each byte for byte. ren.log records 504 renamed references in each SDF.

Conditions of this simulation:

- The flop _29394_ (base_r[0]) powers up X and its D logic feeds back on itself, so the simulator sees x and ~x together and reset does not clear it. With FV defined, tb_gls.v forces its Q to FV for five clocks under reset and then releases it. All 8 runs and the canary print "force _29394_.Q=0 D=0 rst=1" (runs_summary.txt). In 2-state logic reset clears this flop; a change of its reset path is noted for the next layout.
- Only SDF runs are valid. Without SDF the clock buffers, the read-enable flop and the SRAM model move in the same time step and the model latches the post-edge address, so one tap of each CONV1 window is lost.
- The SRAM model is tb/test_top/sram_quiet.v, the PDK OpenRAM model with a 1 ns timescale and the changes listed in its header. Its DELAY of 3 ns and T_HOLD of 1 ns are fixed values set in the model.
- The standard cells are sky130_fd_sc_hd_tied.v from the CVC build folder. Its sha256 is in EXTERNAL.txt; it was not compared with the PDK cell models here.

Four images are a small sample. The simulation logs, xcheck.vh and the cell model file stay outside the repo and are listed with their sha256 in EXTERNAL.txt.
