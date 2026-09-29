read_db {pnr/openlane/runs/so_3660582/final/odb/mnist_cnn_top.odb}
set v0 [check_antennas -report_file docs/evidence/sram_antenna_2026-09-29/out/ant_base.rpt]
puts "ANT base (flow LEF, SRAM pins without gate area): $v0"
set m [[ord::get_db] findMaster sky130_sram_1kbyte_1rw1r_8x1024_8]
if {$m eq "NULL" || $m eq ""} { puts "STOP: SRAM master not found"; exit 1 }
set k 0
foreach mt [$m getMTerms] {
  if {[$mt getIoType] ne "INPUT"} continue
  set a [expr {[string match clk* [$mt getName]] ? 0.222 : 0.6}]
  set am [$mt getDefaultAntennaModel]
  if {$am eq "NULL" || $am eq ""} { set am [$mt createDefaultAntennaModel] }
  $am addGateAreaEntry $a
  incr k
}
puts "ANNOTATED $k SRAM input pins (clk 0.222, others 0.600 um2, from SPICE)"
set v1 [check_antennas -report_file docs/evidence/sram_antenna_2026-09-29/out/ant_sram_annotated.rpt]
puts "ANT annotated: $v1"
exit
