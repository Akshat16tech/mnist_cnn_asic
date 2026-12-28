# Cells and um2 per master type of one database, the loads of two nets, and the driver of the nets at six flops.
# Environment: ODB the database, STAGE the name printed on each line.
read_db $::env(ODB)
set b [ord::get_db_block]
set dbu [$b getDbUnitsPerMicron]
array set n {}
array set a {}
foreach i [$b getInsts] {
  set m [$i getMaster]
  set t [$m getType]
  set ar [expr {double([$m getWidth]) * [$m getHeight] / ($dbu * $dbu)}]
  if {[info exists n($t)] == 0} { set n($t) 0; set a($t) 0.0 }
  incr n($t)
  set a($t) [expr {$a($t) + $ar}]
}
foreach t [lsort [array names n]] { puts "ACC $::env(STAGE) $t $n($t) [format %.1f $a($t)]" }
foreach nm {_11016_ net3077 rst_synced} { set net [$b findNet $nm]; if {$net ne "NULL"} { puts "FAN $::env(STAGE) $nm [llength [$net getITerms]]" } else { puts "FAN $::env(STAGE) $nm none" } }
foreach f {_29279_ _29726_ _29361_ _29364_ _29804_ _29162_} {
  set i [$b findInst $f]
  if {$i eq "NULL"} { puts "MAP $::env(STAGE) $f none"; continue }
  set o "MAP $::env(STAGE) $f [[$i getMaster] getName]"
  foreach p {D Q} { set it [$i findITerm $p]; if {$it ne "NULL"} { set net [$it getNet]; if {$net ne "NULL"} { append o " $p=[$net getName]" } } }
  puts $o
}
exit
