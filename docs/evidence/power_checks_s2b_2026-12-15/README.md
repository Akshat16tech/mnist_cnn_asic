# Power checks on s2b, 15 Dec 2026
Four OpenROAD (ad808fd83c07) report_power runs on the routed s2b layout with the signoff SDC and propagated clocks. Inputs are in each .tcl file and the exact command is in each .time file.

| Run | Std cell lib | SPEF | Setting | Total (mW) |
|---|---|---|---|---|
| a_default | tt_025C_1v80 | nom | default | 48.689 |
| a_default | tt_025C_1v80 | nom | input activity 0.1 | 48.689 |
| a_default | tt_025C_1v80 | nom | input activity 0.2 | 48.806 |
| b_ff_zero | ff_n40C_1v95 | min | vectorless | 51.602 |
| b_ff_zero | ff_n40C_1v95 | min | global activity 0 | 41.561 |
| c_ss_zero | ss_100C_1v60 | max | vectorless | 44.568 |
| c_ss_zero | ss_100C_1v60 | max | global activity 0 | 37.159 |
| d_img1 | tt_025C_1v80 | nom | VCD, image 1, conv2 window | 40.839 |
| d_img1 | tt_025C_1v80 | nom | plus pin activity on other pins, then dout1 | 40.839 |

The SRAM library is the TT 25C file in every run, so the ff and ss rows change the standard cells only.
The default setting gives the same total as input activity 0.1; 48.689 mW is the figure in RESULTS.md.
Setting activity on single SRAM pins left the d_img1 total unchanged. Those pins still read unknown afterwards (d_img1.log, PIN lines), so the unchanged total puts no bound on their power. The same applies to the equal totals in activity_power_s2b_2026-11-18/check/u.log.
