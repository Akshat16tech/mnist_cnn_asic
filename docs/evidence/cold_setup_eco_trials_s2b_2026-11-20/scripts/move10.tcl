read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_sdc $::env(SDC)
set_propagated_clock [all_clocks]
set_wire_rc -signal -layer met2
set_wire_rc -clock -layer met5
set REGS {_29444_ _29439_ _29443_}
set b [ord::get_db_block]
proc loads {pin} { set n [get_nets -of_objects [get_pins $pin]]; return [get_pins -of_objects $n -filter direction==input] }
proc rs {tag} { estimate_parasitics -placement; foreach c $::REGS { set pe [find_timing_paths -from [get_cells $c] -path_delay max]; puts "RES $tag $c [format %.4f [get_property $pe slack]]" } }
puts "BEGIN m"
rs base
replace_cell _29443_ sky130_fd_sc_hd__dfxtp_4
rs upsize
foreach c $REGS {
  set q [lindex [get_pins -of_objects [get_cells $c] -filter direction==output] 0]
  set sx 0; set sy 0; set k 0
  foreach l [loads [get_full_name $q]] { set xy [[$b findInst [get_full_name [get_cells -of_objects $l]]] getLocation]; incr sx [lindex $xy 0]; incr sy [lindex $xy 1]; incr k }
  set i [$b findInst $c]; set old [$i getLocation]
  set nx [expr {$sx / $k}]; set ny [expr {$sy / $k}]
  $i setLocation $nx $ny
  puts "MOVE $c loads $k from [expr {[lindex $old 0]/1000.0}],[expr {[lindex $old 1]/1000.0}] to [expr {$nx/1000.0}],[expr {$ny/1000.0}] dist [format %.1f [expr {(abs($nx-[lindex $old 0])+abs($ny-[lindex $old 1]))/1000.0}]]"
}
rs moved
puts "END m"
exit
