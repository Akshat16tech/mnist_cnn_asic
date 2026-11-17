# vclk_host latency on the s2b clock tree

Standalone OpenROAD STA per corner with the inputs of the flow step 11-openroad-stapostpnr: odb of step 09, SPEF of step 10 per corner, the corner standard-cell liberty, the TT SRAM liberty, syn/constraints_t1550.sdc. gate.txt: worst setup and hold equal the flow metrics at all 9 corners (18 of 18).
Latency as defined on 26 Oct (clock_entry_2026-10-26): early = minimum flop CLK arrival at min_ff, late = maximum flop CLK arrival at max_ss. s2b: early 0.9259 ns, late 3.3646 ns; the SDC has 0.9155 and 3.2996 (measured on p90). Per-corner flop and SRAM clock-pin arrivals are in latency.txt; the SRAM clock pins reach 3.3938 ns at max_ss.
variant: the SDC with only the two vclk_host numbers changed to 0.9259 and 3.3646 (constraints_t1550_vclk_s2b.sdc). Input setup slack falls by 0.065 ns and input hold slack rises by 0.0104 ns at every corner; worst setup 0.7534 ns and worst hold 0.0643 ns are unchanged (table.txt).
variant_pc: each corner with its own early and late (variant_pc/*.sdc). Input setup slack rises by 1.29 to 1.49 ns at TT and 1.87 to 2.04 ns at FF; input hold slack rises by 1.31 to 1.54 ns at SS. Worst hold at max_ss rises from 0.1748 to 0.8296 ns because the worst hold path there is an input path. Worst setup 0.7534 ns and worst hold 0.0643 ns are unchanged (table_per_corner.txt).
Outputs are timed against clk and do not change in either variant.
The SDC of record is unchanged (sha256 7d0387b3 before and after).
