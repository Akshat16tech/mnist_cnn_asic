proc say {m} { puts "EXP: $m"; flush stdout }
proc ndiodes {} { set n 0; foreach i [[ord::get_db_block] getInsts] { if {[[$i getMaster] getName] eq "sky130_fd_sc_hd__diode_2"} { incr n } }; return $n }
proc drt {tag} { set t [clock seconds]; detailed_route -bottom_routing_layer met1 -top_routing_layer met5 -output_drc $::env(X)/$tag.drc -droute_end_iter 64 -or_seed 42 -verbose 1 -save_guide_updates; say "$tag secs [expr {[clock seconds]-$t}]" }
read_db $::env(X)/in.odb
set_thread_count 4
say "diodes at start [ndiodes]"
drt drt1; write_db $::env(X)/drt1.odb; say "saved drt1.odb"
set v [check_antennas -report_file $::env(X)/after_drt1.rpt]; say "antenna after drt1: return value '$v'"
for {set i 1} {$i <= 2} {incr i} {
  if {[catch {repair_antennas sky130_fd_sc_hd__diode_2 -iterations 1 -ratio_margin 25} e]} { say "repair ERROR: $e"; exit 1 }
  say "loop $i diodes [ndiodes]"
  if {[catch {check_placement -verbose} e]} { say "loop $i check_placement FAILED: $e" } else { say "loop $i check_placement OK" }
  drt drt_loop$i; write_db $::env(X)/loop$i.odb; say "saved loop$i.odb"
  set v [check_antennas -report_file $::env(X)/after_loop$i.rpt]; say "antenna after loop $i: return value '$v'"
  if {$v eq "0"} { say "clean after loop $i"; break }
}
say "done"
