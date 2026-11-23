# Routed net length on the s2b DEF

defwire.py sums every routed segment of every net in final/def/mnist_cnn_top.def of p119_final_t1550_s2b.
Check: 24,075 nets, 1,260,074.8 um in total, the same as the DEF wire length on record.

Result (longwire.txt): 91 nets over 1,000 um. Longest clk at 2,006.57 um (the flow reports 2,006.59 um),
then clknet_5_10, clknet_5_21 and clknet_5_0 leaf nets at 1,617.08, 1,610.68 and 1,603.11 um, then signal
nets up to 1,415.70 um (net5735). Long wires are reported, not failed (ERROR_ON_LONG_WIRE false); no pin
outside the SRAM address pins is over 0.75 ns of slew at any of the 9 corners (W-DRV).
