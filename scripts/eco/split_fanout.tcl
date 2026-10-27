# Split signal nets whose sink count is above ECO_SPLIT_MAX (default 16, the signoff
# set_max_fanout). Antenna diodes count as sinks in STA, so a net the resizer left at
# 10 loads can end above 16 once repair_antennas adds its diodes. Same method as
# the net2620 split in insert.tcl: each diode joins its nearest logic sink, sinks are
# taken in x order in groups of ECO_SPLIT_GROUP (default 10), and each group gets one
# buf_8 at its centroid, driven by the original net. Clock, power and macro-driven nets
# are left alone. Sourced before detailed_placement and global_route.
proc sfxy {it} { if {[catch {set r [$it getAvgXY]}]} { return {0 0} }; if {[llength $r] == 3} { return [lrange $r 1 2] }; return $r }
proc sfconn {it n} { if {[catch {$it connect $n}]} { odb::dbITerm_connect $it $n } }
set sfmax [expr {[info exists ::env(ECO_SPLIT_MAX)] ? $::env(ECO_SPLIT_MAX) : 16}]
set sfgrp [expr {[info exists ::env(ECO_SPLIT_GROUP)] ? $::env(ECO_SPLIT_GROUP) : 10}]
set sfb [ord::get_db_block]; set sfm [[ord::get_db] findMaster sky130_fd_sc_hd__buf_8]
if {$sfm eq "NULL" || $sfm eq ""} { say "STOP split: buf_8 master missing"; exit 1 }
set sfnets {}
foreach n [$sfb getNets] {
  if {[$n getSigType] ne "SIGNAL"} { continue }
  set drv ""; set sinks {}
  foreach t [$n getITerms] {
    set io [[$t getMTerm] getIoType]
    if {$io eq "OUTPUT"} { set drv $t } elseif {$io eq "INPUT"} { lappend sinks $t }
  }
  if {$drv eq "" || [llength $sinks] <= $sfmax} { continue }
  if {[[[$drv getInst] getMaster] getType] ne "CORE"} { continue }
  lappend sfnets [list $n $drv $sinks]
}
say "split: [llength $sfnets] signal nets above $sfmax sinks"
set sfk 0
foreach e $sfnets {
  lassign $e n drv sinks
  set dname [[$drv getInst] getName]; set anc {}; set dio {}
  foreach t $sinks {
    lassign [sfxy $t] tx ty
    if {[string match *diode* [[[$t getInst] getMaster] getName]]} { lappend dio [list $t $tx $ty] } else { lappend anc [list $t $tx $ty] }
  }
  if {[llength $anc] == 0} { say "STOP split: $dname net [$n getName] has only diodes"; exit 1 }
  foreach a $anc { set cl([lindex $a 0]) [list [lindex $a 0]] }
  foreach d $dio {
    set best ""; set bd 1e18
    foreach a $anc { set dd [expr {abs([lindex $a 1]-[lindex $d 1])+abs([lindex $a 2]-[lindex $d 2])}]; if {$dd < $bd} { set bd $dd; set best [lindex $a 0] } }
    lappend cl($best) [lindex $d 0]
  }
  set order {}; foreach a [lsort -real -index 1 $anc] { foreach t $cl([lindex $a 0]) { lappend order $t } }
  array unset cl
  set groups {}; set g {}
  foreach t $order { lappend g $t; if {[llength $g] >= $sfgrp} { lappend groups $g; set g {} } }
  if {[llength $g]} { lappend groups $g }
  set sizes {}
  foreach g $groups {
    set sx 0; set sy 0; foreach t $g { lassign [sfxy $t] tx ty; set sx [expr {$sx+$tx}]; set sy [expr {$sy+$ty}] }
    set bn eco_split_$sfk; incr sfk
    set i [odb::dbInst_create $sfb $sfm $bn]; set nn [odb::dbNet_create $sfb ${bn}_n]; $nn setSigType SIGNAL
    foreach t $g { $t disconnect; sfconn $t $nn }
    sfconn [$i findITerm A] $n; sfconn [$i findITerm X] $nn
    $i setLocation [expr {int($sx/[llength $g])}] [expr {int($sy/[llength $g])}]; $i setPlacementStatus PLACED
    lappend sizes [llength $g]
  }
  set c 0; foreach t [$n getITerms] { if {[[$t getMTerm] getIoType] eq "INPUT"} { incr c } }
  say "split: $dname net [$n getName] sinks [llength $sinks] (diodes [llength $dio]) -> buffers [llength $groups] sizes $sizes; driver fanout now $c"
}
say "split: $sfk buffers inserted"
