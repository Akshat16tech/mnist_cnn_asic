load prbchain
box 0um 0um 1um 1um
paint metal1
box 0um 0um 2200um 2200um
set b [box values]
if {$::env(CHAIN_CONVERT) == 1} { set tl [tech lambda]; set c {}; foreach v $b { lappend c [expr {$v * [lindex $tl 0] / [lindex $tl 1]}] }; set b $c }
property FIXED_BBOX $b
puts "PRB set {$b} readback {[property FIXED_BBOX]}"
gds write $::env(CHAIN_GDS)
quit -noprompt
