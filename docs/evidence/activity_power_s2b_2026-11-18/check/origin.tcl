set pins [get_pins -hierarchical *]
puts "pins [llength $pins]"
foreach p [lrange $pins 0 2] {
  set d [get_property $p direction]
  if {[catch {get_property $p activity} a]} { set a "ERR $a" }
  puts "sample [get_full_name $p] $d :: $a"
}
array set org {}
set err 0
foreach p $pins {
  if {[catch {get_property $p activity} a]} { incr err; continue }
  set k "[get_property $p direction] [lindex $a end]"
  if {[info exists org($k)]} { incr org($k) } else { set org($k) 1 }
}
puts "errors $err"
foreach k [lsort [array names org]] { puts "ORIGIN $k $org($k)" }
puts "TCL DONE"
