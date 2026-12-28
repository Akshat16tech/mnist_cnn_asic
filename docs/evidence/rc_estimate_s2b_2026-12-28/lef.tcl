# Prints R, C and edge C of met1 to met5 as the tech LEF gives them.
read_lef $::env(TLEF)
set t [[ord::get_db] getTech]
foreach l {met1 met2 met3 met4 met5} { set x [$t findLayer $l]; puts "LEF $l [$x getResistance] [$x getCapacitance] [$x getEdgeCapacitance]" }
exit
