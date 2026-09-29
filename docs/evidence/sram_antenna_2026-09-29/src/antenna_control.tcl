read_db {pnr/openlane/runs/so_3660582/final/odb/mnist_cnn_top.odb}
set n clknet_5_0__leaf_clk
if {[catch {check_antennas -net $n -verbose -report_file docs/evidence/sram_antenna_2026-09-29/out/control_before.rpt} e]} { puts "CTRL -net not supported: $e"; check_antennas -verbose -report_file docs/evidence/sram_antenna_2026-09-29/out/control_before.rpt }
set m [[ord::get_db] findMaster sky130_sram_1kbyte_1rw1r_8x1024_8]
foreach mt [$m getMTerms] { if {[$mt getIoType] ne "INPUT"} continue
  set am [$mt getDefaultAntennaModel]; if {$am eq "NULL" || $am eq ""} { set am [$mt createDefaultAntennaModel] }
  $am addGateAreaEntry [expr {[string match clk* [$mt getName]] ? 0.222 : 0.6}] }
if {[catch {check_antennas -net $n -verbose -report_file docs/evidence/sram_antenna_2026-09-29/out/control_after.rpt} e]} { check_antennas -verbose -report_file docs/evidence/sram_antenna_2026-09-29/out/control_after.rpt }
puts "CTRL done"
exit
