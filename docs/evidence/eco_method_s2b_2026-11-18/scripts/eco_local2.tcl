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

# 1. resize _19295_ a22o_1 -> a22o_2 into the decap_8 on its right
set r [$b findInst _19295_]; set rl [$r getLocation]; set ro [$r getOrient]
set f [$b findInst FILLER_283_1595]; set fl [$f getLocation]; set fw [[$f getMaster] getWidth]; set fo [$f getOrient]
set conns {}
foreach t [$r getITerms] { set n [$t getNet]; if {$n ne "NULL" && $n ne ""} { lappend conns [[$t getMTerm] getName] [$n getName] } }
say "resize _19295_ at $rl $ro, conns $conns"
odb::dbInst_destroy $f
odb::dbInst_destroy $r
set r2 [mk sky130_fd_sc_hd__a22o_2 _19295_ [lindex $rl 0] [lindex $rl 1] $ro]
foreach {p n} $conns { [$r2 findITerm $p] connect [$b findNet $n] }
set used [expr {[lindex $rl 0] + [[$db findMaster sky130_fd_sc_hd__a22o_2] getWidth]}]
refill $used [expr {[lindex $fl 0] + $fw - $used}] [lindex $fl 1] $fo

# 2. buffer: move the off-path sink _19355_/A2 of net _03332_ behind a new buf_2
set s [$b findInst _19355_]; set sl [$s getLocation]; set so [$s getOrient]
set best ""; set bd 1e12
foreach j [$b getInsts] {
  if {[is_filler $j] == 0} { continue }
  set jl [$j getLocation]
  if {[lindex $jl 1] == [lindex $sl 1]} {} else { continue }
  if {[[$j getMaster] getWidth] < 1840} { continue }
  set d [expr {abs([lindex $jl 0] - [lindex $sl 0])}]
  if {$d < $bd} { set bd $d; set best $j }
}
set bl [$best getLocation]; set bw [[$best getMaster] getWidth]; set bo [$best getOrient]; set bn [$best getName]
say "buffer site: filler $bn at $bl width $bw, $bd from _19355_"
odb::dbInst_destroy $best
set bi [mk sky130_fd_sc_hd__buf_2 eco_buf1 [lindex $bl 0] [lindex $bl 1] $bo]
refill [expr {[lindex $bl 0] + 1840}] [expr {$bw - 1840}] [lindex $bl 1] $bo
set nn [odb::dbNet_create $b eco_buf1_n]; $nn setSigType SIGNAL
set a2 [$s findITerm A2]; set old [$a2 getNet]
$a2 disconnect; $a2 connect $nn
[$bi findITerm A] connect $old; [$bi findITerm X] connect $nn
global_connect
if {[catch {check_placement -verbose} e]} { say "STOP check_placement: $e"; exit 1 }
say "placement legal, no cell moved"
global_route -end_incremental
say "incremental global route done"
detailed_route -bottom_routing_layer met1 -top_routing_layer met5 -output_drc $out/drt.drc -verbose 1
say "detailed route done"
write_db $out/eco.odb; write_def $out/eco.def; write_verilog $out/eco.nl.v
say "written"
