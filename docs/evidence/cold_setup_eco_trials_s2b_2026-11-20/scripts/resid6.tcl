read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
set_propagated_clock [all_clocks]
puts "BEGIN r"
report_worst_slack -max -digits 4
set_false_path -from [get_cells _29279_]
puts "residue without rq_x_r4:"
report_worst_slack -max -digits 4
report_tns -digits 4
report_checks -path_delay max -digits 4
puts "END r"
exit
