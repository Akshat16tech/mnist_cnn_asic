puts "### Q worst_setup"
report_checks -path_delay max -digits 4
puts "### Q awvalid_setup"
report_checks -from [get_ports s_awvalid] -to [get_pins _28580_/D] -path_delay max -format full_clock_expanded -digits 4
puts "### Q worst_input_hold"
report_checks -from [all_inputs] -path_delay min -format full_clock_expanded -digits 4
puts "### Q awvalid_hold"
report_checks -from [get_ports s_awvalid] -path_delay min -format full_clock_expanded -digits 4
