# Test-mode SDC sketch, capture mode, for a scan version of mnist_cnn_top (RTL item X13).
# Not loadable on the current netlist: it has no test_mode or scan_en ports.
# Two capture cases: at-speed (transition fault) at the functional 15.5 ns, and stuck-at at 50 ns.
set_case_analysis 1 [get_ports test_mode]
set_case_analysis 0 [get_ports scan_en]
create_clock -name clk -period 15.5 [get_ports clk]
# For stuck-at capture use: create_clock -name clk -period 50.0 [get_ports clk]
set_clock_uncertainty -setup 0.5  [get_clocks clk]
set_clock_uncertainty -hold  0.25 [get_clocks clk]
# Primary inputs and outputs are not captured by the tester in this mode.
set_false_path -from [get_ports {s_awaddr[*] s_awvalid s_wdata[*] s_wvalid s_bready s_araddr[*] s_arvalid s_rready}]
set_false_path -to   [all_outputs]
set_driving_cell -lib_cell sky130_fd_sc_hd__inv_2 -pin Y [all_inputs -no_clocks]
set_input_transition 0.15 [get_ports clk]
set_load 0.05 [all_outputs]
