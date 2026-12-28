set t $::env(TAP_UM)
drc euclidean on
drc style drc(full)
box 0um 0um 1um 1um
paint ndiffusion
box ${t}um 0um [expr {$t + 1}]um 1um
paint psubstratepcontact
paint li1
box -1um 9um [expr {$t + 2}]um 12um
paint nwell
box 0um 10um 1um 11um
paint pdiffusion
box ${t}um 10um [expr {$t + 1}]um 11um
paint nsubstratencontact
paint li1
select top cell
drc check
drc catchup
foreach {w c} [drc listall why] { puts "TAP $t um: $w" }
puts "TAP $t um: done"
quit -noprompt
