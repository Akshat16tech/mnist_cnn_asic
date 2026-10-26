read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ss_100C_1v60.lib}
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib}
read_db {pnr/openlane/runs/p98_19ns_ring_c40h10_clk43/final/odb/mnist_cnn_top.odb}
read_spef {pnr/openlane/runs/p98_19ns_ring_c40h10_clk43/final/spef/max/mnist_cnn_top.max.spef}
read_sdc {pnr/openlane/runs/p98_19ns_ring_c40h10_clk43/final/sdc/mnist_cnn_top.sdc}
set_propagated_clock [all_clocks]
puts "loaded"; flush stdout
foreach pin {clkbuf_0_clk/A clkbuf_0_clk/X clkbuf_leaf_0_clk/A clkbuf_leaf_0_clk/X} {
  set p [get_pins $pin]; puts "pin $pin found [llength $p]"; flush stdout
  foreach prop {arrival_max_rise arrival_min_rise} { puts "  try $prop"; flush stdout; puts "  $pin $prop = [get_property $p $prop]"; flush stdout }
}
puts "== report_checks to clkbuf_0_clk/A"; flush stdout
report_checks -to [get_pins clkbuf_leaf_0_clk/A] -unconstrained -format full_clock_expanded -digits 4
exit
