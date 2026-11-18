# Local ECO on a copy of the s2b database: one resize and one buffer, placed on freed filler space
# so no other cell moves; incremental global route, then detailed route.
proc say {s} { puts "ECO: $s"; flush stdout }
set out $::env(ECO_OUT)
read_db $::env(ECO_IN)
set db [ord::get_db]; set b [[$db getChip] getBlock]
set_thread_count 4
set_routing_layers -signal met1-met5 -clock met1-met5
set_global_routing_layer_adjustment * 0.3
foreach {l a} {li1 0.99 met1 0.3 met2 0.3 met3 0.3 met4 0.3 met5 0.3} { set_global_routing_layer_adjustment $l $a }
add_global_connection -net VDD -pin_pattern {^VPWR$} -power
add_global_connection -net VDD -pin_pattern {^VPB$}
add_global_connection -net VSS -pin_pattern {^VGND$} -ground
add_global_connection -net VSS -pin_pattern {^VNB$}
set FILL {sky130_ef_sc_hd__decap_12 5520 sky130_fd_sc_hd__decap_8 3680 sky130_fd_sc_hd__decap_6 2760 sky130_fd_sc_hd__decap_4 1840 sky130_fd_sc_hd__decap_3 1380 sky130_fd_sc_hd__fill_2 920 sky130_fd_sc_hd__fill_1 460}
set nf 0
proc mk {master name x y orient} {
  set i [odb::dbInst_create $::b [$::db findMaster $master] $name]
  $i setOrient $orient; $i setLocation $x $y; $i setPlacementStatus PLACED
  return $i
}
proc refill {x w y orient} {
  foreach {m mw} $::FILL {
    while {$w >= $mw} { mk $m ECO_FILL_[incr ::nf] $x $y $orient; set x [expr {$x + $mw}]; set w [expr {$w - $mw}] }
  }
}
proc is_filler {i} { return [regexp {__(decap|fill)_} [[$i getMaster] getName]] }
global_route -congestion_iterations 50
say "initial global route done"
global_route -start_incremental
set moved 0
foreach {name newm} $::env(SWAPS) {
  set r [$b findInst $name]
  set rb [$r getBBox]; set x0 [$rb xMin]; set y [$rb yMin]; set ro [$r getOrient]
  set w0 [[$r getMaster] getWidth]; set w1 [[$db findMaster $newm] getWidth]
  set row {}
  foreach j [$b getInsts] { if {[is_filler $j]} { set jb [$j getBBox]; if {[$jb yMin] == $y} { lappend row [list [$jb xMin] [$jb xMax] $j] } } }
  set S $x0; set T [expr {$x0 + $w0}]; set kill {}
  while {$T - $S < $w1} {
    set got 0
    foreach e $row { if {[lindex $e 0] == $T} { lappend kill [lindex $e 2]; set T [lindex $e 1]; set got 1; break } }
    if {$got == 0} { foreach e $row { if {[lindex $e 1] == $S} { lappend kill [lindex $e 2]; set S [lindex $e 0]; set got 1; break } } }
    if {$got == 0} { say "STOP no room for $name $newm"; exit 1 }
  }
  set conns {}
  foreach t [$r getITerms] { set n [$t getNet]; if {$n ne "NULL" && $n ne ""} { lappend conns [[$t getMTerm] getName] [$n getName] } }
  foreach j $kill { odb::dbInst_destroy $j }
  odb::dbInst_destroy $r
  if {$x0 + $w1 <= $T} { set x $x0 } else { set x [expr {$T - $w1}] }
  set r2 [mk $newm $name $x $y $ro]
  foreach {p n} $conns { [$r2 findITerm $p] connect [$b findNet $n] }
  refill $S [expr {$x - $S}] $y $ro
  refill [expr {$x + $w1}] [expr {$T - $x - $w1}] $y $ro
  if {$x != $x0} { incr moved }
  say "swap $name to $newm at $x was $x0, span $S to $T, fillers removed [llength $kill]"
}
global_connect
if {[catch {check_placement -verbose} e]} { say "STOP check_placement: $e"; exit 1 }
say "placement legal, resized cells shifted $moved"
global_route -end_incremental
say "incremental global route done"
detailed_route -bottom_routing_layer met1 -top_routing_layer met5 -output_drc $out/drt.drc -verbose 1
say "detailed route done"
write_db $out/eco.odb; write_def $out/eco.def; write_verilog $out/eco.nl.v
say "written"
