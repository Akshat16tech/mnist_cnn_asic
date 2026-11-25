read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
set srams [get_cells -filter "ref_name == sky130_sram_1kbyte_1rw1r_8x1024_8"]
set douts [get_pins -of_objects $srams -filter "direction == output"]
puts "COUNT srams [llength $srams] douts [llength $douts]"
foreach d {min max} { puts "BEGIN dout_$d"; report_checks -through $douts -path_delay $d -digits 4; puts "END" }
foreach d {min max} { puts "BEGIN rst_$d"; report_checks -through [get_nets rst_synced] -path_delay $d -digits 4; puts "END" }
exit
