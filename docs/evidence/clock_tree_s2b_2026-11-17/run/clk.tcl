read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
proc slews {p} { set s {}; foreach prop {slew_max_rise slew_max_fall} { if {[catch {lappend s [format %.4f [get_property $p $prop]]} e]} { lappend s "ERR:$e" } }; return $s }
foreach p [concat [get_pins -hierarchical */clk0] [get_pins -hierarchical */clk1]] { puts "SRAMSLEW [get_full_name $p] [slews $p]" }
set w 0; set wp {}; foreach p [get_pins -hierarchical */CLK] { set s [lindex [slews $p] 0]; if {[string is double -strict $s] && $s > $w} { set w $s; set wp [get_full_name $p] } }
puts "FLOPSLEW worst $w $wp"
puts "BEGIN worstpath"; report_checks -path_delay max -format full_clock_expanded -digits 4; puts "END worstpath"
puts "BEGIN skew"; catch {report_clock_skew -setup -digits 4}; catch {report_clock_skew -hold -digits 4}; puts "END skew"
exit
