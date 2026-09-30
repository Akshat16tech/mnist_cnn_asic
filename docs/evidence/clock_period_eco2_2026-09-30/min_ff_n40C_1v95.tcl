read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ff_n40C_1v95.lib}
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib}
read_db {pnr/openlane/runs/so_ef854d9_eco2/final/odb/mnist_cnn_top.odb}
read_spef {pnr/openlane/runs/so_ef854d9_eco2/final/spef/min/mnist_cnn_top.min.spef}
read_sdc syn/constraints.sdc
set_propagated_clock [all_clocks]
set clk [lindex [all_clocks] 0]
puts "RESULT period [get_property $clk period]"
proc sl {tag pe} {
  if {[llength $pe] == 0} { puts "RESULT $tag none"; return }
  set p [lindex $pe 0]; foreach q $pe { if {[get_property $q slack] < [get_property $p slack]} { set p $q } }
  puts "NPE $tag [llength $pe]"
  puts "RESULT $tag [get_property $p slack] [get_full_name [get_property $p startpoint]] [get_full_name [get_property $p endpoint]]"
}
sl all [find_timing_paths -path_delay max]
sl rr  [find_timing_paths -path_delay max -rise_from $clk -rise_to $clk]
sl ff  [find_timing_paths -path_delay max -fall_from $clk -fall_to $clk]
sl fr  [find_timing_paths -path_delay max -fall_from $clk -rise_to $clk]
sl rf  [find_timing_paths -path_delay max -rise_from $clk -fall_to $clk]
sl in  [find_timing_paths -path_delay max -from [all_inputs]]
sl out [find_timing_paths -path_delay max -to [all_outputs]]
puts "MINP reg"; report_clock_min_period
puts "MINP ports"; report_clock_min_period -include_port_paths
exit
