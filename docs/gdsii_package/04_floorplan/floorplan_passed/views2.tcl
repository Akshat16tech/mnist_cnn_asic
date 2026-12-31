read_db /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/odb/mnist_cnn_top.odb
set O /home/ak_4682/s_wave/views2
set blk [ord::get_db_block]
set dbu [$blk getDefUnits]
set i [$blk findInst _30437_]
set b [$i getBBox]
set cx [expr {([$b xMin] + [$b xMax]) / 2.0 / $dbu}]
set cy [expr {([$b yMin] + [$b yMax]) / 2.0 / $dbu}]
puts "INST _30437_ [[$i getMaster] getName] at $cx $cy um"
foreach c {"Misc/Instance names" "Misc/Scale bar"} {
  if {[catch {gui::set_display_controls $c visible true} e]} { puts "NOCTRL $c: $e" } else { puts "CTRL $c on" }
}
if {[catch {select -type Inst -name _30437_ -highlight 0} e]} { puts "NOHL $e" } else { puts "HL _30437_" }
proc shot {name x1 y1 x2 y2} {
  global O
  if {[catch {save_image -area [list $x1 $y1 $x2 $y2] -width 3000 $O/$name.png} e]} { puts "FAIL $name: $e" } else { puts "OK $name $x1 $y1 $x2 $y2" }
}
shot cells_acc7_30um [expr {$cx - 15}] [expr {$cy - 15}] [expr {$cx + 15}] [expr {$cy + 15}]
shot cells_acc7_120um [expr {$cx - 60}] [expr {$cy - 60}] [expr {$cx + 60}] [expr {$cy + 60}]
shot corner_ll_150um 0 0 150 150
exit
