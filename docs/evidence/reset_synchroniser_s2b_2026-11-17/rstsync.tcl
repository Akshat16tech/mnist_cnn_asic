read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
if {[catch {sta::set_recovery_removal_checks_enabled 1} e]} { puts "RR enable error $e" } else { puts "RR enabled" }
proc ws {pe} { if {[llength $pe] == 0} { return none }; set s 1e9; foreach p $pe { set v [get_property $p slack]; if {$v < $s} { set s $v } }; return [format %.4f $s] }
set apins {}
foreach c [get_cells *] { foreach p [get_pins -of_objects $c] { if {[regexp {^(SET_B|RESET_B|SET|RESET)$} [get_property $p lib_pin_name]]} { lappend apins $p } } }
puts "ASYNC count [llength $apins]"
foreach p $apins { set c [get_cells -of_objects $p]
  puts "ASYNC [get_full_name $p] [get_property $c ref_name] removal [ws [find_timing_paths -to $p -path_delay min]] recovery [ws [find_timing_paths -to $p -path_delay max]]" }
set neg [find_timing_paths -path_delay min -slack_max 0 -group_count 100000 -endpoint_count 1]
puts "NEGMIN count [llength $neg]"
foreach p $neg { puts "NEGMIN [get_full_name [get_property $p endpoint]] [format %.4f [get_property $p slack]]" }
set negx [find_timing_paths -path_delay max -slack_max 0 -group_count 100000 -endpoint_count 1]
puts "NEGMAX count [llength $negx]"
if {[info exists ::env(STRUCT)] && $::env(STRUCT) eq "1"} {
  foreach e [all_fanout -from [get_ports rst] -endpoints_only -flat] { puts "RSTEND [get_full_name $e]" }
  foreach c [all_fanout -from [get_ports rst] -only_cells -flat] { puts "RSTCELL [get_full_name $c] [get_property $c ref_name]" }
  foreach f {_29161_ _29162_} { foreach pn {D Q CLK SET_B} { set p [get_pins $f/$pn]; set n [get_nets -of_objects $p]; set d [get_pins -of_objects $n -filter "direction == output"]
    puts "CONN $f/$pn net [get_full_name $n] driver [get_full_name $d] [get_property [get_cells -of_objects $d] ref_name] loads [llength [get_pins -of_objects $n -filter {direction == input}]]" } }
  set q [get_nets -of_objects [get_pins _29162_/Q]]; set na 0
  foreach l [get_pins -of_objects $q -filter {direction == input}] { if {[regexp {^(SET_B|RESET_B|SET|RESET)$} [get_property $l lib_pin_name]]} { incr na } }
  puts "SYNCQ net [get_full_name $q] async loads $na"
  foreach e [all_fanout -from [get_pins _29162_/Q] -endpoints_only -flat] { if {[regexp {^(SET_B|RESET_B|SET|RESET)$} [get_property $e lib_pin_name]]} { puts "SYNCQ async endpoint [get_full_name $e]" } }
  puts "SYNCQ endpoints [llength [all_fanout -from [get_pins _29162_/Q] -endpoints_only -flat]]"
}
exit
