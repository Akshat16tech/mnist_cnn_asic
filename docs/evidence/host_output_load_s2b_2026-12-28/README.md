# Output hold with a light load

With 0.00955 pF on the outputs in place of the 0.05 pF of the SDC, all outputs meet hold at the 9 corners against a host clock with the latency of this block. The lowest slack is +0.1356 ns, at max_ff_n40C_1v95, for a host flop with a hold time of 0. With 0.25 ns of hold uncertainty on the host clock it is -0.1144 ns there and below 0 at 6 corners.

Path at max_ff, _31728_ to s_rdata[2]:

| Run | Load, pF | Hold time of the host flop, ns | Data arrival, ns | Slack, ns |
|---|---|---|---|---|
| model B of host_clock_outputs_s2b_2026-12-28 | 0.05 | 0 | 1.5959 | 0.1698 |
| B_min | 0.05 | -0.0232 | 1.5959 | 0.1930 |
| november | 0.00955 | -0.0232 | 1.5617 | 0.1588 |
| computed | 0.00955 | 0 | 1.5617 | 0.1356 |

The host clock arrives at 1.4261 ns, so the last row is 1.5617 - 1.4261. The lighter load costs 0.0342 ns. The november run repeats the 0.1588 ns of output_window_s2b_2026-11-17.

Files: the log and SDC of the two runs, and light_load.txt with the 9 corners, computed from table.txt of output_window_s2b_2026-11-17 and latency.txt of vclk_host_s2b_2026-11-17. The script is s07.tcl of host_clock_outputs_s2b_2026-12-28.
