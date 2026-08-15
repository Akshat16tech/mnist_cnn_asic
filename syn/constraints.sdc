# constraints.sdc — sky130 timing constraints — THE canonical SDC
#
# Roadmap-v3 item 0E, resolved 2026-08-12. There were two SDC files: config.json
# pointed at this one (v1 content) while the audited, corrected file was
# constraints_v2.sdc, which NO run ever used. Two constraint files with
# different clock periods, one of them dead, is a provenance defect in itself.
# v2's content is adopted here and constraints_v2.sdc is retired. There is now
# exactly one SDC. (v2 is recoverable from git history if ever needed.)
#
# CHANGELOG vs v1 (audited 2026-08-10 against baseline_v3 STA warnings; adopted
# 2026-08-12 after confirming the removed exceptions were inert — see below):
#   - REMOVED  set_false_path -through u_rst_sync/sync_ff[0]
#              Hierarchical name destroyed by SYNTH_HIERARCHY_MODE=flatten.
#              The port-based reset exception below survives flattening and is
#              what actually covers the reset tree; it was already present in v1
#              alongside this one, so nothing is lost.
#   - REMOVED  2x set_multicycle_path s1_weight -> s3_acc
#              No such path exists. rtl/mac/mac_unit.v has TWO register stages:
#              s1_weight (:32) -> s2_product <= s1_weight*s1_act (:34) ->
#              s3_acc <= s3_acc + s2_product (:38). No path both starts at
#              s1_weight and ends at s3_acc, so the exception matched nothing.
#              The MAC is fully pipelined at 1 result/cycle and needs no MCP.
#   - ADDED    set_driving_cell on all inputs (v1 assumed ideal drivers). This
#              is the ONLY substantive timing change in this file — it makes
#              input paths harder, not easier.
#   - REMOVED  rst from set_input_delay: rst is asynchronous and already carries
#              set_false_path -from [get_ports rst]; an input delay on it
#              constrains a path that is not timed.
#   Net effect: 132 STA warnings -> 0. Timing becomes MORE constrained, not less.
#
# THE REMOVED EXCEPTIONS WERE PROVEN INERT, not merely believed to be.
# canonical_v2 ran with v1 (all three exceptions present) and its own
# warning.log reports them matching zero objects:
#     [STA-0361] net 'u_rst_sync/sync_ff[0]' not found.      x78
#     [STA-0471] no valid objects specified for -from.       x156
#     [STA-0473] no valid objects specified for -to.         x156
#     [STA-0472] no valid objects specified for -through     x78
# So canonical_v2's +4.909 ns worst setup slack was measured with these
# exceptions present but contributing nothing. Removing them cannot move
# timing. See docs/DEBUG_JOURNAL.md D-008.
#
# CLOCK PERIOD — 30 ns. CLOCK_PERIOD in pnr/openlane/config.json and
# create_clock here are independent and MUST be edited in lockstep. They agree
# at 30 ns. Chosen on evidence: canonical_v2 closed at 30 ns with worst setup
# slack +4.909 ns and worst hold slack +0.093 ns at max_ss_100C_1v60
# (55-openroad-stapostpnr/max_ss_100C_1v60/{max,min}.rpt, 1000 paths each).
# 32 ns was NOT adopted because it is unproven: sweep_32ns never finished — no
# final/metrics.json, and its log stops mid detailed-route at "70% with 9060
# violations".
#   Caveat worth carrying: baseline_v3b, also at 30 ns and also on v1, reports
#   setup WNS -0.535 / hold WNS -0.160 at max_ss. It differs from canonical_v2
#   by using honest macro views (a2b9443). 30 ns is therefore demonstrated to
#   close on canonical_v2's macro views and demonstrated NOT to close on
#   baseline_v3b's. Do not quote a closure claim without naming the run.
#
# NOTE: mnist_cnn_top.v hand-instantiates sky130 buf_4/buf_16 for the reset tree
# and conv_bank_sel, and DESIGN_REPAIR_REMOVE_BUFFERS is false in config.json to
# protect them. Those INSTANCES are deliberate; the SDC exceptions removed above
# were not protecting them (see the warning counts). The port-based reset
# exception below is what covers that tree.

