set_propagated_clock [all_clocks]
proc worst {minmax} {
  set pe [find_timing_paths -path_delay $minmax -group_path_count 1]
  if {[llength $pe] == 0} { return none }
  set w [get_property [lindex $pe 0] slack]
  foreach q $pe { if {[get_property $q slack] < $w} { set w [get_property $q slack] } }
  return $w
}
puts "VSTA setup [worst max]"
puts "VSTA hold [worst min]"
if {[info exists ::env(VSTA_SLEW)]} {
  foreach i [get_cells *] { if {[string match sky130_sram* [get_property $i ref_name]]} { puts "MSRAM [get_full_name $i]" } }
  puts "MSLEWCOUNT [sta::max_slew_violation_count]"
  report_check_types -max_slew -violators
}
exit
