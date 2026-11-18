# Fanout and critical-path detail on s2b

fanout.py counts the input pins on each net and names the driver; clock and supply nets are left out. On the synthesis netlist a0bf2e08 (fanout_synth.txt) the reset reaches 1,757 inputs, 297 from rst_synced and 1,460 through the inverter _14590_. u_conv.mac_en reaches 669, 362 direct and 307 through the inverter _14485_. Next come u_fsm.rq_m_r[11] (347), u_fsm.rq_m_r[0] (305), u_fsm.rq_m_r[10] (216), u_conv.state[8] (175) and u_conv.u_mac_array.u0.s2_clear (135). Four registers have unnamed nets in the synthesis netlist: _29955_ and _29956_ (182 each), _29267_ (166) and _29268_ (133) (anon_drivers.txt). On the final netlist the highest fanout is 15, net1469 from a buf_12 (fanout_final.txt).

The worst setup path at max_ss runs from _29279_ (Q is u_fsm.rq_x_r[4]) to _29726_ (Q is u_fsm.rq_prod_r[49]). The cell in front of its D pin is the nor3_1 _28790_, and its A input is rst_synced from the synchroniser flop _29162_ through four buffers, fanout3077, wire3078, fanout3076 and fanout3044 (crit_chain.txt, nor3_A_chain.txt; inst.py, inst12.py).

outside_rq.tcl lists the 3,000 worst setup endpoints at max_ss with the same inputs as max_ss_100C_1v60.tcl of path_groups_s2b_2026-11-18 (outside_rq_max_ss.log). 96 of them are u_fsm.rq_* registers, and ranks 1 to 7 are all rq_*. The first endpoint outside rq_* is rank 8, s_araddr[1] to _31727_/D at +1.1251 ns, then s_awvalid to _29201_/D at +1.7265 ns and the feature buffer SRAM 3 read data into act_rd_data_w from +1.8718 ns. A rerun gave the same result lines; the STA-0323 messages printed by lookups caught inside qnet carry object addresses that change from run to run.

The final netlist has 6,943 buf, clkbuf and dlygate instances (buffers.txt).
