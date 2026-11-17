read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
foreach d {max min} { puts "BEGIN $d"; report_checks -to [all_outputs] -path_delay $d -group_count 1000 -endpoint_count 1 -format end -digits 4; puts "END $d" }
exit
