set srams {}
foreach i [get_cells *] { if {[string match sky130_sram* [get_property $i ref_name]]} { lappend srams $i } }
puts "RESULT sram_count [llength $srams]"
if {[catch {foreach l [get_libs *] { puts "RESULT lib [get_name $l]" }} e]} { puts "RESULT lib na $e" }
proc worst {minmax args} {
  set pe [find_timing_paths -path_delay $minmax {*}$args]
  if {[llength $pe] == 0} { return [list none - -] }
  set p [lindex $pe 0]
  foreach q $pe { if {[get_property $q slack] < [get_property $p slack]} { set p $q } }
  return [list [get_property $p slack] [get_full_name [get_property $p startpoint]] [get_full_name [get_property $p endpoint]]]
}
puts "RESULT setup_all [worst max]"
puts "RESULT hold_all [worst min]"
puts "RESULT setup_from_sram [worst max -from $srams]"
puts "RESULT hold_to_sram [worst min -to $srams]"
puts "RPT half"
report_checks -path_delay max -fall_from [lindex [all_clocks] 0] -rise_to [lindex [all_clocks] 0] -format full -digits 3
puts "RPT end"
