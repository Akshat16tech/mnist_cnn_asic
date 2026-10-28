# Post-route antenna ECO (LIM-22). Env: ECO_DIR (holds in.odb), ECO_THREADS, ECO_DIODE (cell), ECO_MARGIN, ECO_LOOPS.
# Sequence proven on so_9cb842f: DRT with saved guides; then repair_antennas -iterations 1 + global_connect + DRT until antenna 0.
proc say {m} { puts "ECO: $m"; flush stdout }
proc ndiodes {} { set n 0; foreach i [[ord::get_db_block] getInsts] { if {[[$i getMaster] getName] eq $::env(ECO_DIODE)} { incr n } }; return $n }
proc floating {} { set n 0; foreach i [[ord::get_db_block] getInsts] { foreach t [$i getITerms] { if {[[$t getMTerm] getSigType] in {POWER GROUND} && [$t getNet] eq "NULL"} { incr n } } }; return $n }
proc pg {} { global_connect; return [floating] }
proc drt {tag} { set t [clock seconds]; detailed_route -bottom_routing_layer met1 -top_routing_layer met5 -output_drc $::env(ECO_DIR)/$tag.drc -droute_end_iter 64 -or_seed 42 -verbose 1 -save_guide_updates; say "$tag secs [expr {[clock seconds]-$t}] drc_lines [exec wc -l < $::env(ECO_DIR)/$tag.drc]" }
if {![info exists ::env(ECO_LIB)] || ![file exists $::env(ECO_LIB)]} { say "STOP ECO_LIB missing"; exit 1 }; read_liberty $::env(ECO_LIB); say "liberty read before read_db: [file tail $::env(ECO_LIB)]"
read_db $::env(ECO_DIR)/in.odb
# SRAM input pins carry no ANTENNAGATEAREA in the vendor LEF, so check_antennas skips nets whose only gates are SRAM pins (290 in run 8).
# Gate areas measured from the macro SPICE (docs/evidence/sram_antenna_2026-09-29): clk0/clk1 0.222 um2, all other inputs 0.600 um2.
set _m [[ord::get_db] findMaster sky130_sram_1kbyte_1rw1r_8x1024_8]
if {$_m eq "NULL" || $_m eq ""} { puts "ECO: STOP SRAM master not found"; exit 1 }
set _k 0
foreach _mt [$_m getMTerms] {
  if {[$_mt getIoType] ne "INPUT"} continue
  set _am [$_mt getDefaultAntennaModel]
  if {$_am eq "NULL" || $_am eq ""} { set _am [$_mt createDefaultAntennaModel] }
  $_am addGateAreaEntry [expr {[string match clk* [$_mt getName]] ? 0.222 : 0.6}]
  incr _k
}
puts "ECO: SRAM gate area annotated on $_k input pins"
set_thread_count $::env(ECO_THREADS)
add_global_connection -net VDD -pin_pattern {^VPWR$} -power
add_global_connection -net VDD -pin_pattern {^VPB$}
add_global_connection -net VSS -pin_pattern {^VGND$} -ground
add_global_connection -net VSS -pin_pattern {^VNB$}
# Drive-strength ECO (run 10, 2026-09-29): weak x1 drivers that crossed 0.75 ns slew at ss after routing are swapped to x2 here,
# before the full detailed route, so the router starts from guides that match the new cells. ECO_SWAPS = "inst master inst master ...".
# Routing setup copied from OpenLane common/grt.tcl with run 10 values: RT met1-met5, GRT_ADJUSTMENT 0.3, layers 0.99/0.3x5, macro extension 0.
set _swl [expr {[info exists ::env(ECO_SWAPS)] ? [string trim $::env(ECO_SWAPS)] : ""}]
# ECO_SPLIT_TCL (path to split_fanout.tcl) splits nets above the signoff fanout before the placement and GRT below.
set _sp [info exists ::env(ECO_SPLIT_TCL)]
# The split runs first; placement and GRT below run only if it inserted buffers or swaps are set,
# so with nothing to change the router keeps the flow guides (p114: a GRT rerun cost the ff hold paths 12 ps).
set sfk 0
if {$_sp} { source $::env(ECO_SPLIT_TCL) }
# ECO_SLEW_TCL (slew_buffers_v3.tcl) reads ECO_SLEW_TSV: SRAM input and clock pins get a buffer at the macro edge, weak
# standard-cell drivers move to their largest size (a buffer only when no larger size exists); it adds its count to sfk.
if {[info exists ::env(ECO_SLEW_TCL)]} { source $::env(ECO_SLEW_TCL) }
if {$_swl ne "" || $sfk > 0} {
  set_routing_layers -signal met1-met5 -clock met1-met5
  set_global_routing_layer_adjustment * 0.3
  foreach {l a} {li1 0.99 met1 0.3 met2 0.3 met3 0.3 met4 0.3 met5 0.3} { set_global_routing_layer_adjustment $l $a }
  set_macro_extension 0
  set inc 0; set e "off: swapMaster crashes in the incremental GRT callback, docs/DEBUG_JOURNAL.md D-041"
  if {!$inc} { say "incremental GRT not available ($e); full GRT after the swap" }
  foreach {iname mname} $_swl {
    set inst [[ord::get_db_block] findInst $iname]; set m [[ord::get_db] findMaster $mname]
    if {$inst eq "NULL" || $inst eq "" || $m eq "NULL" || $m eq ""} { say "STOP swap target missing: $iname $mname"; exit 1 }
    say "swap $iname [[$inst getMaster] getName] -> $mname"
    $inst swapMaster $m
  }
  detailed_placement
  if {[catch {check_placement -verbose} e]} { say "STOP check_placement after swap: $e"; exit 1 }
  if {$inc} { global_route -end_incremental } else { global_route -congestion_iterations 50 -verbose }
  say "swaps done ([expr {[llength $_swl] / 2}] cells, split buffers $sfk, incremental GRT $inc)"
}
say "diodes at start [ndiodes]; floating power pins [floating]"
drt drt1; write_db $::env(ECO_DIR)/drt1.odb
set v [check_antennas -report_file $::env(ECO_DIR)/ant_drt1.rpt]; say "antenna after drt1: $v"
for {set i 1} {$i <= $::env(ECO_LOOPS) && $v ne "0"} {incr i} {
  if {[catch {repair_antennas $::env(ECO_DIODE) -iterations 1 -ratio_margin $::env(ECO_MARGIN)} e]} { say "STOP repair_antennas: $e"; exit 1 }
  set f [pg]; if {$f != 0} { say "STOP: $f floating power pins after global_connect"; exit 1 }
  if {[catch {check_placement -verbose} e]} { say "STOP check_placement: $e"; exit 1 }
  drt loop$i; write_db $::env(ECO_DIR)/loop$i.odb
  set v [check_antennas -report_file $::env(ECO_DIR)/ant_loop$i.rpt]; say "antenna after loop $i: $v (diodes [ndiodes])"
}
set f [pg]; say "final floating power pins: $f"
if {$f != 0} { say "STOP: floating power pins"; exit 1 }
write_db $::env(ECO_DIR)/eco.odb; write_def $::env(ECO_DIR)/eco.def; write_verilog $::env(ECO_DIR)/eco.nl.v; write_verilog -include_pwr_gnd $::env(ECO_DIR)/eco.pnl.v
say "done antenna $v"
