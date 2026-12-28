# Estimates the parasitics of one database after set_rc.tcl. MODE lef first puts the tech LEF values back on met1 to met5.
read_liberty $::env(LIB)
read_db $::env(ODB)
set ::tech [[ord::get_db] getTech]
proc show {w} { foreach l {met1 met2 met3 met4 met5} { set x [$::tech findLayer $l]; puts "LAYER $::env(MODE) $w $l R [$x getResistance] C [$x getCapacitance] edge [$x getEdgeCapacitance]" } }
show stored
if {$::env(MODE) eq "lef"} {
  set f [open $::env(LEFV)]
  while {[gets $f line] >= 0} { lassign $line k l r c e; set x [$::tech findLayer $l]; $x setResistance $r; $x setCapacitance $c; $x setEdgeCapacitance $e }
  close $f
}
if {[catch {source $::env(SET_RC)} e]} { puts "ERR set_rc.tcl: $e" }
show used
if {[catch {estimate_parasitics -placement -spef_file $::env(MODE).spef} e]} { puts "ERR spef: $e"; estimate_parasitics -placement }
foreach n {clk net5735 _11016_ rst_synced} { if {[[ord::get_db_block] findNet $n] eq "NULL"} { puts "NET $::env(MODE) $n not in this database" } else { puts "NET $::env(MODE) $n"; if {[catch {report_net $n -digits 6} e]} { puts "ERR report_net: $e" } } }
exit
