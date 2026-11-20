read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
set_propagated_clock [all_clocks]
puts "BEGIN h"
puts "before:"; report_worst_slack -min -digits 4
report_checks -from [get_cells _29279_] -path_delay min -digits 4
set n1 [get_nets -of_objects [get_pins fanout2938/X]]
foreach b {fanout2936 fanout2935 fanout2934} { set old [get_nets -of_objects [get_pins $b/A]]; disconnect_pin $old $b/A; connect_pin $n1 $b/A }
replace_cell fanout2934 sky130_fd_sc_hd__buf_8
puts "after:"; report_worst_slack -min -digits 4
report_checks -from [get_cells _29279_] -path_delay min -digits 4
puts "END h"
exit
