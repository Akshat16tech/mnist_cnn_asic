read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__tt_025C_1v80.lib}
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib}
read_db {pnr/openlane/runs/p98_19ns_ring_c40h10_clk43/final/odb/mnist_cnn_top.odb}
read_spef {pnr/openlane/runs/p98_19ns_ring_c40h10_clk43/final/spef/min/mnist_cnn_top.min.spef}
read_sdc {pnr/openlane/runs/p98_19ns_ring_c40h10_clk43/final/sdc/mnist_cnn_top.sdc}
set_propagated_clock [all_clocks]
puts "WS_SETUP"; report_worst_slack -max -digits 4
puts "WS_HOLD"; report_worst_slack -min -digits 4
set f [open {/home/ak_4682/clk21_p98pre_2026-10-26/p98_19ns_ring_c40h10_clk43__min_tt_025C_1v80.sinks} w]
foreach p [get_pins -hierarchical */CLK] { puts $f "F [get_full_name $p] [get_property $p arrival_max_rise] [get_property $p arrival_min_rise]" }
foreach p [concat [get_pins -hierarchical */clk0] [get_pins -hierarchical */clk1]] { puts $f "S [get_full_name $p] [get_property $p arrival_max_rise] [get_property $p arrival_min_rise] [get_property $p arrival_max_fall] [get_property $p arrival_min_fall]" }
close $f
puts "SKEW_SETUP"; report_clock_skew -setup -digits 4
puts "SKEW_HOLD"; report_clock_skew -hold -digits 4
puts "LATENCY"; if {[catch {report_clock_latency -digits 4} e]} { puts "LAT ERR $e" }
puts "END_LATENCY"
set ins [all_inputs -no_clocks]
report_checks -from $ins -path_delay min -format full_clock_expanded -digits 4 > {/home/ak_4682/clk21_p98pre_2026-10-26/p98_19ns_ring_c40h10_clk43__min_tt_025C_1v80.inhold}
report_checks -from $ins -path_delay max -format full_clock_expanded -digits 4 > {/home/ak_4682/clk21_p98pre_2026-10-26/p98_19ns_ring_c40h10_clk43__min_tt_025C_1v80.insetup}
exit
