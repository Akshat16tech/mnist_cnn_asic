read_db $::env(ODB)
set b [ord::get_db_block]
set u [expr {double([$b getDefUnits])}]
set f [open $::env(OUT) w]
set seen [dict create]
set nb 0
set ns 0
proc ctr {i} {
  global u
  set r [$i getBBox]
  return [format "%.3f %.3f" [expr {([$r xMin] + [$r xMax]) / 2.0 / $u}] [expr {([$r yMin] + [$r yMax]) / 2.0 / $u}]]
}
proc is_buf {m} {
  set ni 0
  set no 0
  foreach mt [$m getMTerms] {
    if {[$mt getSigType] in {POWER GROUND}} { continue }
    set t [$mt getIoType]
    if {$t eq "INPUT"} { incr ni } elseif {$t eq "OUTPUT"} { incr no }
  }
  return [expr {$ni == 1 && $no == 1 && [$m isBlock] == 0}]
}
proc walk {net lvl} {
  global f seen nb ns
  foreach it [$net getITerms] {
    set mt [$it getMTerm]
    if {[$mt getIoType] ne "INPUT"} { continue }
    set i [$it getInst]
    set m [$i getMaster]
    if {[is_buf $m]} {
      set on NONE
      set fo 0
      set onet NULL
      foreach o [$i getITerms] { if {[[$o getMTerm] getIoType] eq "OUTPUT"} { set onet [$o getNet] } }
      if {$onet ne "NULL"} {
        set on [$onet getName]
        set fo [expr {[llength [$onet getITerms]] - 1 + [llength [$onet getBTerms]]}]
      }
      puts $f "B $lvl [$i getName] [$m getName] [ctr $i] [$net getName] $on $fo"
      incr nb
      if {$onet ne "NULL" && [dict exists $seen $on] == 0} {
        dict set seen $on 1
        walk $onet [expr {$lvl + 1}]
      }
    } else {
      puts $f "S $lvl [$i getName] [$mt getName] [$m getName] [ctr $i] [$net getName]"
      incr ns
    }
  }
}
set root [$b findNet $::env(CLK)]
dict set seen [$root getName] 1
walk $root 1
puts $f "END buffers $nb sinks $ns"
close $f
puts "TREE_DONE buffers $nb sinks $ns"
exit
