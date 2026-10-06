set_propagated_clock [all_clocks]
proc ws {mm} {
  if {[catch {set w [sta::worst_slack -$mm]}]} { report_worst_slack -$mm -digits 4; return see_report }
  return $w
}
puts "VSTA setup [ws max]"
puts "VSTA hold [ws min]"
if {[info exists ::env(VSTA_SLEW)]} {
  foreach i [get_cells *] { if {[string match sky130_sram* [get_property $i ref_name]]} { puts "MSRAM [get_full_name $i]" } }
  report_check_types -max_slew -violators
}
exit
