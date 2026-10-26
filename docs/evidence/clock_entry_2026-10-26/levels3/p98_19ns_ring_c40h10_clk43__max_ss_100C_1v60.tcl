read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ss_100C_1v60.lib}
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib}
read_db {pnr/openlane/runs/p98_19ns_ring_c40h10_clk43/final/odb/mnist_cnn_top.odb}
read_spef {pnr/openlane/runs/p98_19ns_ring_c40h10_clk43/final/spef/max/mnist_cnn_top.max.spef}
read_sdc {pnr/openlane/runs/p98_19ns_ring_c40h10_clk43/final/sdc/mnist_cnn_top.sdc}
set_propagated_clock [all_clocks]
puts "WS"; report_worst_slack -max -digits 4
foreach c [get_cells clkbuf_*] { set n [get_full_name $c]; foreach pn {A X} { set p [get_pins -quiet $n/$pn]; if {[llength $p]} { puts "$pn $n [get_property $p arrival_max_rise] [get_property $p arrival_min_rise]" } } }
flush stdout
exit
