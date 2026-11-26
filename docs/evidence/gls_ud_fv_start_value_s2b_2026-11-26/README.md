# base_r[0] start value in the unit-delay GLS (s2b), 2026-11-26

_29394_ (sky130_fd_sc_hd__dfxtp_4, Q = img_base_addr_w[0]) is base_r[0] of rtl/control/fsm_controller.v, which sets base_r to 0 in its synchronous reset branch (excerpts/rtl_base_r_reset.v). Its D input comes from o211a_1 _16842_ (excerpts/netlist_29394.txt); gls_sdf_s2b_2026-11-03 records that this D logic feeds back on Q, so in 4-state simulation an X start value stays X through reset. tb_gls.v forces Q to the value of +define+FV at time 0 and releases it after the sixth rising edge, with reset still high (excerpts/tb_gls_force_block.v).

Image 1, 15.5 ns clock, unit delay (+define+FUNCTIONAL, UNIT_DELAY=#1), final netlist of p119_final_t1550_s2b, CVC. scripts/v11u.sh and scripts/v11u_fv1.sh differ only in FV and the run folder name.

| FV | Q forced | D under reset | rst | Q after release | result |
|---|---|---|---|---|---|
| 0 | 0 | 0 | 1 | 0 | digit 2 of 2, MATCH, polls 69527, x_reads 0 |
| 1 | 1 | 0 | 1 | 0 | digit 2 of 2, MATCH, polls 69527, x_reads 0 |

Either start value resets to 0, and both runs give the same result with 0 timing violations (results.txt). The first FV=1 launch was stopped by the guard's folder-size cap of 4,000 MB after 24 s and was rerun with 12,000 MB.
