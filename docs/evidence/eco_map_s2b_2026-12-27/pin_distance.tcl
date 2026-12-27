read_db $::env(T_DB); set b [ord::get_db_block]; set u [$b getDbUnitsPerMicron]
set f [open $::env(T_SWAPS) r]; foreach {i m} [split [string trim [read $f]]] { set sw($i) 1 }; close $f
proc um {v} { global u; return [format %.2f [expr {double($v) / $u}]] }
set o [open cells.tsv w]; set d [$b getDieArea]
puts $o "die\tdie\t[um [$d xMin]]\t[um [$d yMin]]\t[um [$d xMax]]\t[um [$d yMax]]"
foreach i [$b getInsts] {
  set n [$i getName]; set m [[$i getMaster] getName]; set k ""
  if {[string match sky130_sram* $m]} { set k sram } elseif {[string match eco2_a* $n]} { set k pinbuf } elseif {[string match eco_s* $n]} { set k slewbuf } elseif {[info exists sw($n)]} { set k resized } elseif {[string match eco* $n]} { set k other }
  if {$k ne ""} { set x [$i getBBox]; puts $o "$k\t$n\t[um [$x xMin]]\t[um [$x yMin]]\t[um [$x xMax]]\t[um [$x yMax]]" }
}
close $o; set o [open dist.tsv w]; set k 0; set f [open $::env(T_LIST) r]
while {[gets $f l] >= 0} {
  lassign [split $l "\t"] sl inst pin; set g [lrange [[[$b findInst $inst] findITerm $pin] getAvgXY] end-1 end]; set x [[$b findInst eco2_a$k] getBBox]
  set dx [expr {abs(([$x xMin] + [$x xMax]) / 2.0 - [lindex $g 0])}]; set dy [expr {abs(([$x yMin] + [$x yMax]) / 2.0 - [lindex $g 1])}]
  puts $o "eco2_a$k\t$inst\t$pin\t[format %.2f [expr {($dx + $dy) / $u}]]"; incr k
}
close $o; puts "TCL DONE"; exit
