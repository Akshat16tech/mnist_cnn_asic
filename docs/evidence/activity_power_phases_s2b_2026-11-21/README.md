# Activity power of every controller phase on the s2b layout (2026-11-21)

Question: activity_power_s2b_2026-11-18 measured five windows and let pool1 stand for pool2, and fc1 for fc2 and argmax. What do pool2 and fc2 measure, and does energy per inference change?

Method: the bench and scripts of activity_power_s2b_2026-11-18/sim (run_gls3.sh, tb_gls.v, vw.vh and shift3.py with the same sha256 as the 11-18 staging manifest), image 0, OSS-CVC with the max_ss_100C_1v60 SDF at 15.5 ns, then report_power at nom_tt_025C_1v80 with the nom SPEF and read_vcd (the same pw_template.tcl). run_win2.sh is the loop. Window starts count from the W handshake of the start write. The windows are placed with fsm_phase_clocks_s2b_2026-11-21: pool2 at +321,200 for 1,500 clocks (POOL2 is 321,172 to 322,778 after ctrl_start) and fc2 at +347,152 for 460 clocks (FC2 is 347,147 to 347,617). ARGMAX lasts 11 clocks, too short for its own window; the fc2 value stands for it.

Result (windows.txt, pw_pool2.log, pw_fc2.log): both runs digit 7, expected 7, MATCH, x_reads 0, 69,527 polls.

| Window | Clocks | Total mW | Macro | Sequential | Clock | Combinational |
|---|---|---|---|---|---|---|
| pool2 | 1,500 | 41.239 | 26.862 | 7.092 | 5.771 | 1.515 |
| fc2 | 460 | 41.313 | 26.862 | 7.194 | 5.771 | 1.486 |

pool2 is 0.060 mW below pool1 (41.299) and fc2 is 0.214 mW above fc1 (41.099).

Energy per inference (energy.txt from energy_phases.py, which reads every window total at full precision from the power logs): 221.7740 uJ over 347,627 clocks, average 41.1591 mW, against 221.7739 uJ with the stand-ins. Per phase: conv2 138.1957 uJ, conv1 61.7222, fc1 15.5239, pool1 3.4657, load 1.5319, pool2 1.0266, fc2 0.3010, argmax 0.0070.

X in the windows (xcount_pool2.txt, xcount_fc2.txt): 12,117 and 12,691 of 862,960 VCD signals pass through x or z inside the window.

Limits, as in activity_power_s2b_2026-11-18: one image; activity from max_ss timing, power at nom_tt; SRAM macro power is a flat 26.862 mW in every window because the SRAM liberty charges internal power on every clock.
