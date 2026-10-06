set block [ord::get_db_block]
puts "MDBU [$block getDefUnits]"
foreach bt [$block getBTerms] {
  set n [$bt getNet]; if {$n eq "NULL" || $n eq ""} { continue }
  set st [$n getSigType]; if {$st eq "POWER" || $st eq "GROUND"} { continue }
  set len -1; set w [$n getWire]
  if {$w ne "NULL" && $w ne ""} { if {[catch {set len [$w getLength]}]} { set len -2 } }
  set x na; set y na
  if {[catch {set b [$bt getBBox]; set x [expr {([$b xMin] + [$b xMax]) / 2}]; set y [expr {([$b yMin] + [$b yMax]) / 2}]}]} { set x na }
  puts "MIO [$bt getName] [$n getName] $x $y $len [llength [$n getITerms]]"
}
