read_db $::env(ODB)
set b [ord::get_db_block]; set dbu [$b getDbUnitsPerMicron]; set h [expr {10 * $dbu}]
set ca [$b getCoreArea]; set core_um2 [expr {double([$ca dx]) * [$ca dy] / $dbu / $dbu}]
set srams {}
foreach i [$b getInsts] { if {[string match *sram* [[$i getMaster] getName]]} { set bb [$i getBBox]; lappend srams [list [$bb xMin] [$bb yMin] [$bb xMax] [$bb yMax]] } }
puts "core_um2 [format %.1f $core_um2] srams [llength $srams]"
foreach nn {VDD VSS} {
  set net [$b findNet $nn]
  foreach sw [$net getSWires] { foreach w [$sw getWires] {
    set cx [expr {([$w xMin] + [$w xMax]) / 2}]; set cy [expr {([$w yMin] + [$w yMax]) / 2}]
    set where away
    foreach s $srams { lassign $s x0 y0 x1 y1
      if {$cx >= $x0 && $cx <= $x1 && $cy >= $y0 && $cy <= $y1} { set where on_sram; break }
      if {$cx >= $x0 - $h && $cx <= $x1 + $h && $cy >= $y0 - $h && $cy <= $y1 + $h} { set where in_halo } }
    if {[$w isVia]} {
      set v [$w getBlockVia]; if {$v eq "NULL"} { set v [$w getTechVia] }
      set k "VIA $nn [$v getName] $where"
      if {[info exists C($k)]} { incr C($k) } else { set C($k) 1 }
    } else {
      set k "WIRE $nn [[$w getTechLayer] getName]"
      set a [expr {double([$w getDX]) * [$w getDY] / $dbu / $dbu}]
      if {[info exists A($k)]} { set A($k) [expr {$A($k) + $a}]; incr N($k) } else { set A($k) $a; set N($k) 1 }
    } } }
}
foreach k [lsort [array names A]] { puts "$k shapes $N($k) area_um2 [format %.1f $A($k)] core_share_pct [format %.3f [expr {100.0 * $A($k) / $core_um2}]]" }
foreach k [lsort [array names C]] { puts "$k $C($k)" }
puts "TCL DONE"
