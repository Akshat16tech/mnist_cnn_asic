# Hold cells and repair buffers on s2b, by class, block and flow step

This adds to hold_cells_s2b_2026-11-18, which counts the 2,810 hold cells by repair step and by the slack of the path each one protects.

hold_class.py reads that folder's hold_sta.log (the worst max_ff hold path through each hold cell), the final netlist and the hd cell LEF, and writes hold_class.txt.

| Path class | Hold cells | Share |
|---|---|---|
| flop to flop | 2,697 | 96.0 % |
| input port to flop | 89 | 3.2 % |
| flop to SRAM input | 24 | 0.9 % |

All 24 flop-to-SRAM cells end on u_img_buf.u_sram. Grouped by the RTL name on the endpoint flop's Q net, u_conv has 1,283 (45.7 %), u_fsm 640 (22.8 %), u_axi 167 and u_fc 154. The top-level registers conv_out_0_w to conv_out_3_w have 225 together, and 43 endpoints carry only a netlist name.

The cells are 2,779 dlygate4sd3_1 at 3.68 x 2.72 um and 31 buffers, 28,080.7 um2 in all. That is 9.5 % of the 295,468 um2 standard-cell area of s2b (final/metrics.json, utilization 16.44 %).

Repair by flow step in the base run p119_final_t1550 (repair_steps.txt):

| Step | Found | Added | Timing-repair buffers after the step |
|---|---|---|---|
| 31, repair design after placement | 3,509 slew, 443 fanout, 121 capacitance, 78 long wires | 3,132 buffers in 3,928 nets, 46 input and 9 output buffers, 16,833 resized, 44 tie cells | 3,187 |
| 36, timing after CTS | 2,087 hold endpoints | 2,387 hold buffers | 5,574 |
| 40, repair design after global route | 1,256 slew, 3 capacitance, 132 long wires | 145 buffers in 643 nets, 318 resized | 5,719 |
| 43, timing after global route | 412 hold endpoints | 423 hold buffers | 6,142 |

The 2,810 hold buffers are 45.8 % of the 6,142 timing-repair buffers.

The largest lever on the hold-cell count is the hold uncertainty. 2,390 hold cells (85.1 %, hold_cells_s2b_2026-11-18) protect paths that end between 0.25 and 0.5 ns of hold slack at max_ff, which is the 0.25 ns hold uncertainty of the SDC plus the 0.1 and 0.15 ns repair margins. That uncertainty is a stated assumption of 0.05 ns jitter and 0.2 ns margin (clock_uncertainty_basis_2026-11-19), and period jitter does not apply to a same-edge hold check. How many cells a lower value removes needs a flow run, which this frozen layout does not have.
