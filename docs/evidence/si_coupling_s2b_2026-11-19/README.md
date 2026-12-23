# Coupling exposure and SI bracket on s2b

OpenSTA here does no crosstalk analysis, so this folder bounds the effect instead of measuring it.

coupling_max.txt comes from coupling.py on the s2b max SPEF and final DEF (24075 of 24075 nets matched). For each net it takes coupling capacitance over total capacitance:

| nets | count | median | p90 | max |
|---|---|---|---|---|
| all signal nets | 24075 | 0.448 | 0.619 | 0.894 |
| clock (clknet_*) | 299 | 0.427 | 0.517 | 0.633 |
| routed over 1000 um | 91 | 0.588 | 0.766 | 0.823 |
| SRAM address (addr0, addr1) | 220 | 0.045 | 0.137 | 0.406 |
| SRAM write data (din0) | 80 | 0.095 | 0.701 | 0.871 |

The bracket scales the coupling caps in a copy of the max SPEF and reruns STA at max_ss_100C_1v60 and max_ff_n40C_1v95 with the path_groups_s2b_2026-11-18 corner scripts, only the SPEF path changed. si_scale.py scales every coupling cap (max_cc files, si_ runs, si2.sh). si_scale2.py leaves the caps listed under clk and clknet_* nets as they are and scales the rest (max_data files, sid_ runs, si3.sh).

| runs | corner | coupling | setup | hold |
|---|---|---|---|---|
| record | max_ss | x1 | 0.7534 | 0.1748 |
| sid | max_ss | x2 | -0.6219 | 0.2453 |
| sid | max_ss | x0 | 1.2361 | 0.0875 |
| si | max_ss | x2 | -0.7838 | -0.1283 |
| si | max_ss | x0 | 0.8916 | 0.4845 |
| record | max_ff | x1 | 4.4578 | 0.0643 |
| sid | max_ff | x0 | 4.5005 | 0.0142 |
| sid | max_ff | x2 | 4.4196 | 0.0976 |
| si | max_ff | x0 | 4.3443 | 0.0021 |
| si | max_ff | x2 | 4.5656 | 0.0137 |

With data coupling doubled, setup at max_ss is -0.6219 ns. With data coupling removed, hold at max_ff is +0.0142 ns. Scaling the clock nets as well also changes clock arrival; in the si x2 run max_ss hold goes to -0.1283, on the path from s_araddr[0] to _31728_/D (hold_path_x1.log, hold_path_x2.log). With all coupling doubled the clock reaches _31728_ at 3.6760 ns, 0.3721 ns later than in the record, and the data at 3.7306 ns, only 0.0683 ns later, so the hold slack falls from 0.1748 to -0.1283 ns. The layout is not changed for this; the bracket is stated as a limit of the signoff.

si.sh ran first with read_spef -coupling_reduction_factor (h.log is the option check). si2.sh later wrote the same si_ file names with the scaled SPEF files, so the si_ files here are the scaled SPEF runs and the factor option results were overwritten.

The scaled SPEF files are not committed; their sha256 and the record max SPEF are in inputs.sha256.

lists.txt gives the nets one by one (coupling_list.py, which reuses the SPEF and DEF parsing of coupling.py). The root net clk is 2006.6 um long with coupling over total 0.177, and it is the longest clock net. The 32 level-5 nets clknet_5_*__leaf_clk range from 0.119 to 0.598. The 10 longest signal nets run from net5735 at 1415.7 um to net1187 at 1338.3 um, with ratios from 0.386 to 0.803. 91 nets are routed over 1000 um and 6 of them are clock nets. None of these has a measured crosstalk delay. The s2b DEF has no NONDEFAULTRULES section, so no clock net is routed with a wider width or extra spacing.

Tools: OpenROAD ad808fd83c07, open_pdks 0fe599b2.
