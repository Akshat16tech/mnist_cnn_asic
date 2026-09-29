# N1: reset recovery/removal

Result: closed by structure, not by STA slack.

- Only rtl/control/rst_sync.v has an asynchronous reset. It is a 2-flop set-style synchronizer: set to 11 by rst, shifts in 0, output sync_ff[1].
- The routed netlist (run 8, so_3660582) has 2 async-pin flops, both sky130_fd_sc_hd__dfstp_1. All other flops are dfxtp (no async pin), so recovery/removal applies to these 2 SET_B pins only.
- ff[0] D is a conb_1 LO (constant 0). ff[1] D is ff[0] Q through 3 dlygate4sd3_1 hold cells. Both SET_B pins are rst -> buf_12 input1 -> inv_2.
- SET_B is driven from the asynchronous rst port, so its release has no clock relationship to time; set_false_path -from [get_ports rst] is the correct constraint. On release only ff[0] can go metastable, and ff[1] samples it one cycle later.
- Waiver for N4: recovery/removal on u_rst_sync SET_B pins, justified by synchronizer structure (this folder).
- Open: synchronizer-path STA slack at max_ss (3 hold cells in the resolution window). Tracked, not measured here.
- SDC comment fixes queued after run 9: "dfstp_2" should be "dfstp_1" post-PnR; "sky130_fd_sc_hd has no reset flop" is false (dfrtp_1/2/4 exist); it should say no reset flop is used.
