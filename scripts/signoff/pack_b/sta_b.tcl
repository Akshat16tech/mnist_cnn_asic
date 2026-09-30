# Sourced by run.sh after the design, parasitics and SDC are loaded. Needs globals C (corner) and O (out dir).
puts "RESULT ws setup [format %.4f [expr {[sta::worst_slack_cmd max]*1e9}]] hold [format %.4f [expr {[sta::worst_slack_cmd min]*1e9}]]"
foreach {k cmd} {skew_setup {report_clock_skew -setup -digits 4} skew_hold {report_clock_skew -hold -digits 4} latency {report_clock_latency -digits 4} min_period {report_clock_min_period}} {
  if {[catch {eval $cmd > $O/${k}_$C.rpt} e]} { puts "RESULT $k ERROR $e" }
}
set sync {}
foreach i [get_cells *] { if {[string match sky130_fd_sc_hd__dfstp* [get_property $i ref_name]]} { foreach p [get_pins -of_objects $i] { if {[string match */CLK [get_full_name $p]]} { lappend sync $p } } } }
puts "RESULT sync_clk_pins [llength $sync]"
if {$C == "max_ss_100C_1v60"} {
  report_checks -path_delay max -fields {slew cap input_pins fanout} -digits 3 > $O/worst_setup_$C.rpt
  if {[llength $sync]} { report_checks -path_delay max -from $sync -fields {slew cap input_pins fanout} -digits 3 > $O/sync_setup_$C.rpt }
}
if {$C == "max_ff_n40C_1v95" || $C == "min_ff_n40C_1v95"} {
  report_checks -path_delay min -fields {slew cap input_pins fanout} -digits 3 > $O/worst_hold_$C.rpt
  if {[llength $sync]} { report_checks -path_delay min -from $sync -fields {slew cap input_pins fanout} -digits 3 > $O/sync_hold_$C.rpt }
}
