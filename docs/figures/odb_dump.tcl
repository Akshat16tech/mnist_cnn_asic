read_db $::env(ODB)
set b [ord::get_db_block]
set f [open $::env(OUT) w]
set d [$b getDieArea]
set c [$b getCoreArea]
puts $f "UNITS [$b getDefUnits]"
puts $f "DIE [$d xMin] [$d yMin] [$d xMax] [$d yMax]"
puts $f "CORE [$c xMin] [$c yMin] [$c xMax] [$c yMax]"
set ni 0
set nt 0
foreach i [$b getInsts] {
  set m [$i getMaster]
  set bb [$i getBBox]
  puts $f "I [$i getName] [$m getName] [$i getPlacementStatus] [$i getOrient] [$bb xMin] [$bb yMin] [$bb xMax] [$bb yMax]"
  incr ni
  set blk [$m isBlock]
  foreach it [$i getITerms] {
    set n [$it getNet]
    set mt [[$it getMTerm] getName]
    if {$n ne "NULL"} {
      set nn [$n getName]
      if {$nn eq "VDD" || $nn eq "VSS"} { puts $f "T [$i getName] $mt $nn"; incr nt }
    }
    if {$blk} { set r [$it getBBox]; puts $f "P [$i getName] $mt [$r xMin] [$r yMin] [$r xMax] [$r yMax]" }
  }
}
puts $f "END insts $ni power_terms $nt"
close $f
puts "DUMP_DONE insts $ni power_terms $nt"
exit
