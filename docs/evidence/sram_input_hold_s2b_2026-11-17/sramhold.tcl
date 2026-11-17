read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
proc ws {pe} { if {[llength $pe] == 0} { return none }; set s 1e9; foreach p $pe { set v [get_property $p slack]; if {$v < $s} { set s $v } }; return [format %.4f $s] }
puts "RESULT hold [ws [find_timing_paths -path_delay min]]"
foreach c [get_cells {*u_sram}] { set nm [get_full_name $c]
  foreach g {addr din csb web wmask} { set ps {}
    foreach p [get_pins -of_objects $c] { if {[regexp "^$g" [get_property $p lib_pin_name]]} { lappend ps $p } }
    puts "HOLD $nm $g [llength $ps] [ws [find_timing_paths -to $ps -path_delay min -group_count 1000 -endpoint_count 1]]" }
  foreach cp {clk0 clk1} { set p [get_pins $nm/$cp]; set d [get_pins -of_objects [get_nets -of_objects $p] -filter "direction == output"]
    puts "CLK $nm/$cp [get_full_name $d] [get_property [get_cells -of_objects $d] ref_name] [format %.4f [get_property $p arrival_min_rise]]" } }
exit
