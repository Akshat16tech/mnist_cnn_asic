# The timing report follows the SRAM read delay

At max_ss the slack behind an SRAM output moves with the read delay, times the late derate of 1.05 in the SDC, and it turns negative when the delay is too long. So OpenSTA times these paths through the SRAM read arc.

| Delay from clk1 to u_feat_buf.g_sram[3].u_sram/dout1[1] | Setup slack, ns |
|---|---|
| from the SRAM library | 1.871815 |
| set to 6.0 ns | -3.646742 |
| set to 6.5 ns | -4.171741 |
| set to 14.0 ns | -12.046741 |

From 6.0 to 6.5 ns the slack falls by 0.5250 ns, expected 0.5 x 1.05 = 0.5250. From 6.0 to 14.0 ns it falls by 8.4000 ns, expected 8 x 1.05 = 8.4000.

The pin is the SRAM output with the lowest setup slack. The run loads the libraries, database, SPEF and SDC of sta_est_9corner_s2b_2026-10-30/est_v3b/max_ss_100C_1v60.tcl, then sets the one delay in OpenSTA. path_library.rpt is the path with the library delay.

This test does not say that the library delay is right. The SS library is an estimate (sram_corner_est_sta_2026-10-06).
