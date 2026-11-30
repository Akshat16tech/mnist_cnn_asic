source $::env(O)/ir_setup.tcl
proc try {c v} { if {[catch {gui::set_display_controls $c visible $v} e]} { puts "CONTROL $c failed"; return 0 } else { puts "CONTROL $c visible $v ok"; return 1 } }
try "Instances/*" false; try "Nets/*" false; try "Instances/Macro" true
set h 0; foreach {o v} {Net VSS net VSS} { if {$h == 0} { if {[catch {gui::set_heatmap IRDrop $o $v} e]} { puts "HEATMAP option $o failed: $e" } else { puts "HEATMAP option $o $v ok"; set h 1 } } }
set k 0; foreach c {"Heat Maps/IR Drop" "Heat Maps/IRDrop" "Heat Maps/IR drop"} { if {$k == 0} { set k [try $c true] } }
puts "HEATMAP control found $k"
gui::fit
set p $::env(O)/tool_openroad_irdrop_vss_s2b.png
save_image -resolution 1 $p
puts "PNG exists [file exists $p] bytes [expr {[file exists $p] ? [file size $p] : 0}]"
exit
