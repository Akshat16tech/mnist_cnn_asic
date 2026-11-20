read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
set_propagated_clock [all_clocks]
report_worst_slack -max -digits 4
report_worst_slack -min -digits 4
puts "BEGIN cap"
report_check_types -max_capacitance -violators
puts "END cap"
exit
