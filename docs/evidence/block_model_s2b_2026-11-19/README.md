# Block timing model check on s2b

The flow writes a block Liberty per corner (final/lib/<corner>/mnist_cnn_top__<corner>.lib). wrap.py builds wrap.v (18 ports, 6 buses) with the block as one cell, and m2.tcl times it at max_ss_100C_1v60 with the SDC of record, the tech LEF, the block LEF and the ss_100C standard cell Liberty for the driving cell. flat.sh runs the same 4 checks on the full s2b database with the max_ss corner script of path_groups_s2b_2026-11-18, and it reproduces the record values.

| check | model | flat | model minus flat |
|---|---|---|---|
| s_araddr[1] setup | 1.5933 | 1.1251 | +0.4682 |
| s_araddr[0] hold | 0.4823 | 0.1748 | +0.3075 |
| s_rvalid setup | 3.7251 | 3.8964 | -0.1713 |
| s_rdata[2] hold | 3.7509 | 3.6484 | +0.1025 |

The launch side of the input setup path is the same in both (vclk_host source latency 3.2996, input delay 6.0, pin arrival 9.3358 in the model and 9.3362 flat). In the flat run the path then crosses 5 dlygate4sd3_1 hold cells, 5.8181 ns of the 7.2526 ns from the pin to _31727_/D. The capture clock reaches _31727_/CLK 2.9894 ns after the edge and the dfxtp_1 setup is 0.2756 ns. Folded into one number that is 7.2526 + 0.2756 - 2.9894 = 4.5388 ns, where the model has a setup value of 4.0709 ns, so 0.4679 ns of the gap sits in that value and the rest is the 0.0004 ns pin delay. Both runs apply the 0.5 ns uncertainty. Where write_timing_model loses the difference (derate 0.95 and 1.05, clock latency or CRPR) was not traced.

A top level timed with this model would see input setup 0.4682 ns and input hold 0.3075 ns better than the flat block. Only the max_ss model was checked; the other 8 were not.

Tools: OpenROAD ad808fd83c07, open_pdks 0fe599b2.
