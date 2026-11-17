# Reset synchroniser of s2b

Netlist of the s2b layout (flow step 09 odb), read with OpenROAD (struct/back.log, struct/max_ss.log, struct/net1.log):
- The rst input port drives only input1 (buf_4) and its antenna diode. input1 drives net1, whose only loads are the inverters _14607_ and _28687_ (inv_2).
- _14607_ drives SET_B of _29161_ (dfstp_1); _28687_ drives SET_B of _29162_ (dfstp_2). rst high pulls both SET_B low and sets both flops to 1.
- _29161_/D is tied low by a conb_1 cell. _29161_/Q (u_rst_sync.sync_ff[0]) reaches _29162_/D through hold148, a non-inverting dlygate4sd3_1. Both flops are clocked from clknet_leaf_59_clk.
- _29162_/Q is rst_synced; its loads are fanout3077 (buf_12) and _15920_ (nor2_1).

Timing with the rst false path removed (constraints_t1550_rst_timed.sdc, recovery and removal checks on, the 9 corners, the flow STA inputs):
- The design has 2 asynchronous pins (SET_B, SET, RESET_B or RESET) in total: the SET_B pins of _29161_ and _29162_.
- Removal slack -1.1417 ns (min_ff) to -3.1478 ns (max_ss) on _29161_ and -1.1424 to -3.1477 ns on _29162_; recovery slack +10.04 to +11.81 ns.
- At every corner the only hold or removal endpoints with negative slack are these two SET_B pins, and no setup or recovery endpoint is negative.

Why the negative removal does not reach rst_synced:
- While rst is high both flops hold 1. When SET_B is released close to a clock edge, _29162_/D carries _29161_/Q, which is still 1, the value _29162_ already holds, so _29162_ can only load 1 on that edge.
- _29161_ loads its tied 0 on that edge or on the next one. _29162_ samples it one clock period later through a register path whose setup and hold are timed at every corner and are not negative in this run.
- No other flop has an asynchronous pin, so rst_synced reaches only synchronous logic, timed by normal setup and hold.

Not covered: the resolution time of _29161_ after a release inside its removal window (no MTBF figure), and the width of the rst pulse from the host.
The SDC of record keeps set_false_path -from rst; the copy without it is used only for this check.
