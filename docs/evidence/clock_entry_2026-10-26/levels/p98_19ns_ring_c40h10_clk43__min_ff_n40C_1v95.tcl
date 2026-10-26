read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ff_n40C_1v95.lib}
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib}
read_db {pnr/openlane/runs/p98_19ns_ring_c40h10_clk43/final/odb/mnist_cnn_top.odb}
read_spef {pnr/openlane/runs/p98_19ns_ring_c40h10_clk43/final/spef/min/mnist_cnn_top.min.spef}
read_sdc {pnr/openlane/runs/p98_19ns_ring_c40h10_clk43/final/sdc/mnist_cnn_top.sdc}
set_propagated_clock [all_clocks]
foreach p [get_pins -hierarchical clkbuf_*/A] { puts "L [get_full_name $p] [get_property $p arrival_max_rise] [get_property $p arrival_min_rise]" }
foreach p [get_pins -hierarchical clkbuf_*/X] { puts "X [get_full_name $p] [get_property $p arrival_max_rise] [get_property $p arrival_min_rise]" }
exit
