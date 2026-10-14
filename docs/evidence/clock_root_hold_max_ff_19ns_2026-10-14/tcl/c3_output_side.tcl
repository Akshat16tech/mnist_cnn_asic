proc pv {p k} { if {[catch {set v [get_property $p $k]}]} { return NA }; return $v }
set d [get_pins clkbuf_0_clk/X]; set a [get_pins clkbuf_0_clk/A]; set n [get_nets -of_objects $d]
puts "C3 cell [get_property [get_cells clkbuf_0_clk] ref_name] net [get_full_name $n] loads [llength [get_pins -of_objects $n -filter "direction==input"]]"
foreach p [concat $a $d [get_pins -of_objects $n -filter "direction==input"]] {
  puts "C3PIN [get_full_name $p] [get_property [get_cells -of_objects $p] ref_name] arr_max_rise [pv $p arrival_max_rise] arr_min_rise [pv $p arrival_min_rise] slew_max_rise [pv $p slew_max_rise] slew_min_rise [pv $p slew_min_rise]"
}
puts "### REPORT_NET"; report_net -digits 4 [get_full_name $n]
puts "### MAX_SLEW_CHECK"; report_check_types -max_slew -violators
