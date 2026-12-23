proc slk {args} {
  if {![catch {find_timing_paths {*}$args -group_count 1 -endpoint_count 1 -sort_by_slack} e] && [llength $e] > 0} {
    if {![catch {format %.4f [get_property [lindex $e 0] slack]} v]} { return $v }
  }
  set t ""
  if {[catch {with_output_to_variable t [concat [list report_checks] $args [list -format full -digits 4]]} e]} { return "ERROR $e" }
  if {[regexp {(-?[0-9]+\.[0-9]+)\s+slack} $t all s]} { return $s }
  return none
}
proc ports {tag} {
  foreach d {max min} {
    puts "RWS $tag $d"; report_worst_slack -$d -digits 4
    foreach p [all_inputs -no_clocks] { puts "PORT $tag in $d [get_full_name $p] [slk -path_delay $d -from $p]" }
    foreach p [all_outputs] { puts "PORT $tag out $d [get_full_name $p] [slk -path_delay $d -to $p]" }
  }
}
