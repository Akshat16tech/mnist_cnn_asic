read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
set_propagated_clock [all_clocks]
source $::env(FLATLIB)
puts "BEGIN h"
puts "before:"; report_worst_slack -min -digits 4
flat_all
puts "after:"; report_worst_slack -min -digits 4
foreach c $REGS { set pe [find_timing_paths -from [get_cells $c] -path_delay min]; puts "HOLD $c [format %.4f [get_property $pe slack]]" }
puts "END h"
exit
