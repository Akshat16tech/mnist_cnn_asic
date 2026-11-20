read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
set_propagated_clock [all_clocks]
proc pos {n} { set xy [[[ord::get_db_block] findInst $n] getLocation]; return "x=[expr {[lindex $xy 0]/1000.0}] y=[expr {[lindex $xy 1]/1000.0}]" }
puts "BEGIN a"
puts "POS end _29723_ [pos _29723_]"
foreach c {_29444_ _29439_ _29443_} { puts "=== $c [pos $c]"; report_checks -from [get_cells $c] -path_delay max -fields {slew cap fanout} -digits 4 }
puts "END a"
exit
