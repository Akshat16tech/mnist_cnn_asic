proc ws {pe} { if {[llength $pe] == 0} { return none }; set s 1e9; foreach p $pe { set v [get_property $p slack]; if {$v < $s} { set s $v } }; return [format %.4f $s] }
set sram [get_cells {*u_sram}]
puts "RESULT srams [llength $sram]"
set cls(addr) {}; set cls(din) {}; set cls(ctl) {}; set cls(dout) {}
foreach c $sram { foreach p [get_pins -of_objects $c] { set n [get_property $p lib_pin_name]
  if {[regexp {^addr[01]} $n]} { lappend cls(addr) $p } elseif {[regexp {^din0} $n]} { lappend cls(din) $p } elseif {[regexp {^(csb|web|wmask)} $n]} { lappend cls(ctl) $p } elseif {[regexp {^dout} $n]} { lappend cls(dout) $p } } }
foreach k {addr din ctl dout} { puts "RESULT pins $k [llength $cls($k)]" }
set np 0; foreach k [all_clocks] { if {[get_property $k is_propagated]} { incr np } }
puts "RESULT clocks [llength [all_clocks]] propagated $np"
foreach d {max min} { if {[catch {report_worst_slack -$d -digits 4} e]} { puts "RESULT err report_worst_slack -$d: $e" } }
foreach d {max min} {
  if {[catch {find_timing_paths -path_delay $d -group_count 1000000 -endpoint_count 1 -slack_max 0} vp]} { puts "RESULT err tns $d: $vp"; continue }
  set t 0.0; foreach p $vp { set t [expr {$t + [get_property $p slack]}] }
  puts "RESULT tns $d [format %.4f $t] endpoints [llength $vp]"
}
foreach k {addr din ctl} { foreach d {max min} { puts "RESULT to_$k $d [ws [find_timing_paths -to $cls($k) -path_delay $d]]" } }
foreach d {max min} { puts "RESULT from_dout $d [ws [find_timing_paths -from $cls(dout) -path_delay $d]]" }
if {[info exists ::env(FULLPATH)]} {
  puts "MARK path"
  report_checks -to $cls(addr) -path_delay $::env(FULLPATH) -format full_clock_expanded -fields {slew cap fanout} -digits 4
  puts "MARK end"
}
