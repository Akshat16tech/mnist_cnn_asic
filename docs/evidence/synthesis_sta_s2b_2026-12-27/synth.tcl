foreach f [split $::env(T_LIBS) "|"] { read_liberty $f }
read_verilog $::env(T_NL); link_design mnist_cnn_top; read_sdc $::env(T_SDC); unset_propagated_clock [all_clocks]
proc ws {pe} { if {[llength $pe] == 0} { return none }; set s 1e9; foreach p $pe { set v [get_property $p slack]; if {$v < $s} { set s $v } }; return [format %.4f $s] }
set c $::env(T_C); set ok 1
foreach {d want} [list max $::env(T_MAX) min $::env(T_MIN)] {
  set v [ws [find_timing_paths -path_delay $d]]; puts "GATE $c $d $v, step 12 has $want"
  if {$v eq "none" || abs($v - $want) > 0.0015} { set ok 0 }
}
if {$ok == 0} { puts "STOP $c does not repeat step 12"; exit 2 }
foreach {d cells} {max {_29726_ _29804_ _29279_} min {_29364_ _29361_}} {
  foreach x $cells { if {[catch {puts "END $c $d $x/D [ws [find_timing_paths -path_delay $d -to [get_pins $x/D]]]"} e]} { puts "END $c $d $x/D not read: $e" } }
}
foreach n {_11016_} { if {[catch {puts "NET $c $n pins [llength [get_pins -of_objects [get_nets $n]]]"} e]} { puts "NET $c $n not read: $e" } }
puts "WORSTMAX"; report_checks -path_delay max -fields {slew cap fanout} -digits 4
puts "WORSTMIN"; report_checks -path_delay min -fields {slew cap fanout} -digits 4
puts "POWER"; report_power -digits 6
puts "TCL DONE $c"; exit
