read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ss_100C_1v60.lib}
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib}
read_db {pnr/openlane/runs/so_ef854d9_eco2/final/odb/mnist_cnn_top.odb}
read_spef {pnr/openlane/runs/so_ef854d9_eco2/final/spef/max/mnist_cnn_top.max.spef}
read_sdc syn/constraints.sdc
set_propagated_clock [all_clocks]
set clk [lindex [all_clocks] 0]
set clk [lindex [all_clocks] 0]
puts "PATH1 worst same-edge path, max_ss"
report_checks -path_delay max -to [get_pins _42816_/D] -format full -fields {fanout net} -digits 3
puts "PATH2 worst half-cycle SRAM path, max_ss"
report_checks -path_delay max -fall_from $clk -rise_to $clk -format full -fields {fanout net} -digits 3
exit
