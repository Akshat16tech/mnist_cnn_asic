read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
puts "BEGIN worst5"
if {[catch {report_checks -path_delay max -group_path_count 8 -endpoint_path_count 1 -format short -digits 4}]} { report_checks -path_delay max -group_count 8 -endpoint_count 1 -format short -digits 4 }
puts "END worst5"
puts "BEGIN clk_latency"; foreach k [all_clocks] { puts "[get_name $k] sources [llength [get_property $k sources]]" }; puts "END clk_latency"
exit