create_clock -name clk -period 30.0 [get_ports clk]

set_clock_uncertainty -setup 0.5  [get_clocks clk]
set_clock_uncertainty -hold  0.25 [get_clocks clk]
set_clock_transition  0.15        [get_clocks clk]

# I/O delays: split -min/-max (D-012). A single 2.0 served BOTH checks, which
# silently over-constrained setup and under-constrained hold. The -min value is
# the hold-critical one: it asserts the earliest the master's output can change
# after the clock edge, and hold slack moves 1:1 with it.
#
#   -max 6.0  = 20% of the 30 ns period. A conventional budget for a cross-block
#               or off-chip master. The old 2.0 implicitly claimed the master
#               consumed only 6.7% of the cycle, which nothing justified.
#   -min 0.3  = minimum clock-to-Q of a synchronous master in this PDK. The old
#               2.0 was ~1.7 ns MORE generous to hold than any real master, and
#               was masking a genuine I/O hold problem.
#
# This is expected to make reported hold WORSE, not better. That is the point:
# the 55 violations in canonical_v4_restore were measured against an input delay
# no master would honour. See docs/DEBUG_JOURNAL.md D-012.
set_input_delay -max 6.0 -clock clk [get_ports {s_awaddr[*] s_awvalid s_wdata[*] s_wvalid s_bready s_araddr[*] s_arvalid s_rready}]
set_input_delay -min 0.3 -clock clk [get_ports {s_awaddr[*] s_awvalid s_wdata[*] s_wvalid s_bready s_araddr[*] s_arvalid s_rready}]

# Outputs: -min 0.0 asserts no external hold requirement, the neutral assumption
# when no receiver is specified. It is the relaxed direction, so it cannot create
# new output hold violations.
set_output_delay -max 6.0 -clock clk [all_outputs]
set_output_delay -min 0.0 -clock clk [all_outputs]

# Reset: asynchronous input, synchronized by the 2-FF rst_sync before use.
# Port-based so it survives hierarchy flattening.
set_false_path -from [get_ports rst]

set_driving_cell -lib_cell sky130_fd_sc_hd__inv_2 -pin Y [all_inputs]
set_load 0.05 [all_outputs]

set_max_transition 0.75 [current_design]
set_max_fanout     16   [current_design]

set_timing_derate -cell_delay -data -late  1.05
set_timing_derate -cell_delay -data -early 0.95

# ---------------------------------------------------------------------------
# Manual buffer trees: protect sizing, not just existence.
#
# DESIGN_REPAIR_REMOVE_BUFFERS=false prevented DELETION but not RESIZING.
# Evidence, canonical_v6_rszcorners DEF (53-odb-cellfrequencytables):
#   10 of 12 hand-instantiated buffers were re-sized by the resizer.
#   u_rstbuf_conv  buf_16 -> buf_8   (the one RESET_TREE.md sizes up for the
#                                     heaviest fanout — now weaker than
#                                     u_rstbuf_axi, which became clkbuf_16)
#   u_cbsbuf_a     buf_16 -> buf_1   (16x drive reduction)
#   u_rstbuf_{featbuf,imgbuf,pooltot} buf_4 -> buf_1
#   clkbuf_* cells appeared on reset nets (axi, bload, maxpool)
# The domain SPLIT survived; the SIZING did not. RESET_TREE.md predicted this
# ("repair_design treats it like any other net") — the missing piece was that
# a documented intent with no constraint is not an instruction to the tool.
set_dont_touch [get_cells {u_rstbuf_axi u_rstbuf_fsm u_rstbuf_bload \
                           u_rstbuf_imgbuf u_rstbuf_featbuf u_rstbuf_conv \
                           u_rstbuf_pooltot u_rstbuf_maxpool u_rstbuf_fc \
                           u_cbsbuf_a u_cbsbuf_b u_cbsbuf_c}]
