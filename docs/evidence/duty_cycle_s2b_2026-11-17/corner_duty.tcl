read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
proc ws {pe} { if {[llength $pe] == 0} { return none }; set s 1e9; foreach p $pe { set v [get_property $p slack]; if {$v < $s} { set s $v } }; return [format %.4f $s] }
set ins {}; set outs {}
foreach c [get_cells {*u_sram}] { foreach p [get_pins -of_objects $c] { set n [get_property $p lib_pin_name]
  if {[regexp {^(addr|din0|csb|web|wmask)} $n]} { lappend ins $p } elseif {[regexp {^dout} $n]} { lappend outs $p } } }
puts "RESULT n_in [llength $ins]"
puts "RESULT n_out [llength $outs]"
puts "RESULT setup [ws [find_timing_paths -path_delay max]]"
puts "RESULT hold [ws [find_timing_paths -path_delay min]]"
puts "RESULT in_setup [ws [find_timing_paths -to $ins -path_delay max]]"
puts "RESULT in_hold [ws [find_timing_paths -to $ins -path_delay min]]"
puts "RESULT dout_setup [ws [find_timing_paths -from $outs -path_delay max]]"
puts "RESULT dout_hold [ws [find_timing_paths -from $outs -path_delay min]]"
exit
