# Two met2 squares GAP um apart (rule met2.2: 0.14 um). Prints each broken rule and COUNT, which must be above 0 for GAP=0.10 and 0 for GAP=0.20.
# Usage: GAP=0.10 PDK_ROOT=... magic -dnull -noconsole -rcfile $PDK_ROOT/sky130A/libs.tech/magic/sky130A.magicrc plant_m2_spacing.tcl < /dev/null
set gap $::env(GAP)
drc off
load canary_m2
box 0um 0um 1um 1um
paint metal2
box [format %.2f [expr {1 + $gap}]]um 0um [format %.2f [expr {2 + $gap}]]um 1um
paint metal2
select top cell
drc euclidean on
drc style drc(full)
drc on
drc check
drc catchup
set n 0
foreach {why boxes} [drc listall why] { puts "RULE $why: [llength $boxes]"; incr n [llength $boxes] }
puts "GAP $gap COUNT $n"
quit -noprompt
