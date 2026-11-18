source $::env(WI)/base.tcl
proc tslack {} { set p [find_timing_paths -from [get_cells _29279_] -to [get_cells _29723_] -path_delay max]; return [format %.4f [get_property $p slack]] }
proc wslack {} { set p [find_timing_paths -path_delay max -group_count 1 -sort_by_slack]; return [format %.4f [get_property [lindex $p 0] slack]] }
set db [ord::get_db]; set blk [[$db getChip] getBlock]
array set fill {}
foreach inst [$blk getInsts] {
  if {[regexp {__(fill|decap)_} [[$inst getMaster] getName]]} { set bb [$inst getBBox]; lappend fill([$bb yMin]) [list [$bb xMin] [$bb xMax]] }
}
proc room {i} {
  global fill blk
  set bb [[$blk findInst $i] getBBox]; set y [$bb yMin]; set x0 [$bb xMin]; set x1 [$bb xMax]
  if {[info exists fill($y)] == 0} { return 0 }
  set r $x1; set ch 1
  while {$ch} { set ch 0; foreach s $fill($y) { if {[lindex $s 0] == $r} { set r [lindex $s 1]; set ch 1 } } }
  set l $x0; set ch 1
  while {$ch} { set ch 0; foreach s $fill($y) { if {[lindex $s 1] == $l} { set l [lindex $s 0]; set ch 1 } } }
  return [expr {($r - $x1) + ($x0 - $l)}]
}
set insts [lsort -unique [split [string trim [read [open $::env(WI)/insts.txt]]] "\n"]]
set applied {}
puts "G base target [tslack] worst [wslack]"
for {set round 1} {$round <= 3} {incr round} {
  set best {}; set bestw [wslack]; set bestt [tslack]
  foreach i $insts {
    if {[lsearch $applied $i] >= 0} continue
    set orig [get_property [get_cells $i] ref_name]
    regsub {_[0-9]+$} $orig {} base
    set w0 [[$db findMaster $orig] getWidth]; set rm [room $i]
    foreach lc [get_lib_cells */${base}_*] {
      set c [get_property $lc name]
      if {$c == $orig} continue
      if {[regexp "^${base}_\[0-9\]+\$" $c] == 0} continue
      set m [$db findMaster $c]; if {$m == "NULL"} continue
      set dw [expr {[$m getWidth] - $w0}]
      if {$dw > $rm} { puts "G skip $i $c dw $dw room $rm"; continue }
      if {[catch {replace_cell [get_cells $i] $lc}]} continue
      set w [wslack]; set t [tslack]
      replace_cell [get_cells $i] [lindex [get_lib_cells */$orig] 0]
      if {$w > $bestw || ($w == $bestw && $t > $bestt)} { set bestw $w; set bestt $t; set best [list $i $orig $c $dw $rm] }
    }
  }
  if {[llength $best] == 0} { puts "G round $round no improving swap"; break }
  lassign $best i orig c dw rm
  replace_cell [get_cells $i] [lindex [get_lib_cells */$c] 0]
  lappend applied $i
  puts "G round $round $i $orig -> $c dw $dw room $rm target [tslack] worst [wslack]"
}
report_tns -digits 4
report_worst_slack -min -digits 4
