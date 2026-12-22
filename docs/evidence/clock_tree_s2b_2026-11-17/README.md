# Clock tree measurements on s2b

Layout p119_final_t1550_s2b, max SPEF from 10-openroad-rcx, SDC syn/constraints_t1550.sdc (derate early 0.95 and late 1.05, setup uncertainty 0.5 ns, hold 0.25 ns). The OpenROAD runs use the ss_100C_1v60 standard-cell liberty, except clk6, which uses ff_n40C_1v95. Every run uses the PDK TT liberty for the SRAMs. Sink arrivals per corner come from ../vclk_host_s2b_2026-11-17/record/*.sinks.

The Python scripts sit at the top level. run/ holds the OpenROAD Tcl files, their logs and the script outputs. Each script was rerun on 17 Nov 2026 and its output matched the copy in run/ byte for byte.

Numbers are at max_ss unless a corner is named.

## Tree

CTS ran in p119_final_t1550/34-openroad-cts with CTS_CORNERS unset. The step loaded the nom_tt, nom_ss and nom_ff corners. It built 299 clock buffers, the root included (33 clkbuf_16, 266 clkbuf_8), for 2,775 sinks, clustered to 256 at size 13 and diameter 100 um. The 111 dummy loads have the same masters in the CTS DEF and the final DEF, 0.65208 pF of input cap in both. Flops sit 7 buffer levels below the clk port; _29236_ sits at 6.

## Latency and skew

Flop clock pins arrive between 2.7115 and 3.3646 ns (median 3.1811), SRAM clock pins between 2.7072 and 3.3938 ns. The spread over all sinks is 0.6866 ns at max_ss, 0.4282 at max_tt and 0.3128 at max_ff. The SRAM median is 0.1320 ns earlier than the flop median. Flops in the left half of the die (1,151) have a median 0.1223 ns later than those in the right half (1,602). clock_dataset.txt has all nine corners and the histogram.

The latest sink is u_feat_buf.g_sram[4].u_sram/clk0, behind eco_s65, at 3.3938 ns, 0.0292 ns after the latest flop. The pins behind eco_s66 to eco_s69 arrive at 3.3601, 3.3449, 3.1718 and 3.2703 ns, before the latest flop. sram_pin_latency.txt lists the 22 SRAM clock pins with their driving cell at max_ss, max_tt and max_ff.

report_clock_skew gives 1.3134 ns setup skew: launch 3.3241 at _29428_/CLK minus capture 2.4494 at u_feat_buf.g_sram[6].u_sram/clk1, plus 0.5 uncertainty, minus 0.0613 CRPR. Hold skew is -1.3460 ns. The capture value is the early arrival of a pin whose late arrival is 2.7072; the ratio 0.9048 is the derate ratio 0.95/1.05. The 0.944471 ns "skew" in the flow's max_ss clock.rpt is the latest late arrival minus the earliest early arrival.

## Slew

The worst SRAM clock pin slew is 0.5164 ns (rise, u_feat_buf.g_sram[6].u_sram/clk0). The worst flop clock pin slew is 0.3247 ns at _29236_/CLK.

## Long nets

The three longest clock leaves are clknet_5_10__leaf_clk (1,617.1 um), clknet_5_21__leaf_clk (1,610.7) and clknet_5_0__leaf_clk (1,603.1). Each reaches SRAM clock pins or the ECO buffers that drive them; eco_s65 is 1,143.1 um Manhattan from its leaf driver. The longest net in the design is the clk input, 2,006.6 um routed, from the port at (21.39, 2057.56) to clkbuf_0_clk at (1041.9, 1068.96), which are 2,009.1 um apart. Lengths are Manhattan sums of the DEF route points; vias are not counted.

## Capacitance and diodes

There are 300 clock nets, 62,582.7 um routed, 10.2184 pF in the max SPEF. The 5 ECO clock nets are not in that count; they add 86.4 um. 12 antenna diodes sit on clock nets, 0.011772 pF together. On the 8 buffer-driven nets they add 0.0011 to 0.0030 ns of driving-cell rise delay, from the liberty table at input slews of 0.10 and 0.30 ns. Wire delay is not included.

## Worst setup path

_29279_ to _29726_, slack 0.7534 ns, launch latency 3.2961, capture latency 2.9747. The worst setup slack out of _29726_ is 12.3161 ns. Hold slack into _29726_/D is 2.3027 ns at max_ss and 0.7521 ns at max_ff. The design's worst hold at max_ff is 0.0643 ns at _29364_/D.

## Known problems

get_property arrival_* on a pin crashes this OpenROAD build with a segfault (rc 139) after read_spef. clk2, clk3a and clk4 logs record it. The arrivals here come from report_checks and the sinks files instead.

In clock_dataset.txt the "Clock cells by master" line counts every cell with a clock master anywhere in the design, and the capacitance line reads 0 because the SPEF uses a name map. clock_dataset2.txt replaces both lines.

The flow's clock.rpt header lists clk as Virtual yes and Propagated no while it reports network latency. Not looked into.
