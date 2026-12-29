read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
proc addr {inst port} { set r {}; foreach p [get_pins -hierarchical */${port}*] { if {[string first "$inst/$port\[" [get_full_name $p]] == 0} { lappend r $p } }; return $r }
foreach {tag inst port} {FIRST u_feat_buf.g_sram[6].u_sram addr1 LAST u_feat_buf.g_sram[4].u_sram addr0} {
  set ps [addr $inst $port]; puts "BEGIN $tag $inst $port [llength $ps]"
  if {[llength $ps] > 0} { report_checks -path_delay min -to $ps -format full_clock_expanded -digits 4 }
  puts "END $tag"
}
exit
