read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
set_propagated_clock [all_clocks]
proc loads {pin} { set n [get_nets -of_objects [get_pins $pin]]; return [get_pins -of_objects $n -filter direction==input] }
proc depth {pin} {
  set d 0; set p $pin
  while {$d < 10} {
    set nxt ""
    foreach l [loads $p] { set i [get_full_name [get_cells -of_objects $l]]; if {[regexp {^(fanout|max_cap|wire)} $i]} { set nxt "$i/X"; break } }
    if {$nxt eq ""} break
    incr d; set p $nxt
  }
  return $d
}
puts "BEGIN peel"
for {set k 1} {$k <= 15} {incr k} {
  set pe [find_timing_paths -path_delay max]
  set s [get_property $pe slack]
  if {$s >= 0} { puts "CLEAN after [expr {$k - 1}] registers, worst [format %.4f $s]"; break }
  set sp [get_property $pe startpoint]; set ep [get_full_name [get_property $pe endpoint]]
  if {[catch {set c [get_cells -of_objects $sp]}] || $c eq ""} { puts "PEEL $k port [get_full_name $sp] slack [format %.4f $s] end $ep"; set_false_path -from $sp; continue }
  set q [lindex [get_pins -of_objects $c -filter direction==output] 0]
  set qn [get_full_name [get_nets -of_objects $q]]
  puts "PEEL $k [get_full_name $c] [get_property $c ref_name] slack [format %.4f $s] qnet $qn depth [depth [get_full_name $q]] end $ep"
  report_tns -digits 4
  set_false_path -from $c
}
puts "END peel"
exit
