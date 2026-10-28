# Slew and SRAM-clock ECO, v3. Changes from v2 (p119, 10-28): a net row now upsizes its driver to the largest
# size of the same cell (a2111oi_1 -> a2111oi_4) and only buffers when no larger size exists; v2's buf_12 behind
# a weak a2111oi_1 made that net slower (0.795 -> 1.099 ns).
# Sourced by antenna_post_route.tcl after split_fanout.tcl, before detailed_placement and global_route.
# ECO_SLEW_TSV is the output of slewfix_v1.py: kind inst pin worst_slew_ns limit_ns corner.
#   sram: one buf_12 just outside the macro edge nearest the pin, 5 um off the edge (as insert.tcl did
#         for p63's address pins); only that pin moves to the buffer output.
#   sramclk: one clkbuf_16 just outside the macro edge next to an SRAM clock pin, on a CLOCK net. The long
#         clock wire then ends at the clkbuf input, not at the 0.222 um2 SRAM clock gate, so repair_antennas
#         no longer piles diodes on the clock net (t1575: 11 diodes on clknet_5_2__leaf_clk, fanout 18 > 16).
#   net:  driver swapped to its largest size if one exists (no new cell); otherwise one buf_12 next to the driver; every sink of the net, antenna diodes included, moves to
#         the buffer output. Several rows on one net give one buffer. Clock nets stop the script.
# The buffer count is added to sfk so the placement and GRT block of antenna_post_route.tcl runs.
proc sbxy {it} { if {[catch {set r [$it getAvgXY]}]} { return {na na} }; if {[llength $r] == 3} { return [lrange $r 1 2] }; return $r }
proc sbconn {it n} { if {[catch {$it connect $n}]} { odb::dbITerm_connect $it $n } }
proc sbfind {b name} {
  set i [$b findInst $name]
  if {$i eq "NULL" || $i eq ""} { set i [$b findInst [string map [list "\[" "\\\[" "\]" "\\\]"] $name]] }
  return $i
}
proc sbnew {b m name drvnet sinks x y {sig SIGNAL}} {
  set i [odb::dbInst_create $b $m $name]; set nn [odb::dbNet_create $b ${name}_n]; $nn setSigType $sig
  foreach p $sinks { $p disconnect; sbconn $p $nn }
  sbconn [$i findITerm A] $drvnet; sbconn [$i findITerm X] $nn
  $i setLocation [expr {int($x)}] [expr {int($y)}]; $i setPlacementStatus PLACED
  return $i
}
if {![info exists ::env(ECO_SLEW_TSV)] || ![file exists $::env(ECO_SLEW_TSV)]} { say "STOP slew: ECO_SLEW_TSV missing"; exit 1 }
set sbb [ord::get_db_block]; set sbu [$sbb getDbUnitsPerMicron]
set sbm [[ord::get_db] findMaster sky130_fd_sc_hd__buf_12]
if {$sbm eq "NULL" || $sbm eq ""} { say "STOP slew: buf_12 master missing"; exit 1 }
set sbc [[ord::get_db] findMaster sky130_fd_sc_hd__clkbuf_16]
if {$sbc eq "NULL" || $sbc eq ""} { say "STOP slew: clkbuf_16 master missing"; exit 1 }
set sbH [expr {5 * $sbu}]; set sbw [$sbm getWidth]; set sbh [$sbm getHeight]
set f [open $::env(ECO_SLEW_TSV) r]; gets $f sbhdr
if {$sbhdr ne "kind\tinst\tpin\tworst_slew_ns\tlimit_ns\tcorner"} { say "STOP slew: header is not kind/inst/pin/worst_slew_ns/limit_ns/corner"; exit 1 }
set sbrows {}; while {[gets $f l] >= 0} { if {[string length [string trim $l]]} { lappend sbrows [split $l "\t"] } }; close $f
if {[llength $sbrows] == 0} { say "STOP slew: $::env(ECO_SLEW_TSV) has no rows"; exit 1 }
# Pass 1 resolves every row's net before anything changes, so later rows of a buffered net still see
# the original net (otherwise a diode row would buffer the new net a second time).
set sbres {}
foreach r $sbrows {
  lassign $r kind iname pin sl lim cor
  set mi [sbfind $sbb $iname]; if {$mi eq "NULL" || $mi eq ""} { say "STOP slew: no inst $iname"; exit 1 }
  set it [$mi findITerm $pin]; if {$it eq "NULL" || $it eq ""} { say "STOP slew: no pin $iname/$pin"; exit 1 }
  set n [$it getNet]; if {$n eq "NULL" || $n eq ""} { say "STOP slew: no net on $iname/$pin"; exit 1 }
  set want [expr {$kind eq "sramclk" ? "CLOCK" : "SIGNAL"}]
  if {[$n getSigType] ne $want} { say "STOP slew: $kind row $iname/$pin is on [$n getSigType] net [$n getName], want $want"; exit 1 }
  lappend sbres [list $kind $iname $pin $sl $cor $mi $it $n]
}
set sbn 0; set sbns 0; set sbnn 0; set sbnc 0; set sbnw 0; set sbdone {}
foreach r $sbres {
  lassign $r kind iname pin sl cor mi it n
  set name eco_s$sbn
  if {$kind eq "sram" || $kind eq "sramclk"} {
    set m [expr {$kind eq "sram" ? $sbm : $sbc}]; set mw [$m getWidth]; set mh [$m getHeight]
    lassign [sbxy $it] px py; if {$px eq "na"} { say "STOP slew: no position for $iname/$pin"; exit 1 }
    set bb [$mi getBBox]; set xl [$bb xMin]; set xh [$bb xMax]; set yl [$bb yMin]; set yh [$bb yMax]
    set d [lsort -real -index 0 [list [list [expr {$px-$xl}] L] [list [expr {$xh-$px}] R] [list [expr {$py-$yl}] B] [list [expr {$yh-$py}] T]]]
    switch [lindex $d 0 1] { L { set x [expr {$xl-$sbH-$mw}]; set y $py } R { set x [expr {$xh+$sbH}]; set y $py } B { set x $px; set y [expr {$yl-$sbH-$mh}] } T { set x $px; set y [expr {$yh+$sbH}] } }
    if {$kind eq "sram"} { sbnew $sbb $m $name $n [list $it] $x $y; incr sbns } else { sbnew $sbb $m $name $n [list $it] $x $y CLOCK; incr sbnc }
    say "slew $kind $iname/$pin ($sl at $cor) on [$n getName]: $name ([$m getName]) at edge [lindex $d 0 1]"
  } elseif {$kind eq "net"} {
    if {[lsearch -exact $sbdone [$n getName]] >= 0} { say "slew net $iname/$pin: [$n getName] already handled"; continue }
    set drv ""; set sinks {}
    foreach t [$n getITerms] { if {[[$t getMTerm] getIoType] eq "OUTPUT"} { set drv $t } else { lappend sinks $t } }
    if {$drv eq ""} { say "STOP slew: [$n getName] has no instance driver"; exit 1 }
    set di [$drv getInst]; set dm [[$di getMaster] getName]; set big ""
    if {[regexp {^(sky130_fd_sc_hd__\w+?)_(\d+)$} $dm -> base sz]} {
      foreach s2 {16 12 8 6 4 2} { if {$s2 > $sz} { set mm [[ord::get_db] findMaster ${base}_$s2]; if {$mm ne "NULL" && $mm ne ""} { set big $mm; break } } }
    }
    lappend sbdone [$n getName]
    if {$big ne ""} {
      $di swapMaster $big; incr sbnw
      say "slew net [$n getName] driver [$di getName] $dm -> [$big getName] from row $iname/$pin ($sl ns at $cor)"
    } else {
      if {[llength $sinks] == 0} { say "STOP slew: [$n getName] has no instance sinks"; exit 1 }
      set db [$di getBBox]
      sbnew $sbb $sbm $name $n $sinks [expr {[$db xMax] + $sbu}] [$db yMin]; incr sbnn
      say "slew net [$n getName] driver [$di getName] ($dm, no larger size) from row $iname/$pin ($sl ns at $cor): $name next to the driver, [llength $sinks] sinks moved"
    }
  } else { say "STOP slew: unknown kind $kind"; exit 1 }
  incr sbn
}
set sfk [expr {$sfk + $sbn}]
say "slew buffers $sbn (sram $sbns, net $sbnn, sramclk $sbnc, driver swaps $sbnw)"
