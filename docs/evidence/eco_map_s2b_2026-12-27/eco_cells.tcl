read_db $::env(T_DB); set b [ord::get_db_block]; set u [$b getDbUnitsPerMicron]
set f [open $::env(T_SWAPS) r]; foreach {i m} [split [string trim [read $f]]] { set sw($i) 1 }; close $f
set f [open slewswaps.txt r]; foreach i [split [string trim [read $f]] "\n"] { set ss($i) 1 }; close $f
proc um {v} { global u; return [format %.2f [expr {double($v) / $u}]] }
set o [open $::env(T_OUT) w]; set d [$b getDieArea]
puts $o "class\tname\tcell\txmin_um\tymin_um\txmax_um\tymax_um\tin_swaps\ndie\tdie\t-\t[um [$d xMin]]\t[um [$d yMin]]\t[um [$d xMax]]\t[um [$d yMax]]\t0"
foreach i [$b getInsts] {
  set n [$i getName]; set m [[$i getMaster] getName]; set k ""; set q [string map [list "\\" ""] $n]; set a [expr {[info exists sw($n)] || [info exists sw($q)]}]
  if {[string match sky130_sram* $m]} { set k sram } elseif {[string match eco2_a* $n]} { set k pinbuf } elseif {[string match eco_s* $n]} { set k slewbuf } elseif {[info exists ss($n)] || [info exists ss($q)]} { set k slewswap } elseif {$a} { set k resized } elseif {[string match eco* $n]} { set k other }
  if {$k ne ""} { set x [$i getBBox]; puts $o "$k\t$n\t$m\t[um [$x xMin]]\t[um [$x yMin]]\t[um [$x xMax]]\t[um [$x yMax]]\t$a" }
}
close $o; puts "TCL DONE"; exit
