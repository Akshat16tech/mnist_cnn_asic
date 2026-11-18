set unk {}
foreach p [get_pins -hierarchical *] {
  if {[get_property $p direction] ne "output"} { continue }
  set a [get_property $p activity]
  if {[lindex $a end] eq "unknown"} { lappend unk $p }
}
puts "unknown outputs [llength $unk]"
array set m {}
foreach p $unk {
  set r [get_property [get_cells -of_objects $p] ref_name]
  if {[info exists m($r)]} { incr m($r) } else { set m($r) 1 }
}
foreach r [lsort [array names m]] { puts "MASTER $r $m($r)" }
foreach p [lrange $unk 0 9] { puts "NAME [get_full_name $p]" }
puts "BRACKET as_run"; report_power -digits 6
set_power_activity -pins $unk -activity 0.0 -duty 0.5
puts "BRACKET zero"; report_power -digits 6
set_power_activity -pins $unk -activity 0.5 -duty 0.5
puts "BRACKET half"; report_power -digits 6
puts "TCL DONE"
