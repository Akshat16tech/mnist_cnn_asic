drc off
load canary_010
box 0um 0um 1um 1um
paint metal2
box 1.10um 0um 2.10um 1um
paint metal2
select top cell
drc euclidean on
drc style drc(full)
drc on
drc check
drc catchup
puts "CANARY gap 0.10 um, style [drc list style]"
set n 0
foreach {why boxes} [drc listall why] { puts "RULE $why: [llength $boxes]"; incr n [llength $boxes] }
puts "COUNT $n"
quit -noprompt
