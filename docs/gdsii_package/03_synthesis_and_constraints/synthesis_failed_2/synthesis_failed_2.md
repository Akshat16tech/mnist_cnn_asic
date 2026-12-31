# Synthesis and constraints, failed 2: The RTL fanout split never happened

Entry:    RTL fanout split never happened (docs/DECISIONS.md), classed major failure
Date:     2026-09-07
Record:   docs/DECISIONS.md, entry REF-01, quoted below (other entries named in [brackets])
Final:    synthesis_passed

## Result
Source: `43-openroad-resizertimingpostgrt/mnist_cnn_top.nl.v`. - `is_conv2_state_addr` is a flip-flop output, `dfxtp_2 _58342_` at line 165620. Not the combinational comparator the RTL declares. - `u_fsm.state[2]` has zero occurrences anywhere in the netlist. - `is_conv2_state_bank` is dangling. Driven by `buf_2 _59663_` at line 169499, read by nothing. Two occurrences in the whole file: its declaration and its driver. - All three `u_cbsbuf_*` take their input from `net3053` and `net3058`, both fed by repair buffers `fanout3053`, `fanout3054`, `fanout3055`, `fanout3059`, and every one of those takes `.A(u_fsm.is_conv2_state_addr)`.

## Cause
`(* keep *)` kept the wire name, but synthesis merged the duplicate logic behind it. The resizer split the fanout later: its `repair_design` pass put four buffers and two antenna diodes on the remaining net. I did not trace either one to the transform that caused it, so the link is inferred.

## Change
Duplicate comparator and all three manual buffers removed. Fanout is constrained with `set_max_fanout` and the resulting tree is reported as evidence that it worked. Commit `4d243e7` removed the three `u_cbsbuf_*` instances together with the eight reset buffers. `conv_bank_sel_w` now drives its three consumers directly and the fanout is left to `set_max_fanout 16` (the `set_max_fanout` line of `syn/constraints.sdc`) plus `repair_design`.

## Full entry from the record

What I claimed. Duplicating `is_conv2_state` into two `(* keep = "true" *)`
wires split a five-way fanout tree into two low-fanout nets, and that this
cleared three setup violations at `max_ss_100C_1v60`, worst `-0.572 ns`.

What the netlist says. Source:
`43-openroad-resizertimingpostgrt/mnist_cnn_top.nl.v`.

- `is_conv2_state_addr` is a flip-flop output, `dfxtp_2 _58342_` at line 165620.
  Not the combinational comparator the RTL declares.
- `u_fsm.state[2]` has zero occurrences anywhere in the netlist.
- `is_conv2_state_bank` is dangling. Driven by `buf_2 _59663_` at line 169499,
  read by nothing. Two occurrences in the whole file: its declaration and its
  driver.
- All three `u_cbsbuf_*` take their input from `net3053` and `net3058`, both fed
  by repair buffers `fanout3053`, `fanout3054`, `fanout3055`, `fanout3059`, and
  every one of those takes `.A(u_fsm.is_conv2_state_addr)`.

`(* keep *)` kept the wire name, but synthesis merged the duplicate logic behind it. The
resizer split the fanout later: its `repair_design` pass put four buffers and two antenna
diodes on the remaining net. I have not shown what cleared the three setup violations.

Yosys EQY, run on 2026-09-07, also reports `mnist_cnn_top.conv_bank_sel_a` and
`mnist_cnn_top.u_fsm.is_conv2_state_bank` as `partitions not equivalent`.

The loss of `u_fsm.state[2]` and the change of `is_conv2_state_addr` into a flop are
probably related. I did not trace either one to the transform that caused it, so the link is
inferred.

What changed. Duplicate comparator and all three manual buffers removed.
Fanout is constrained with `set_max_fanout` and the resulting tree is reported
as evidence that it worked.

Closed 2026-09-23. Commit `4d243e7` removed the three `u_cbsbuf_*` instances
together with the eight reset buffers. `conv_bank_sel_w` now drives its three
consumers directly and the fanout is left to `set_max_fanout 16`
(the `set_max_fanout` line of `syn/constraints.sdc`) plus `repair_design`. The duplicate-comparator half of
this entry is not closed here: whether `is_conv2_state` still has a redundant cone
is settled by commit a425fd3, which exports decoded FSM outputs instead.

## Files

tool.png   real git history lines: commit 4d243e7 removes the three u_cbsbuf buffers; fanout is left to set_max_fanout 16
plot.svg   not drawn: the record gives no before and after pair to plot

(added) Run not named in the record, netlist not kept. tool.png shows the fix in git history instead.

## Source

| file | taken from | sha256 |
|---|---|---|
| git show 4d243e7 | repo mnist_cnn_asic history, commit 4d243e7e1c40 | commit 4d243e7 |
| constraints.sdc | repo at 3a3fd70: syn/constraints.sdc | f5408665fb6f6dbc |
| tool.png | rendered from the lines above | b478efdd9da047dc |
| record entry text | repo at 3a3fd70: docs/DECISIONS.md | 182c321d3d1a4777 |
