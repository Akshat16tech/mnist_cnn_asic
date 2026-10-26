read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ss_100C_1v60.lib}
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib}
read_db {pnr/openlane/runs/p98_19ns_ring_c40h10_clk43/final/odb/mnist_cnn_top.odb}
read_spef {pnr/openlane/runs/p98_19ns_ring_c40h10_clk43/final/spef/max/mnist_cnn_top.max.spef}
read_sdc {pnr/openlane/runs/p98_19ns_ring_c40h10_clk43/final/sdc/mnist_cnn_top.sdc}
set_propagated_clock [all_clocks]
if {[catch {set x [get_cells clkbuf_*]} e]} { puts "PAT 0 ERR $e" } else { puts "PAT 0 [llength $x] [get_full_name [lindex $x 0]]" }
if {[catch {set x [get_cells -hierarchical clkbuf_*]} e]} { puts "PAT 1 ERR $e" } else { puts "PAT 1 [llength $x] [get_full_name [lindex $x 0]]" }
if {[catch {set x [get_cells *clkbuf*]} e]} { puts "PAT 2 ERR $e" } else { puts "PAT 2 [llength $x] [get_full_name [lindex $x 0]]" }
if {[catch {set x [get_pins clkbuf_*/A]} e]} { puts "PAT 3 ERR $e" } else { puts "PAT 3 [llength $x] [get_full_name [lindex $x 0]]" }
if {[catch {set x [get_pins -of_objects [get_nets clk]]} e]} { puts "PAT 4 ERR $e" } else { puts "PAT 4 [llength $x] [get_full_name [lindex $x 0]]" }
exit
