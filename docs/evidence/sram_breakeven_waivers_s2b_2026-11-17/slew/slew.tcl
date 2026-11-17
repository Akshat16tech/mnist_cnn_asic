proc out {s} { puts $s; flush stdout }
set n 0; set o04 0; set o077 0; set w 0; set mn 1e9
foreach c [get_cells {*u_sram}] { foreach p [get_pins -of_objects $c] { if {[regexp {^addr[01]} [get_property $p lib_pin_name]]} { incr n
  set r [get_property $p slew_max_rise]; set f [get_property $p slew_max_fall]; set m [expr {max($r,$f)}]
  if {$m > $w} { set w $m }; if {$m < $mn} { set mn $m }; if {$m > 0.04} { incr o04 }; if {$m > 0.077} { incr o077 } } } }
out "SLEW addr_pins $n over_0.04 $o04 over_0.077 $o077 min [format %.4f $mn] max [format %.4f $w]"
set_max_transition 0.75 [current_design]
out "BEGIN viol"; report_check_types -max_slew -violators -digits 4; out "END viol"
exit
