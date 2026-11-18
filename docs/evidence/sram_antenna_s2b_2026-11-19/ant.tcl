read_db /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/odb/mnist_cnn_top.odb
set m [[ord::get_db] findMaster sky130_sram_1kbyte_1rw1r_8x1024_8]
puts "master [$m getName]"
foreach mt [$m getMTerms] {
  set n [$mt getName]
  if {[lsearch -exact {addr0[0] addr1[0] din0[0] csb0 csb1 web0 clk0 clk1 wmask0[0]} $n] < 0} { continue }
  set g "none"; catch { if {[$mt hasDefaultAntennaModel]} { set g [[$mt getDefaultAntennaModel] getGateArea] } }
  set d "-"; catch { set d [$mt getDiffArea] }
  puts "MTERM $n gate $g diff $d"
}
check_antennas -verbose
puts "STAGE done"
