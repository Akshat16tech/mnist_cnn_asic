# Lists every instance whose box overlaps the w30_acc7 window, from the final ODB.
# Run: openroad -no_init -exit cells_w30.tcl
set odb [glob /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/odb/*.odb]
puts "odb $odb"
read_db $odb
set block [ord::get_db_block]
set dbu [$block getDefUnits]
set x0 1112.92; set y0 1389.88; set x1 1142.92; set y1 1419.88
set f [open /home/ak_4682/s_wave/g3d/cells_w30.txt w]
set n 0
foreach inst [$block getInsts] {
  set b [$inst getBBox]
  set lx [expr {double([$b xMin]) / $dbu}]; set ly [expr {double([$b yMin]) / $dbu}]
  set ux [expr {double([$b xMax]) / $dbu}]; set uy [expr {double([$b yMax]) / $dbu}]
  if {$ux > $x0 && $lx < $x1 && $uy > $y0 && $ly < $y1} {
    puts $f [format "%s %s %.3f %.3f %.3f %.3f" [$inst getName] [[$inst getMaster] getName] $lx $ly $ux $uy]
    incr n
  }
}
close $f
puts "instances $n"
