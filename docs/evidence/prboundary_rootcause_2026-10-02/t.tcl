box 0um 0um 2200um 2200um
puts "PRB BEFORE gds read: box values = [box values]"
gds readonly true
gds rescale false
gds read /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/gds/sky130_sram_1kbyte_1rw1r_8x1024_8.gds
load prbtest
box 0um 0um 2200um 2200um
puts "PRB AFTER gds read:  box values = [box values]"
property FIXED_BBOX [box values]
puts "PRB property set: [property FIXED_BBOX]"
save prbtest
quit -noprompt
