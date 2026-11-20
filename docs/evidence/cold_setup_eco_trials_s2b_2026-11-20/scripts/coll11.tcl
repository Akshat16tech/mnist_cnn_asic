read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_sdc $::env(SDC)
set_propagated_clock [all_clocks]
set_wire_rc -signal -layer met2
set_wire_rc -clock -layer met5
set REGS {_29279_ _29444_ _29443_ _29439_ _29293_ _29440_}
set ef [open $::env(EDITS) w]
proc isbuf {i} { return [regexp {^(fanout|max_cap|wire)} $i] }
proc rs {tag} { foreach c $::REGS { set pe [find_timing_paths -from [get_cells $c] -path_delay max]; puts "RES $tag $c [format %.4f [get_property $pe slack]]" } }
proc collapse {c} {
  set pe [find_timing_paths -from [get_cells $c] -path_delay max]; set cells {}; set n 0
  foreach pt [get_property $pe points] { set p [get_property $pt pin]; if {[get_property $p direction] eq "output"} { lappend cells [get_full_name [get_cells -of_objects $p]] } }
  set run {}
  foreach x [concat $cells END] {
    if {[isbuf $x]} { lappend run $x; continue }
    if {[llength $run] >= 3} {
      set h [lindex $run 0]; set n1 [get_nets -of_objects [get_pins $h/X]]
      foreach bj [lrange $run 2 end] { set old [get_nets -of_objects [get_pins $bj/A]]; disconnect_pin $old $bj/A; connect_pin $n1 $bj/A; puts $::ef "$bj $h"; incr n }
      puts "COLLAPSE $c run [llength $run] head $h"
    }
    set run {}
  }
  return $n
}
puts "BEGIN c"
estimate_parasitics -placement; rs before
for {set r 1} {$r <= 3} {incr r} {
  set tot 0
  foreach c $REGS { estimate_parasitics -placement; incr tot [collapse $c] }
  puts "ROUND $r edits $tot"
  if {$tot == 0} break
}
close $ef
estimate_parasitics -placement; rs after
puts "END c"
exit
