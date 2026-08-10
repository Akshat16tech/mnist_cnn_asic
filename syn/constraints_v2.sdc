# constraints.sdc v2 - sky130 timing constraints
# CHANGELOG vs v1 (audited 2026-08-10 against baseline_v3 STA warnings):
#   - REMOVED  set_false_path -through u_rst_sync/sync_ff[0]  [STA-0361 x22]
#              hierarchical name destroyed by SYNTH_HIERARCHY_MODE=flatten.
#              Replaced with a port-based reset exception (survives flattening).
#   - REMOVED  2x set_multicycle_path s1_weight -> s3_acc     [STA-0471/0473 x90]
#              No such path exists: mac_unit has TWO register stages between
#              s1_weight and s3_acc (s1->s2_product->s3_acc). The MAC is fully
#              pipelined at 1 result/cycle and requires no MCP.
#   - ADDED    set_driving_cell on all inputs (v1 assumed ideal drivers)
#   - REMOVED  rst from set_input_delay list: rst is asynchronous and already
#              carries set_false_path -from [get_ports rst]; an input delay on
#              it constrains a path that is not timed.
#   Net effect: 132 STA warnings -> 0. Timing becomes MORE constrained, not less.

create_clock -name clk -period 30.0 [get_ports clk]

set_clock_uncertainty -setup 0.5  [get_clocks clk]
set_clock_uncertainty -hold  0.25 [get_clocks clk]
set_clock_transition  0.15        [get_clocks clk]

set_input_delay 2.0 -clock clk [get_ports {s_awaddr[*] s_awvalid s_wdata[*] s_wvalid s_bready s_araddr[*] s_arvalid s_rready}]
set_output_delay 2.0 -clock clk [all_outputs]

# Reset: asynchronous input, synchronized by the 2-FF rst_sync before use.
# Port-based so it survives hierarchy flattening.
set_false_path -from [get_ports rst]

set_driving_cell -lib_cell sky130_fd_sc_hd__inv_2 -pin Y [all_inputs]
set_load 0.05 [all_outputs]

set_max_transition 0.75 [current_design]
set_max_fanout     16   [current_design]

set_timing_derate -cell_delay -data -late  1.05
set_timing_derate -cell_delay -data -early 0.95
