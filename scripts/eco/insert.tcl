# General copy of eco_19ns/insert.tcl: the number of clk1 buffers comes from ECO_NCLK (make_eco_lists.py list prints it).
# strike 2 (6.1b), sourced inside the swap block of antenna_post_route.tcl, after the swaps and before detailed_placement
proc s2xy {it} { if {[catch {set r [$it getAvgXY]}]} { return {na na} }; if {[llength $r] == 3} { return [lrange $r 1 2] }; return $r }
proc s2conn {it n} { if {[catch {$it connect $n}]} { odb::dbITerm_connect $it $n } }
proc s2ins {b master name drvnet pits x y sig} {
  set i [odb::dbInst_create $b $master $name]; set nn [odb::dbNet_create $b ${name}_n]; $nn setSigType $sig
  foreach p $pits { $p disconnect; s2conn $p $nn }
  s2conn [$i findITerm A] $drvnet; s2conn [$i findITerm X] $nn
  $i setLocation [expr {int($x)}] [expr {int($y)}]; $i setPlacementStatus PLACED
  return $i
}
set s2b [ord::get_db_block]; set s2db [ord::get_db]; set s2u [$s2b getDbUnitsPerMicron]
set m12 [$s2db findMaster sky130_fd_sc_hd__buf_12]; set mc [$s2db findMaster sky130_fd_sc_hd__clkbuf_16]; set m8 [$s2db findMaster sky130_fd_sc_hd__buf_8]
foreach m [list $m12 $mc $m8] { if {$m eq "NULL" || $m eq ""} { say "STOP strike2 master missing"; exit 1 } }
set H [expr {5 * $s2u}]; set na 0; set nc 0; set rows {}
set f [open $::env(ECO_FAIL) r]; while {[gets $f l] >= 0} { if {[string length [string trim $l]]} { lappend rows [split $l "\t"] } }; close $f
foreach r $rows {
  lassign $r sl iname pin
  set mi [$s2b findInst $iname]; if {$mi eq "NULL" || $mi eq ""} { say "STOP strike2 no inst $iname"; exit 1 }
  set it [$mi findITerm $pin]; set n [$it getNet]; if {$n eq "NULL" || $n eq ""} { say "STOP strike2 no net on $iname/$pin"; exit 1 }
  lassign [s2xy $it] px py
  if {[string equal $pin clk1]} {
    set di ""; foreach t [$n getITerms] { if {[[$t getMTerm] getIoType] eq "OUTPUT"} { set di $t } }
    if {[string equal $di ""]} { say "STOP strike2 no clk1 driver"; exit 1 }
    lassign [s2xy $di] qx qy
    set i [s2ins $s2b $mc eco2_c$nc $n [list $it] [expr {($px+$qx)/2}] [expr {($py+$qy)/2}] CLOCK]; incr nc
    say "strike2 clk1 $iname driver [[$di getInst] getName] buffer [$i getName] at midpoint"
  } else {
    set bb [$mi getBBox]; set xl [$bb xMin]; set xh [$bb xMax]; set yl [$bb yMin]; set yh [$bb yMax]
    set w [$m12 getWidth]; set h [$m12 getHeight]
    set d [lsort -real -index 0 [list [list [expr {$px-$xl}] L] [list [expr {$xh-$px}] R] [list [expr {$py-$yl}] B] [list [expr {$yh-$py}] T]]]
    switch [lindex $d 0 1] { L { set x [expr {$xl-$H-$w}]; set y $py } R { set x [expr {$xh+$H}]; set y $py } B { set x $px; set y [expr {$yl-$H-$h}] } T { set x $px; set y [expr {$yh+$H}] } }
    s2ins $s2b $m12 eco2_a$na $n [list $it] $x $y SIGNAL; incr na
  }
}
if {$na == $::env(ECO_NADDR) && $nc == $::env(ECO_NCLK)} { say "strike2 inserted addr $na clk1 $nc" } else { say "STOP strike2 inserted addr $na clk1 $nc (want $::env(ECO_NADDR) $::env(ECO_NCLK))"; exit 1 }
set fi [$s2b findInst fanout2620]
if {$fi eq "NULL" || $fi eq ""} { say "strike2 fanout2620 not in this database (nothing to split)" } else {
  set n [[$fi findITerm X] getNet]; set anc {}; set dio {}
  foreach t [$n getITerms] {
    if {[[$t getMTerm] getIoType] eq "OUTPUT"} { continue }
    set mm [[[$t getInst] getMaster] getName]; lassign [s2xy $t] tx ty
    if {[string match *diode* $mm]} { lappend dio [list $t $tx $ty] } elseif {[string match *mux4* $mm]} { lappend anc [list $t $tx $ty] }
  }
  foreach a $anc { set cl([lindex $a 0]) [list [lindex $a 0]] }
  foreach d $dio { set best ""; set bd 1e18; foreach a $anc { set dd [expr {abs([lindex $a 1]-[lindex $d 1])+abs([lindex $a 2]-[lindex $d 2])}]; if {$dd < $bd} { set bd $dd; set best [lindex $a 0] } }; if {[string equal $best ""] == 0} { lappend cl($best) [lindex $d 0] } }
  set order {}; foreach a [lsort -real -index 1 $anc] { foreach t $cl([lindex $a 0]) { lappend order $t } }
  set groups {}; set g {}; foreach t $order { lappend g $t; if {[llength $g] == 10} { lappend groups $g; set g {} } }; if {[llength $g]} { lappend groups $g }
  set j 0
  foreach g $groups { set sx 0; set sy 0; foreach t $g { lassign [s2xy $t] tx ty; set sx [expr {$sx+$tx}]; set sy [expr {$sy+$ty}] }
    s2ins $s2b $m8 eco2_f$j $n $g [expr {$sx/[llength $g]}] [expr {$sy/[llength $g]}] SIGNAL; incr j }
  set c 0; foreach t [$n getITerms] { if {[[$t getMTerm] getIoType] eq "INPUT"} { incr c } }
  say "strike2 net2620: diodes [llength $dio] mux4 [llength $anc]; groups $j sizes [lmap g $groups {llength $g}]; driver fanout now $c"
}
global_connect
say "strike2 inserts done; floating power pins [floating]"
