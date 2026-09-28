proc say {m} { puts "EXP: $m"; flush stdout }
proc stop {m} { say "STOP: $m"; exit 1 }
proc ndiodes {} { set n 0; foreach i [[ord::get_db_block] getInsts] { if {[[$i getMaster] getName] eq "sky130_fd_sc_hd__diode_2"} { incr n } }; return $n }
proc fanout_over {lim} { set o {}; foreach n [[ord::get_db_block] getNets] { if {[$n getSigType] in {POWER GROUND}} continue; set c 0; set drv -
    foreach t [$n getITerms] { if {[$t isOutputSignal]} { set drv [[$t getInst] getName]; continue }; incr c }
    foreach b [$n getBTerms] { if {[$b getIoType] eq "OUTPUT"} { incr c } }
    if {$c > $lim} { lappend o "$drv:$c" } }; return $o }
proc drt {tag} { set t [clock seconds]; detailed_route -bottom_routing_layer met1 -top_routing_layer met5 -output_drc $::env(X)/$tag.drc -droute_end_iter 64 -or_seed 42 -verbose 1 -save_guide_updates; say "$tag secs [expr {[clock seconds]-$t}]" }
read_db $::env(X)/in.odb
set_thread_count 4
set blk [ord::get_db_block]; set vdd [$blk findNet VDD]; set vss [$blk findNet VSS]
set mbuf [[ord::get_db] findMaster sky130_fd_sc_hd__buf_6]
if {$vdd eq "NULL" || $vss eq "NULL" || $mbuf eq "NULL"} { stop "VDD/VSS/buf_6 not found" }
say "fanout over 16 before: [fanout_over 16]"
set_routing_layers -signal met1-met5
if {[catch {global_route -start_incremental} e]} { stop "global_route -start_incremental: $e" }; say "incremental GRT started"
foreach d {fanout369 fanout456 fanout2261} {
  set di [$blk findInst $d]; if {$di eq "NULL"} { stop "$d not found" }
  set net [[$di findITerm X] getNet]; lassign [$di getLocation] dx dy; set logic {}
  foreach t [$net getITerms] { if {[$t isOutputSignal]} continue; if {[[[$t getInst] getMaster] getName] eq "sky130_fd_sc_hd__diode_2"} continue
    lassign [[$t getInst] getLocation] x y; lappend logic [list [expr {abs($x-$dx)+abs($y-$dy)}] $t $x $y] }
  set logic [lsort -real -index 0 -decreasing $logic]; set move [lrange $logic 0 [expr {[llength $logic]/2 - 1}]]
  set nn [odb::dbNet_create $blk "${d}_split_net"]; set bi [odb::dbInst_create $blk $mbuf "${d}_split"]
  set sx 0; set sy 0; foreach l $move { set t [lindex $l 1]; $t disconnect; $t connect $nn; set sx [expr {$sx+[lindex $l 2]}]; set sy [expr {$sy+[lindex $l 3]}] }
  set k [llength $move]; $bi setLocation [expr {$sx/$k}] [expr {$sy/$k}]; $bi setPlacementStatus PLACED
  [$bi findITerm A] connect $net; [$bi findITerm X] connect $nn
  foreach p {VPWR VPB} { [$bi findITerm $p] connect $vdd }; foreach p {VGND VNB} { [$bi findITerm $p] connect $vss }
  say "$d: moved $k of [llength $logic] logic loads to ${d}_split at [expr {$sx/$k}] [expr {$sy/$k}]; driver net now [llength [$net getITerms]] pins"
}
if {[catch {detailed_placement} e]} { stop "detailed_placement: $e" }
if {[catch {check_placement -verbose} e]} { stop "check_placement: $e" }; say "placement legal"
if {[catch {global_route -end_incremental} e]} { stop "global_route -end_incremental: $e" }; say "incremental GRT done"
write_db $::env(X)/split.odb; say "saved split.odb"
drt drt_split; write_db $::env(X)/routed.odb; say "saved routed.odb"
set v [check_antennas -report_file $::env(X)/ant_split.rpt]; say "antenna after split route: $v"
for {set i 1} {$i <= 2 && $v ne "0"} {incr i} {
  if {[catch {repair_antennas sky130_fd_sc_hd__diode_2 -iterations 1 -ratio_margin 25} e]} { stop "repair_antennas: $e" }
  if {[catch {check_placement -verbose} e]} { stop "check_placement loop $i: $e" }
  drt drt_ant$i; write_db $::env(X)/ant$i.odb; set v [check_antennas -report_file $::env(X)/ant_loop$i.rpt]; say "antenna after loop $i: $v (diodes [ndiodes])"
}
say "fanout over 16 after: [fanout_over 16]"
write_db $::env(X)/final.odb; write_def $::env(X)/final.def; write_verilog $::env(X)/final.nl.v; write_verilog -include_pwr_gnd $::env(X)/final.pnl.v
say "wrote final.odb def nl pnl; antenna $v"; say "done"
