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
puts "RESULT setup_to_sram [worst max -to $srams]"
puts "RESULT hold_from_sram [worst min -from $srams]"
puts "RESULT hold_to_sram [worst min -to $srams]"
if {[catch {puts "RESULT max_slew_viol [sta::max_slew_violation_count]"}]} { puts "RESULT max_slew_viol na" }
if {[catch {puts "RESULT max_cap_viol [sta::max_capacitance_violation_count]"}]} { puts "RESULT max_cap_viol na" }
