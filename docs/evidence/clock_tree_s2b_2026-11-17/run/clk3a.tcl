read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
proc out {s} { puts $s; flush stdout }
proc pv {p q} { if {[catch {set v [format %.4f [get_property $p $q]]}]} { return ERR }; return $v }
out "STAGE sram"
foreach p [concat [get_pins -hierarchical */clk0] [get_pins -hierarchical */clk1]] { out "SRAMPIN [get_full_name $p] late_r [pv $p arrival_max_rise] early_r [pv $p arrival_min_rise] late_f [pv $p arrival_max_fall] early_f [pv $p arrival_min_fall] slew_r [pv $p slew_max_rise] slew_f [pv $p slew_max_fall]" }
out "STAGE clkpin"
foreach n {_29279_/CLK _29726_/CLK _29428_/CLK _29236_/CLK _29781_/CLK} { set p [get_pins $n]; out "CLKPIN $n late_r [pv $p arrival_max_rise] early_r [pv $p arrival_min_rise] slew_r [pv $p slew_max_rise]" }
out "STAGE eco"
foreach n {eco_s65 eco_s66 eco_s67 eco_s68 eco_s69} { if {[catch {set p [get_pins $n/X]}]} { out "ECOBUF $n missing" } else { out "ECOBUF $n/X late_r [pv $p arrival_max_rise] slew_r [pv $p slew_max_rise]" } }
out "STAGE useful"
report_checks -from [get_pins _29726_/CLK] -path_delay max -format end -digits 4
report_checks -to [get_pins _29726_/D] -path_delay min -format end -digits 4
out "STAGE done"
exit
