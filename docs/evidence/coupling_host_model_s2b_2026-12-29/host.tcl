read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
proc ws {pe} { if {[llength $pe] == 0} { return none }; set s 1e9; foreach p $pe { set v [get_property $p slack]; if {$v < $s} { set s $v } }; return [format %.4f $s] }
puts "RESULT setup [ws [find_timing_paths -path_delay max]]"
puts "RESULT hold [ws [find_timing_paths -path_delay min]]"
set ins [all_inputs -no_clocks]
puts "RESULT in_setup [ws [find_timing_paths -from $ins -path_delay max]]"
puts "RESULT in_hold [ws [find_timing_paths -from $ins -path_delay min]]"
puts "RESULT out_setup [ws [find_timing_paths -to [all_outputs] -path_delay max]]"
puts "RESULT out_hold [ws [find_timing_paths -to [all_outputs] -path_delay min]]"
set f [open $::env(SINKS) w]
foreach p [get_pins -hierarchical */CLK] { puts $f "F [get_full_name $p] [get_property $p arrival_max_rise] [get_property $p arrival_min_rise]" }
foreach p [concat [get_pins -hierarchical */clk0] [get_pins -hierarchical */clk1]] { puts $f "S [get_full_name $p] [get_property $p arrival_max_rise] [get_property $p arrival_min_rise]" }
close $f
source pg.tcl
exit
