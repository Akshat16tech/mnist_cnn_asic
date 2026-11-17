read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
puts "STAGE hold_ff"
report_checks -to [get_pins _29726_/D] -path_delay min -format end -digits 4
report_checks -path_delay min -format end -digits 4
puts "STAGE done"
exit
