# Same reads as clock_tree_s2b run/clk.tcl. MODE=prop sets propagated clocks on clocks with sources (as clk.tcl); MODE=ideal leaves them ideal.
read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
if {$::env(MODE) eq "prop"} { foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } } }
puts "RUN mode $::env(MODE) corner $::env(CORNER)"
puts "BEGIN ws_max"; report_worst_slack -max -digits 4; puts "END ws_max"
puts "BEGIN ws_min"; report_worst_slack -min -digits 4; puts "END ws_min"
puts "BEGIN tns"; report_tns -digits 4; puts "END tns"
puts "BEGIN r2r_max"; report_checks -from [all_registers -clock_pins] -to [all_registers -data_pins] -path_delay max -format end -digits 4; puts "END r2r_max"
puts "BEGIN r2r_min"; report_checks -from [all_registers -clock_pins] -to [all_registers -data_pins] -path_delay min -format end -digits 4; puts "END r2r_min"
exit
