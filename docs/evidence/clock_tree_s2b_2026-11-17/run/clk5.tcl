read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
proc out {s} { puts $s; flush stdout }
out "STAGE worstpath"
report_checks -path_delay max -format full_clock_expanded -digits 4
out "STAGE useful"
report_checks -from [get_pins _29726_/CLK] -path_delay max -format end -digits 4
report_checks -to [get_pins _29726_/D] -path_delay min -format end -digits 4
out "STAGE sramslew"
foreach p [concat [get_pins -hierarchical */clk0] [get_pins -hierarchical */clk1]] { set r ERR; set f ERR; catch {set r [format %.4f [get_property $p slew_max_rise]]}; catch {set f [format %.4f [get_property $p slew_max_fall]]}; out "SRAMSLEW [get_full_name $p] $r $f" }
out "STAGE done"
exit
