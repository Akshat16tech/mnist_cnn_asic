# Power while the pixels load, s2b

SDF simulation of image 0 at max_ss_100C_1v60, 15.5 ns, with activity dumped from clock 1000 to 3000, then report_power at nom_tt. The run gives the right digit with 0 X reads.

Result: 39.989 mW. Over the 6,287 clocks before start that is 3.8969 uJ, on top of the 221.77 uJ of the inference (activity_power_s2b_2026-11-18). The SRAMs take 26.862 mW of it. The 6,287 clocks are all charged at the power of this one window.

Control: the pool2 window of the record gives 41.239 mW again. 12,821 of 862,960 signals are X or Z inside the window (xcount_pixels.txt). The VCD files, 217 and 212 MB, are outside git.

Addition (2026-12-27): sim.log is the log of the pixel run. Its window opens at clock 1000 and closes at clock 3000. The simulated netlist, e76b4211ceb53944, is the final netlist 23871c2910780f15 with 22 names changed one to one (gls_inputs_s2b_2026-12-25).
