# I/O budget of s2b from an on-chip host model

Host model (the block is a macro): the AXI host is a sky130_fd_sc_hd__dfxtp_1 on the same clock tree. The host clock is this block's own per-corner flop clock range (vclk_host_s2b_2026-11-17/latency.txt). Host to pin: 100 um of met2 from the nom tech LEF (0.125 ohm/sq, 0.14 um wide, 16.9423e-6 pF/um2 area, 37.759e-6 pF/um edge): 89.3 ohm and 0.00779 pF, Elmore delay. An input drives a buf_4 A pin; an output drives the host D pin. Host clock and D slew 0.15 ns. Values from the Liberty tables at these points; 0 lookups outside the table axes (derive.py, derive.log).

| Liberty | input -max | input -min | output -max | output -min | input transition | output load (pF) |
|---|---|---|---|---|---|---|
| ss_100C_1v60 | 0.7413 | 0.6653 | 0.2811 | 0.0784 | 0.1729 | 0.00937 |
| tt_025C_1v80 | 0.3862 | 0.3583 | 0.1324 | 0.0396 | 0.1072 | 0.00947 |
| ff_n40C_1v95 | 0.2495 | 0.2337 | 0.1011 | 0.0232 | 0.0802 | 0.00955 |

The wire adds 0.5 to 0.6 ps; derive.log also has the 0 um values.
sdc/: one copy of syn/constraints_t1550.sdc per corner with 8 lines changed (vclk_host latency, input delays, output delays referenced to vclk_host, input transition in place of the driving cell, output load). The SDC of record is unchanged.
STA, 9 corners (table.txt, record > host model): worst setup 0.7534 ns (max_ss, internal) and worst hold 0.0643 ns (max_ff, internal) unchanged. Input setup slack 6.31 to 12.11 ns, output setup slack 12.70 to 14.54 ns, input hold 0.47 to 2.16 ns, output hold 0.1588 (max_ff) to 0.5359 ns (max_ss). At the SS and TT corners the worst hold path is now an output path (0.2596 to 0.5359 ns).
Against the SDC of record (6.0 ns max input and output delay, 0.3 ns min input, 0.0 ns min output on clk): the derived max delays are 0.10 to 0.74 ns; the derived min input delay at FF, 0.2337 ns, is below 0.3 ns.
