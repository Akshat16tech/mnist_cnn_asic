# Period sweep and cold corner on s2b

STA only, on the s2b final odb and the SPEF files of record. Each run uses one of the 9 corner scripts of path_groups_s2b_2026-11-18 with the SDC replaced by a copy in which only the two create_clock periods (clk and vclk_host) change. The SDC of record is not touched. The copies keep its comments, which still name 15.5 ns.

down/ holds 14.5, 14.0 and 13.5 ns at the 9 corners (sw.sh, summary.txt). cold/ holds ss_n40C at 16.0, 16.5 and 17.0 ns (sweep.sh) and the 9 corners at 17.0 ns (c9.sh). groups.txt has the rank 1 setup and hold slack of every path group for each run, with the 15.5 ns record logs first. classify.txt gives the launch and capture edge of the worst setup and hold path of each down run (cls.awk).

All 27 down runs returned 0 and took 13 to 28 s each. From 15.5 to 13.5 ns, worst setup falls by 1.0000 ns per ns of period at every corner and hold does not move. The worst setup path launches and captures on the rising edge in every down run. At max_ss it is reg2reg _29279_ to _29726_; at the other 8 corners it is the input path s_araddr[1] to _31727_, launched on vclk_host, so those 8 limits come from the 6.0 ns input budget in the SDC and not from the core.

Period at which worst setup reaches zero, from the slack at 15.5 ns and the measured slope:

| corner | limiting group | period, ns | reg2reg alone, ns |
|---|---|---|---|
| max_ss_100C_1v60 | reg2reg | 14.7466 | 14.7466 |
| min_ss_100C_1v60 | in2reg | 14.6111 | 14.0029 |
| nom_ss_100C_1v60 | in2reg | 14.5032 | 14.3565 |
| max_tt_025C_1v80 | in2reg | 11.7583 | 7.9631 |
| min_tt_025C_1v80 | in2reg | 11.9278 | 7.5420 |
| nom_tt_025C_1v80 | in2reg | 11.8526 | 7.7394 |
| max_ff_n40C_1v95 | in2reg | 11.0422 | 5.2990 |
| min_ff_n40C_1v95 | in2reg | 11.1733 | 5.0040 |
| nom_ff_n40C_1v95 | in2reg | 11.1164 | 5.1383 |

Values below 13.5 ns are extrapolated and assume the same path stays worst in its group.

The half-cycle SRAM read does not set the limit at any corner. sram2reg (feature bank dout1 to _29779_) loses 0.5 ns per ns: 1.8718 at 15.5 ns and 0.8718 at 13.5 ns at max_ss, which puts its zero at 11.7564 ns there. reg2sram is full cycle and still has 5.1302 ns at 13.5 ns at max_ss.

Cold corner ss_n40C (sky130_fd_sc_hd ss_n40C_1v60 Liberty with the SRAM SS 1.6 V 100C estimate Liberty and the max SPEF). Setup on _29279_ to _29723_ is -0.5869, -0.0869 and +0.4131 at 16.0, 16.5 and 17.0 ns, so it closes at 16.5869 ns. Hold is -0.2849 at all three periods on the input path s_araddr[0] to _31728_, so no period fixes it. ss_n40C is reported as a result and is not a signoff corner; signoff stays at the 9 corners and 15.5 ns. worst5.log has the 5 worst setup paths at ss_n40C and 15.5 ns.

At 17.0 ns the lowest worst setup over the 9 corners is 2.2534 at max_ss. At max_tt the worst path becomes the half-cycle read (sram2reg 5.2145) instead of the input path (in2reg 5.2417), because full cycle paths gain twice as much from the longer period.

Tools: OpenROAD ad808fd83c07, open_pdks 0fe599b2.
