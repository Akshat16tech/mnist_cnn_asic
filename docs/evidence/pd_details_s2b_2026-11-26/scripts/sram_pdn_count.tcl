read_db $::env(ODB)
set blk [ord::get_db_block]; set dbu [$blk getDbUnitsPerMicron]; set h [expr {int(10.5 * $dbu)}]
proc ov {a0 a1 b0 b1} { expr {$a0 < $b1 && $b0 < $a1} }
foreach inst [$blk getInsts] {
  if {[string match *sram* [[$inst getMaster] getName]] == 0} { continue }
  set b [$inst getBBox]; set x0 [$b xMin]; set y0 [$b yMin]; set x1 [$b xMax]; set y1 [$b yMax]
  foreach net [$blk getNets] {
    set t [$net getSigType]; if {$t ne "POWER" && $t ne "GROUND"} { continue }
    array unset v; set m4x 0; set m4s 0; set m5x 0
    foreach sw [$net getSWires] { foreach s [$sw getWires] {
      set a0 [$s xMin]; set b0 [$s yMin]; set a1 [$s xMax]; set b1 [$s yMax]
      if {[$s isVia]} {
        set cx [expr {($a0 + $a1) / 2}]; set cy [expr {($b0 + $b1) / 2}]
        if {$cx > $x0 - $h && $cx < $x1 + $h && $cy > $y0 - $h && $cy < $y1 + $h} {
          set tv [$s getTechVia]
          if {$tv eq "NULL" || $tv eq ""} { set bl [[[$s getBlockVia] getBottomLayer] getName] } else { set bl [[$tv getBottomLayer] getName] }
          if {$cx > $x0 && $cx < $x1 && $cy > $y0 && $cy < $y1} { set k ${bl}_in } else { set k ${bl}_halo }
          if {[info exists v($k)]} { incr v($k) } else { set v($k) 1 }
        }
        continue
      }
      set ln [[$s getTechLayer] getName]
      if {$ln eq "met4" && [ov $a0 $a1 $x0 $x1]} {
        if {[ov $b0 $b1 $y0 $y1]} { incr m4x } elseif {($b1 > $y0 - $h && $b1 <= $y0) || ($b0 >= $y1 && $b0 < $y1 + $h)} { incr m4s }
      }
      if {$ln eq "met5" && [ov $b0 $b1 $y0 $y1] && [ov $a0 $a1 $x0 $x1]} { incr m5x }
    } }
    puts "SRAM [$inst getName] [$net getName] vias [lsort -stride 2 [array get v]] met4_cross $m4x met4_stop_in_halo $m4s met5_cross $m5x"
  }
}
puts "PDN_COUNT_DONE"
exit
