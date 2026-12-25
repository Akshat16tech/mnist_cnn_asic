read_liberty $::env(T_STD); read_liberty $::env(T_SRAM); read_verilog $::env(T_NL); link_design mnist_cnn_top; read_sdc $::env(T_SDC)
unset_propagated_clock [all_clocks]
proc ws {pe} { if {[llength $pe] == 0} { return none }; set s 1e9; foreach p $pe { set v [get_property $p slack]; if {$v < $s} { set s $v } }; return [format %.4f $s] }
set w [ws [find_timing_paths -path_delay max]]
puts "GATE nom_ss setup $w, flow step 12 has -22.6414"
if {$w eq "none" || abs($w + 22.6414) > 0.00015} { puts "STOP the gate does not reproduce step 12"; exit 2 }
puts "GATEPATH"; report_checks -path_delay max -fields {slew cap fanout} -digits 4
set_case_analysis 0 [get_pins _29162_/Q]
puts "RESULT reset held at 0, setup [ws [find_timing_paths -path_delay max]]"
puts "RESULTPATH"; report_checks -path_delay max -fields {slew cap fanout} -digits 4
puts "RESULT _29279_ to _29726_, setup [ws [find_timing_paths -from [get_cells _29279_] -to [get_pins _29726_/D] -path_delay max]]"
puts "SIGNOFFPATH"; report_checks -path_delay max -from [get_cells _29279_] -to [get_pins _29726_/D] -fields {slew cap fanout} -digits 4
puts "TCL DONE"; exit
