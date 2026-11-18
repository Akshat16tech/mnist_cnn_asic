proc out {s} { puts $s; flush stdout }
set fl {}; set sr {}
foreach c [all_registers -cells] { set r ""; catch {set r [get_property $c ref_name]}; if {[string match *sram* $r]} { lappend sr $c } else { lappend fl $c } }
if {[llength $sr] == 0} { set sr [get_cells {*u_sram}] }
out "SETS flops [llength $fl] srams [llength $sr] inputs [llength [all_inputs]] outputs [llength [all_outputs]]"
proc top2 {name args} {
  foreach d {max min} {
    if {[catch {set pes [find_timing_paths {*}$args -path_delay $d -group_count 2 -endpoint_count 1 -sort_by_slack]} e]} { out "PG $name $d ERR [string range $e 0 80]"; continue }
    set i 0
    foreach pe $pes { incr i; set sp ?; set ep ?; catch {set sp [get_full_name [get_property $pe startpoint]]}; catch {set ep [get_full_name [get_property $pe endpoint]]}; out "PG $name $d $i [format %.4f [get_property $pe slack]] $sp $ep" }
    if {$i == 0} { out "PG $name $d 0 none" }
  }
}
top2 all
top2 reg2reg -from $fl -to $fl
top2 reg2sram -from $fl -to $sr
top2 sram2reg -from $sr -to $fl
top2 in2reg -from [all_inputs] -to $fl
top2 in2sram -from [all_inputs] -to $sr
top2 reg2out -from $fl -to [all_outputs]
top2 sram2out -from $sr -to [all_outputs]
out "STAGE done"
