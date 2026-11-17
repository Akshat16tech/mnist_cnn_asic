# Output valid window and I/O hold of s2b

STA with the host-model SDC copies of io_budget_host_s2b_2026-11-17 (outputs referenced to vclk_host), report_checks -format end on all outputs at 9 corners (outwin_end.tcl, log2/).
9 of the 41 outputs have timing paths: s_rvalid, s_awready, s_wready, s_bvalid, s_arready, s_rdata[3:0]. The other 32 are driven by tie cells (sta_est_9corner_s2b_2026-10-30/checks_2026-11-17/endpoint_cause.txt).
Window of one output = 15.5 ns + its earliest arrival - its latest arrival. table.txt gives per corner the latest and earliest output arrival, the narrowest window and its port, and the output setup, output hold and input hold slack of the host-model STA.
Narrowest output valid window: 14.8813 ns (max_ss_100C_1v60, s_rvalid).
Lowest output hold slack against the host flop: 0.1588 ns (max_ff_n40C_1v95).
Lowest input hold slack at the SS corners: 2.1188 ns (max_ss_100C_1v60).
The first attempt (outwin.tcl, log/) asked for an arrival property that path ends do not have in this OpenSTA and gave no numbers.
