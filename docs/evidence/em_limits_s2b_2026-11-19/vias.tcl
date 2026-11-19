read_db $::env(ODB)
set b [ord::get_db_block]
foreach nn {VDD VSS} {
  set net [$b findNet $nn]
  set c [dict create]
  foreach sw [$net getSWires] { foreach w [$sw getWires] {
    if {[$w isVia]} {
      set v [$w getBlockVia]; if {$v eq "NULL"} { set v [$w getTechVia] }
      set k [$v getName]; dict incr c $k
    } } }
  dict for {k n} $c { puts "VIA $nn $k $n" }
}
exit
