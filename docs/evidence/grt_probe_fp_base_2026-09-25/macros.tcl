read_db /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/fp_base_707e3eb/36-openroad-resizertimingpostcts/mnist_cnn_top.odb
set b [ord::get_db_block]; set u [$b getDbUnitsPerMicron]; set f [open /home/ak_4682/mnist_cnn_archive/grt_probe_2026-09-25/macros.txt w]; set d [$b getDieArea]
puts $f "DIE 0 [expr {[$d xMin]/$u}] [expr {[$d yMin]/$u}] [expr {[$d xMax]/$u}] [expr {[$d yMax]/$u}]"
foreach i [$b getInsts] { if {[[$i getMaster] isBlock]} { set x [$i getBBox]; puts $f "[$i getName] [[$i getMaster] getName] [expr {[$x xMin]/$u}] [expr {[$x yMin]/$u}] [expr {[$x xMax]/$u}] [expr {[$x yMax]/$u}]" } }
close $f
