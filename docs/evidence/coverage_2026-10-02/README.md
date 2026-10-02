# Coverage of the RTL, 2026-10-02

Verilator 5.048 code coverage (line, branch, expression, toggle) of the RTL under the cocotb top-level tests, and FSM state and transition coverage from a cocotb monitor. The RTL is identical to ef854d9, the signed-off design.

## Runs

| Run | Tests | Build | Wall time | Result |
|---|---|---|---|---|
| run1 | test_real_mnist, 7 tests, N_IMAGES=5 | --coverage | 711 s | 7 of 7 pass |
| run2 | test_real_mnist and test_coverage_gaps, 9 tests | --coverage --coverage-fsm | 560 s | 9 of 9 pass |
| fsm | test_coverage_gaps.test_fsm_state_arc_monitor alone | no coverage | 47 s | pass |

The commands are in run1/cov.sh and run2/cov.sh. run2 ran the first two tests of tb/test_top/test_coverage_gaps.py; the FSM monitor test was appended afterwards and nothing before it changed.

## Totals

Design RTL means every file except the SRAM behavioural model (rtl/sram_models). cov_zero.py counts straight from coverage.dat and agrees with verilator_coverage (verilator_coverage_summary.txt, all files).

| Type | run1 | run2 |
|---|---|---|
| Line | 109 of 125 | 113 of 125 (90.4 %) |
| Branch | 201 of 202 | 201 of 202 (99.5 %) |
| Expression | 70 of 72 | 70 of 72 (97.2 %) |
| Toggle | 7,127 of 8,392 | 7,155 of 8,392 (85.3 %) |

## What run1 missed and the directed tests reached

test_coverage_gaps.py uses real MNIST test images found with the bit-exact golden model over the first 1,000 test images (golden_scan.txt).

- The requantization clip above 127 (fsm_controller.v:195) was never taken in run1. Images 236, 60 and 54 are the first whose conv1, conv2 and fc1 values pass 127 before the clip (128, 130 and 133). In run2 the clip is taken 3 times, and RTL equals the golden model on all three.
- Result bit 3 never toggled because the five images were digits 7, 2, 1, 0 and 4. Images 7 (a 9) and 61 (an 8) toggle it.
- AXI: register 0x0 was never read (axi_lite_slave.v:109), the read decoder default was never taken (:112), and neither was the write decoder default (:91). The test reads 0x0, 0xC and 0x3 (all return 0) and writes 0x3, which leaves STATUS and the controller unchanged. Address bits 1 and 0 now toggle on both channels.

RTL output equals the golden model and the label on all five images: 9, 8, 2, 7, 6.

## Points never hit in run2, and why each cannot be hit

All 15 never-hit line, branch and expression points of the design RTL are unreachable in the RTL as written (run2/zero_points.txt).

| Point | Why it cannot be hit |
|---|---|
| fsm_controller.v:537, default of state | state is 4 bits with 10 encodings, 0 to 9 (lines 68 to 77) |
| fsm_controller.v:323, 359, 407, 443, 479, 508, defaults of sub | The per-state case runs only in the else branch of the shared SUB_WRITE4 block (line 255). Every change of state sets sub to SUB_START (lines 230, 283, 315, 354, 399, 438, 473, 502). SUB_WRITE4 is set only in CONV1 and CONV2 (lines 306, 390) and handled by line 255; SUB_NEXT is set only at lines 266, 467 and 496. So the pool states only see START and WAIT, and the FC states never see WRITE4 |
| conv_engine.v:342, default of state | 4 bits with 9 encodings, 0 to 8 (lines 47 to 55) |
| conv_engine.v:99, default of win_offset | The index is the constant 0 or act_cnt, and the act_cnt call sits under act_cnt < 9 (line 241) |
| fc_layer.v:171, default of state | 3 bits with 5 encodings, 0 to 4 (lines 52 to 56) |
| mnist_cnn_top.v:233, default of bload_state | Only 0 to 4 are ever assigned (lines 215 to 232) |
| mnist_cnn_top.v:280, pool clip above 127 | The pool input is the maximum of activations that requant_relu_clip already limits to 0 to 127 |
| conv_engine.v:180, num_channels == 0 (branch and expression) | fsm_controller.v:149 drives num_channels as 8 or 1 |
| conv_engine.v:228, pre_cnt above 38 | pre_cnt returns to 0 when it reaches 38 (lines 230 to 231) |

The other four never-hit branch and expression points are in the SRAM behavioural model: the design never reads port 0, never writes with a partial mask, and never writes and reads one address in the same cycle.

## Toggle

1,237 toggle points of the design RTL never toggled in run2 (run2/zero_toggle_signals.txt, grouped by signal). They are grouped, not proven bit by bit. The groups seen are:

- upper bits of layer constants (strides, filter and bias base addresses, plane widths, input lengths) and of counters, fixed by the layer sizes;
- bit 7 of every activation bus, held at 0 because activations come out of ReLU and the clip;
- 25 of 32 bits of the max-pool accumulator mp_acc_r, which follow from the line above;
- the AXI response codes s_bresp and s_rresp, tied to OKAY;
- pool_done_sig, an undriven wire kept on purpose because removing it changes ABC's mapping (docs/evidence/netlist_pin_pool_done_sig_2026-09-25.txt).

## FSM coverage

--coverage-fsm in Verilator 5.048 reported 0 states and 0 transitions. fsm/probe builds the same 3-state FSM three ways on this Verilator (points_per_type.txt): a plain localparam and case FSM gets no FSM points; the same FSM with the /*verilator fsm_state*/ metacomment gets 4 state and 3 transition points; a case nested in an else gets none. In 5.048 the FSM must be marked. The RTL was not edited, to keep it identical to the signed-off revision.

FSM coverage comes instead from a cocotb monitor that samples the five state registers on every clock over one full inference and the return to IDLE (fsm/fsm_cov.json):

| State register | States entered | Transitions taken | Transitions written in the RTL |
|---|---|---|---|
| fsm_controller state | 10 of 10 | 10 | 10 |
| fsm_controller (state, sub) | 22 | 26 | 26 |
| conv_engine state | 9 of 9 | 11 | 11 |
| fc_layer state | 5 of 5 | 5 | 5 |
| bload_state | 5 of 5 | 5 | 5 |

Every transition written in the RTL was taken; reset transitions and the default arms above are not counted.

## Reproduce

From tb/test_top: the command in run2/cov.sh; then python3 cov_zero.py coverage.dat outdir. For the FSM table: COCOTB_TEST_FILTER=test_fsm_state_arc_monitor FSM_COV_OUT=fsm_cov.json make MODULE=test_coverage_gaps.
