# FSM phase clocks on the RTL of record (2026-11-21)

This folder gives the clocks that each controller state takes in one inference. activity_power_s2b_2026-11-18 gives pool1 with pool2 (7,020 clocks) and fc1 with fc2 and argmax (24,850 clocks) as single figures, so windows for pool2, fc2 and argmax need the split.

Method: phase_probe.v is a second Icarus top that reads tb.dut.u_fsm.state and tb.dut.ctrl_start through hierarchical references and prints the clock of every state change; tb/test_rtlx/tb_rtlx.v is not changed. run_p.sh is tb/test_rtlx/run_x.sh with `-s phase_probe phase_probe.v` added to the compile. Image 340 (pixels from sdf_gls_cvc_images_2026-10-05/inputs), weights/hex/weights_all.hex, Icarus 4-state, ADDR_SHADOW on.

Result (phases.txt, runs.log): digit 3, expected 3, MATCH, 69,527 polls, 5,485,831,000 ns, 0 X reads, 0 SHADOW MISMATCH lines. ctrl_start is at bench clock 6,287; offsets below count from it.

| State | Entered at clock after ctrl_start | Clocks in state |
|---|---|---|
| LOAD | 1 | 2,449 |
| CONV1 | 2,450 | 95,992 |
| POOL1 | 98,442 | 5,414 |
| CONV2 | 103,856 | 217,316 |
| POOL2 | 321,172 | 1,606 |
| FC1 | 322,778 | 24,369 |
| FC2 | 347,147 | 470 |
| ARGMAX | 347,617 | 11 |
| DONE | 347,628 | 4 |
| IDLE | 347,632 | |

Checks:
- POOL1 plus POOL2 is 7,020 and FC1 plus FC2 plus ARGMAX is 24,850, the phase clocks in activity_power_s2b_2026-11-18. LOAD, CONV1 and CONV2 equal the clocks there. Start to DONE is 347,628 here and 347,627 there; that folder counts from the W handshake of the start write (sim/vw.vh), this one from ctrl_start.
- A run of the same bench with no pixel file gave the same clock for every state change, and polls and time_ns equal the four images in rtl_xcheck_s2b_2026-11-21, so the controller timing does not depend on the image.
- The measured windows sit inside their phases: pool1 at +99,000 for 2,000 clocks (POOL1 is 98,442 to 103,856) and fc1 at +330,000 for 5,000 clocks (FC1 is 322,778 to 347,147).
- The controller stays in DONE for 4 clocks and then returns to IDLE; STATUS bit 0 is inference_done with no latch (rtl/top/mnist_cnn_top.v line 147).
- Correction, 2026-12-24: the slave latches the done bit. inference_done sets it and the next start clears it (rtl/axi/axi_lite_slave.v:105, 106 and 142), so a late poll still reads 1.
