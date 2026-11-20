# Test-mode SDC sketch, shift mode, for a scan version of mnist_cnn_top (RTL item X13).
# Not loadable on the current netlist: it has no test_mode, scan_en, scan_in or scan_out ports.
# Assumption: tester shift clock 50 ns (20 MHz) on the functional clk pin; one chain shown.
set_case_analysis 1 [get_ports test_mode]
set_case_analysis 1 [get_ports scan_en]
create_clock -name clk -period 50.0 [get_ports clk]
set_clock_uncertainty -setup 0.5  [get_clocks clk]
set_clock_uncertainty -hold  0.25 [get_clocks clk]
set_input_delay  -max 10.0 -clock clk [get_ports {scan_in[*]}]
set_input_delay  -min 1.0  -clock clk [get_ports {scan_in[*]}]
set_output_delay -max 10.0 -clock clk [get_ports {scan_out[*]}]
set_output_delay -min 0.0  -clock clk [get_ports {scan_out[*]}]
# Functional host ports are held by the tester during shift.
set_false_path -from [get_ports {s_awaddr[*] s_awvalid s_wdata[*] s_wvalid s_bready s_araddr[*] s_arvalid s_rready}]
set_false_path -to   [get_ports {s_awready s_wready s_bvalid s_bresp[*] s_arready s_rvalid s_rdata[*] s_rresp[*]}]
# SRAM macros are not on the chain; their ports are bypassed or held by MBIST collars in test mode.
set_driving_cell -lib_cell sky130_fd_sc_hd__inv_2 -pin Y [all_inputs -no_clocks]
set_input_transition 0.15 [get_ports clk]
set_load 0.05 [all_outputs]
# Hold on the chain is the check that matters here: lockup latches between clock-tree branches.
