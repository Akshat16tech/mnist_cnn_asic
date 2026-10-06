set_propagated_clock [all_clocks]
set srams {}
foreach i [get_cells *] { if {[string match sky130_sram* [get_property $i ref_name]]} { lappend srams $i } }
puts "NSRAM [llength $srams]"
foreach i $srams {
  set n [get_full_name $i]; set ck0 {}; set ck1 {}; set ins {}
  foreach p [get_pins -of_objects $i] {
    set pn [get_full_name $p]
    if {[string match */clk0 $pn]} { set ck0 $p } elseif {[string match */clk1 $pn]} { set ck1 $p } elseif {[string match */addr* $pn] || [string match */din* $pn] || [string match */csb* $pn] || [string match */web* $pn]} { lappend ins $p }
  }
  puts "NPINS $n inputs [llength $ins]"
  foreach {pt ck} [list p0 $ck0 p1 $ck1] {
    puts "RPT $n $pt read_setup"; report_checks -path_delay max -from $ck -format full -digits 3
    puts "RPT $n $pt read_hold"; report_checks -path_delay min -from $ck -format full -digits 3
  }
  puts "RPT $n in into_setup"; report_checks -path_delay max -to $ins -format full -digits 3
  puts "RPT $n in into_hold"; report_checks -path_delay min -to $ins -format full -digits 3
}
puts "RPT worst fr half_cycle"; report_checks -path_delay max -fall_from [lindex [all_clocks] 0] -rise_to [lindex [all_clocks] 0] -format full -digits 3
puts "RPT worst all setup"; report_checks -path_delay max -format full -digits 3
puts "DONE"
exit
