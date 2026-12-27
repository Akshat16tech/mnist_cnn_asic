set L $::env(HOME)/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref
read_liberty $L/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__$::env(PVT).lib
read_liberty $L/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib
read_db $::env(RUN)/final/odb/mnist_cnn_top.odb
read_spef $::env(RUN)/final/spef/$::env(RC)/mnist_cnn_top.$::env(RC).spef
read_sdc $::env(SDC)
set_propagated_clock [get_clocks clk]
puts "BEGIN out_hold"
report_checks -path_delay min -to [all_outputs] -format full_clock_expanded -digits 4
puts "BEGIN out_setup"
report_checks -path_delay max -to [all_outputs] -format full_clock_expanded -digits 4
puts "BEGIN in_hold"
report_checks -path_delay min -from [all_inputs -no_clocks] -format full_clock_expanded -digits 4
puts "BEGIN in_setup"
report_checks -path_delay max -from [all_inputs -no_clocks] -format full_clock_expanded -digits 4
puts "END"
