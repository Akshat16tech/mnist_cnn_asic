read_db pnr/openlane/runs/p119_final_t1550_s2b/final/odb/mnist_cnn_top.odb
proc try {c v} { if {[catch {gui::set_display_controls $c visible $v} e]} { puts "CONTROL $c failed"; return 0 } else { puts "CONTROL $c visible $v ok"; return 1 } }
try "Instances/*" false
try "Nets/*" false
try "Nets/Power" true; try "Nets/Ground" true
set m 0; foreach c {"Instances/Macro" "Instances/Macros" "Instances/Block" "Instances/Blocks" "Instances/Hard macros"} { if {$m == 0} { set m [try $c true] } }
puts "MACRO control found $m"
set k 0; foreach c {"Pin Markers" "Misc/Pin Markers" "Misc/Pin markers" "Misc/Pins" "Misc/IO pins"} { if {$k == 0} { set k [try $c true] } }
puts "PIN control found $k"
try "Tracks/*" false; try "Rows/*" false
gui::fit
set p $::env(O)/tool_openroad_floorplan_s2b.png
save_image -resolution 1 $p
puts "PNG exists [file exists $p] bytes [expr {[file exists $p] ? [file size $p] : 0}]"
exit
