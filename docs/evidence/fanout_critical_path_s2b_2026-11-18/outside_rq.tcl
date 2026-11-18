proc out {s} { puts $s; flush stdout }
proc qnet {pin} { set q "-"; catch { set c [get_cells -of_objects $pin]; set q [get_full_name [get_nets -of_objects [get_pins [get_full_name $c]/Q]]] }; return $q }
set pes [find_timing_paths -path_delay max -group_count 3000 -endpoint_count 1 -sort_by_slack]
out "paths [llength $pes]"
set n 0; set shown 0; set rq 0
foreach pe $pes {
  incr n
  set ep [get_property $pe endpoint]; set sp [get_property $pe startpoint]
  set eq [qnet $ep]; set sq [qnet $sp]
  if {[string match "*rq_*" $eq] == 1} { incr rq; continue }
  if {$shown < 6} { out [format "OUT rank %d slack %.4f %s (%s) -> %s (%s)" $n [get_property $pe slack] [get_full_name $sp] $sq [get_full_name $ep] $eq]; incr shown }
}
out "endpoints in rq_* among the first $n: $rq"
out "STAGE done"
