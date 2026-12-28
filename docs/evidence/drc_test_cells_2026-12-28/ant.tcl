set l $::env(MET_UM)
load ant_$l -quiet
box 0um 0um 1um 1um
paint ndiffusion
box 0.4um -0.5um 0.6um 3um
paint polysilicon
box 0.2um 2um 0.8um 3um
paint polysilicon
box 0.2um 2um 0.8um 3um
paint locali
box 0.3um 2.1um 0.47um 2.27um
paint polycont
box 0.3um 2.7um 0.47um 2.87um
paint mcon
box 0.2um 2um [expr {$l + 0.8}]um 3um
paint metal1
box 0.7um 2.4um 0.8um 2.5um
label g FreeSans 1
save
select top cell
extract do local
extract all
antennacheck debug
antennacheck
puts "ANT $l um: feedback [feedback count]"
foreach f [list [feedback why]] { puts "ANT $l um: why $f" }
puts "ANT $l um: done"
quit -noprompt
