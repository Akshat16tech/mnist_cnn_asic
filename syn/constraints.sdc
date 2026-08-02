# constraints.sdc — sky130 timing constraints
create_clock -name clk -period 30.0 [get_ports clk]

set_clock_uncertainty -setup 0.5 [get_clocks clk]
set_clock_uncertainty -hold  0.25 [get_clocks clk]
set_clock_transition 0.15 [get_clocks clk]

set_input_delay 2.0 -clock clk [get_ports {rst s_awaddr[*] s_awvalid s_wdata[*] s_wvalid s_bready s_araddr[*] s_arvalid s_rready}]
set_output_delay 2.0 -clock clk [all_outputs]

set_false_path -from [get_ports rst]

set_false_path -through [get_nets {u_rst_sync/sync_ff[0]}]

set_multicycle_path 4 -setup \
    -from [get_cells -hierarchical -filter "name =~ *u_mac*s1_weight*"] \
    -to   [get_cells -hierarchical -filter "name =~ *u_mac*s3_acc*"]
set_multicycle_path 3 -hold \
    -from [get_cells -hierarchical -filter "name =~ *u_mac*s1_weight*"] \
    -to   [get_cells -hierarchical -filter "name =~ *u_mac*s3_acc*"]

set_load           0.05 [all_outputs]
set_max_transition 0.75 [current_design]
set_max_fanout     16   [current_design]

# OCV derating: 5% setup margin for on-chip variation
set_timing_derate -cell_delay -data -late 1.05
set_timing_derate -cell_delay -data -early 0.95
