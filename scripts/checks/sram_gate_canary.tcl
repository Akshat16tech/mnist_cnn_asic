# Antenna check with and without gate areas on the SRAM input pins. The vendor LEF has none, and check_antennas skips a net without a gate area.
# Usage: ODB=<odb> ANNOT=<0|1> OUT=<dir> openroad -no_init -no_splash -exit scripts/checks/sram_gate_canary.tcl
# ANNOT=1 adds the areas of scripts/eco/antenna_post_route.tcl to pins that have none, ANNOT=0 leaves the database as read. Nothing is written back.
read_db $::env(ODB)
set m [[ord::get_db] findMaster sky130_sram_1kbyte_1rw1r_8x1024_8]
if {$m eq "NULL" || $m eq ""} { puts "STOP SRAM master not found"; exit 1 }
set have 0; set added 0; set total 0
foreach mt [$m getMTerms] {
  if {[$mt getIoType] ne "INPUT"} continue
  incr total
  set am [$mt getDefaultAntennaModel]
  if {$am ne "NULL" && $am ne ""} { incr have; continue }
  if {$::env(ANNOT) == 1} {
    set am [$mt createDefaultAntennaModel]
    $am addGateAreaEntry [expr {[string match clk* [$mt getName]] ? 0.222 : 0.6}]
    incr added
  }
}
set v [check_antennas -report_file $::env(OUT)/ant.rpt]
puts "RESULT SRAM input pins $total, with a gate area $have, added $added, nets with violations $v"
