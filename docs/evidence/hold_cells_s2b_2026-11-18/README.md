# Hold cells on s2b

The final netlist has 2,810 hold cells (holdN), 2,779 dlygate4sd3_1 and 31 buffers. 2,387 were inserted at flow step 36 (resizer timing after CTS, PL_RESIZER_HOLD_SLACK_MARGIN 0.1) and 423 at step 43 (resizer timing after global routing, GRT_RESIZER_HOLD_SLACK_MARGIN 0.15); the SDC adds 0.25 ns of hold uncertainty on top (step_counts.txt, margins.txt).

hold_sta.tcl asks OpenSTA for the worst hold path through each hold cell at max_ff, with the inputs of max_ff_n40C_1v95.tcl in path_groups_s2b_2026-11-18 (hold_sta.log). All 2,810 lie on a constrained path; they protect 2,280 distinct endpoints. The tightest path through a hold cell has +0.1842 ns (hold2395, _29170_/Q to _29211_/D). The worst hold path of the design, +0.0643 ns from _29361_/Q to _29364_/D, has no hold cell on it.

hold_group.py sorts them (hold_groups.txt). By the slack of the path each cell protects: 4 below 0.25 ns, 2,390 between 0.25 and 0.5 ns, 404 between 0.5 and 1 ns and 12 between 1 and 2 ns. By class: 2,697 flop to flop, 89 input port to flop, 18 into SRAM din0, 5 into addr0 and 1 into web0. By the block of the capturing flop: u_conv 1,283, u_fsm 640, u_axi 167, u_fc 154, unnamed nets 540, SRAM buffers 26.

So 2,390 cells (85.1%) protect paths that sit between 0.25 and 0.5 ns at max_ff, the band set by the 0.25 ns uncertainty plus the 0.1 or 0.15 ns flow margin. 416 cells (14.8%) protect paths with more than 0.5 ns. Launch-to-capture skew per path is not in this folder.

hold_attr.py walks the netlist from each cell to the first register or logic gate (attr.txt). 2,332 cells sit right after a launching flop's Q and 349 right in front of a capturing flop's D. Its 76 "undriven" starts are full-adder outputs (COUT, SUM) that the walk does not follow; the STA result above does not depend on it.

## The delay cell in ngspice against Liberty, 2026-12-26

dlygate4sd3_1 was simulated in ngspice 36 at 9 points of its Liberty table (3 input slews, 3 loads; tt, 25 C, 1.80 V), with the thresholds of the Liberty file: 50 % for delay, 20 and 80 % for slew, derate 1.0. ngspice gives 17 to 32 % less delay than Liberty and 4 to 43 % less output transition.

The deck is a schematic deck. It uses the transistor netlist of the PDK, which has no layout parasitics: no wiring capacitance or resistance and no source or drain areas. A faster cell is therefore expected; how much of the difference this explains was not measured. The run does not confirm the Liberty delays, and signoff uses Liberty.

ngspice_dlygate4sd3_1_results.csv has the 36 values, ngspice_dlygate4sd3_1_deck.cir is the deck and ngspice_dlygate4sd3_1_inputs.sha256 names the PDK files.

2026-12-28: measured in dlygate_spice_s2b_2026-12-28. With the layout parasitics the delays are 0.7 to 8.6 % above Liberty.
