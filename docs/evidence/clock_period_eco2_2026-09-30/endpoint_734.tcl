read_db {pnr/openlane/runs/so_ef854d9_eco2/final/odb/mnist_cnn_top.odb}
set b [ord::get_db_block]
foreach n {_42633_ _42816_ _41441_} {
  set i [$b findInst $n]
  if {$i == "NULL"} { puts "ID $n not found"; continue }
  set q [$i findITerm Q]; set d [$i findITerm D]
  set qn [expr {$q == "NULL" || [$q getNet] == "NULL" ? "none" : [[$q getNet] getName]}]
  set dn [expr {$d == "NULL" || [$d getNet] == "NULL" ? "none" : [[$d getNet] getName]}]
  set loc [$i getLocation]
  puts "ID $n master [[$i getMaster] getName] Q-net $qn D-net $dn at [expr {[lindex $loc 0]/1000.0}] [expr {[lindex $loc 1]/1000.0}] um"
}
foreach nm [list {u_feat_buf.g_sram[3].u_sram} {u_feat_buf.g_sram\[3\].u_sram}] {
  set s [$b findInst $nm]
  if {$s != "NULL"} { set l [$s getLocation]; puts "ID g_sram3 (name form $nm) at [expr {[lindex $l 0]/1000.0}] [expr {[lindex $l 1]/1000.0}] um"; break } else { puts "ID g_sram3 not found as $nm" }
}
foreach n {_20439_ _20440_} { set i [$b findInst $n]; if {$i != "NULL"} { set l [$i getLocation]; puts "ID $n [[$i getMaster] getName] at [expr {[lindex $l 0]/1000.0}] [expr {[lindex $l 1]/1000.0}] um" } }
exit
