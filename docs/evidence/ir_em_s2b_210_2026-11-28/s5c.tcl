if {[catch {source $::env(O)/ir_setup.tcl} e]} { puts "SETUP failed: $e"; exit 1 }
puts "SETUP ok"
puts "GUICMDS [lsort [info commands gui::*]]"
proc try {c v} { if {[catch {gui::set_display_controls $c visible $v} e]} { puts "CONTROL $c failed: $e"; return 0 } else { puts "CONTROL $c visible $v ok"; return 1 } }
try "Instances/*" false; try "Nets/*" false; try "Instances/Macro" true
foreach a {{Net VSS} {Layer met1} {rebuild}} { if {[catch {gui::set_heatmap IRDrop {*}$a} e]} { puts "HEATMAP $a failed: $e" } else { puts "HEATMAP $a ok" } }
try "Heat Maps/IR Drop" true
set d $::env(O)/heatmap_vss.csv
if {[catch {gui::dump_heatmap IRDrop $d} e]} { puts "DUMP failed: $e" } else { puts "DUMP exists [file exists $d] bytes [expr {[file exists $d] ? [file size $d] : 0}]" }
gui::fit
set p $::env(O)/irdrop_plain.png
save_image -resolution 1 $p
puts "SAVE plain exists [file exists $p] bytes [expr {[file exists $p] ? [file size $p] : 0}]"
set q $::env(O)/irdrop_dispopt.png
if {[catch {save_image -resolution 1 -display_option {{Heat Maps/IR Drop} true} $q} e]} { puts "SAVE dispopt failed: $e" } else { puts "SAVE dispopt exists [file exists $q] bytes [expr {[file exists $q] ? [file size $q] : 0}]" }
exit
