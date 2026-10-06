foreach i [get_cells *] { if {[string match sky130_sram* [get_property $i ref_name]]} { puts "MSRAM [get_full_name $i]" } }
puts "MSLEWCOUNT [sta::max_slew_violation_count]"
report_check_types -max_slew -violators
