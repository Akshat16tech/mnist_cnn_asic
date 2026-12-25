proc blk {} { return [[[ord::get_db] getChip] getBlock] }
proc say {name} {
  set bare 0
  foreach n [[blk] getNets] { if {[$n getSigType] in {SIGNAL CLOCK} && [llength [$n getITerms]] > 1 && [$n getWire] eq "NULL"} { incr bare } }
  puts "STATE $name: cells [llength [[blk] getInsts]], signal nets with no wire $bare"
  puts "HOLD $name:"; report_worst_slack -min -digits 4
  puts "SETUP $name:"; report_worst_slack -max -digits 4
}
proc go {name args} { puts "TRY $name: $args"; if {[catch {uplevel #0 $args} m]} { puts "STOPPED $name: $m"; return 0 }; puts "RAN $name"; return 1 }
proc places {} { set d [dict create]; foreach i [[blk] getInsts] { dict set d [$i getName] "[$i getLocation] [$i getOrient]" }; return $d }
read_liberty $::env(T_LIB); read_liberty $::env(T_SRAM); read_db in.odb; read_spef in.spef; read_sdc $::env(T_SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
say before; set old [places]
go repair repair_timing -hold -hold_margin $::env(T_MARGIN) -verbose
foreach i [[blk] getInsts] { if {![dict exists $old [$i getName]]} { puts "NEW [$i getName] [[$i getMaster] getName] at [$i getLocation]" } }
if {$::env(T_RUN) eq "C"} { foreach i [[blk] getInsts] { if {[regexp {__(fill|decap)_} [[$i getMaster] getName]]} { odb::dbInst_destroy $i } }; puts "cells without fillers [llength [[blk] getInsts]]" }
set placed [go dplace detailed_placement]
set legal [go check check_placement -verbose]
set new [places]; set moved {}; set far 0; array unset nets
dict for {n p} $old {
  if {![dict exists $new $n] || [dict get $new $n] eq $p} { continue }
  lappend moved $n; foreach {x y o} $p {}; foreach {u v q} [dict get $new $n] {}
  set s [expr {abs($u - $x) + abs($v - $y)}]; if {$s > $far} { set far $s }
  foreach t [[[blk] findInst $n] getITerms] { set w [$t getNet]; if {$w ne "NULL" && [$w getSigType] in {SIGNAL CLOCK}} { set nets([$w getName]) 1 } }
}
puts "MOVED [llength $moved] old cells, farthest [expr {$far / double([[blk] getDbUnitsPerMicron])}] um, [array size nets] signal nets touch them: [lrange $moved 0 9]"
go spef read_spef in.spef
puts "ANNOTATION:"; go annotation report_parasitic_annotation
say after
puts "OUTCOME placement ran $placed, check_placement passed $legal"
go save write_db out_$::env(T_RUN).odb
puts "TCL DONE"
