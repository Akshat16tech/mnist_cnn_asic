read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
set_propagated_clock [all_clocks]
puts "BEGIN h"
puts "before:"; report_worst_slack -min -digits 4
set f [open $::env(EDITS)]; set k 0
while {[gets $f line] >= 0} { lassign $line bj h; set old [get_nets -of_objects [get_pins $bj/A]]; disconnect_pin $old $bj/A; connect_pin [get_nets -of_objects [get_pins $h/X]] $bj/A; incr k }
close $f; puts "applied $k"
puts "after:"; report_worst_slack -min -digits 4
foreach c {_29279_ _29444_ _29443_ _29439_ _29293_ _29440_} { set pe [find_timing_paths -from [get_cells $c] -path_delay min]; puts "HOLD $c [format %.4f [get_property $pe slack]]" }
puts "END h"
exit
