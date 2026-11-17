puts "CHECK check_setup begin"
check_setup -verbose
puts "CHECK check_setup end"
set n 0
foreach c [get_cells -hierarchical -filter "ref_name =~ sky130_sram_1kbyte*"] {
  foreach p [get_pins -of_objects $c -filter "direction == input"] {
    incr n
    set ps [find_timing_paths -to $p -path_delay min]
    if {[llength $ps]} { puts "HOLD [get_full_name $p] [format %.4f [get_property [lindex $ps 0] slack]]" } else { puts "HOLD [get_full_name $p] none" }
  }
}
puts "CHECK sram_input_pins $n"
