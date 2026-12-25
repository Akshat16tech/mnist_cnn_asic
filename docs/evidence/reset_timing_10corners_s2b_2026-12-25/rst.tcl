source load.tcl
if {[catch {sta::set_recovery_removal_checks_enabled 1} e]} { puts "ENABLE error $e" }
proc ws {pe} { if {[llength $pe] == 0} { return none }; set s 1e9; foreach p $pe { set v [get_property $p slack]; if {$v < $s} { set s $v } }; return [format %.4f $s] }
puts "GATE $c setup [ws [find_timing_paths -path_delay max]]"
foreach f {_29161_ _29162_} { set p [get_pins $f/SET_B]
  puts "RST $c $f removal [ws [find_timing_paths -to $p -path_delay min]] recovery [ws [find_timing_paths -to $p -path_delay max]]" }
set d [get_pins _29162_/D]
puts "STG $c setup [ws [find_timing_paths -from [get_cells _29161_] -to $d -path_delay max]] hold [ws [find_timing_paths -from [get_cells _29161_] -to $d -path_delay min]]"
puts "REL $c setup [ws [find_timing_paths -from [get_cells _29162_] -path_delay max]] hold [ws [find_timing_paths -from [get_cells _29162_] -path_delay min]]"
foreach m {max min} { puts "PATH $c $m"; report_checks -from [get_cells _29162_] -path_delay $m -format full_clock_expanded -digits 4 }
puts "TCL DONE"
