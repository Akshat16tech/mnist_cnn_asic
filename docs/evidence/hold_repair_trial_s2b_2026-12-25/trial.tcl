proc t_state {name} {
  set b [[[ord::get_db] getChip] getBlock]; set bare 0
  foreach n [$b getNets] { if {[$n getSigType] in {SIGNAL CLOCK} && [llength [$n getITerms]] > 1 && [$n getWire] eq "NULL"} { incr bare } }
  puts "STATE $name: cells [llength [$b getInsts]], nets [llength [$b getNets]], signal nets with no wire $bare"
  puts "HOLD $name:"; report_worst_slack -min -digits 4
  puts "SETUP $name:"; report_worst_slack -max -digits 4
}
proc t_try {name args} {
  puts "TRY $name: $args"
  if {[catch {uplevel #0 $args} m]} { puts "STOPPED $name: $m"; return 0 }
  puts "RAN $name: $m"; return 1
}
read_liberty $::env(T_LIB)
read_liberty $::env(T_SRAM)
read_db in.odb
read_spef in.spef
read_sdc $::env(T_SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
t_state before
if {$::env(T_RUN) eq "A"} {
  set ok [t_try A repair_timing -hold -verbose]
} else {
  set ok [t_try B repair_timing -hold -hold_margin $::env(T_MARGIN) -verbose]
  if {!$ok} {
    t_try rc-signal set_wire_rc -signal -layer met2; t_try rc-clock set_wire_rc -clock -layer met5
    if {[t_try B-estimate estimate_parasitics -placement]} { t_state estimated; set ok [t_try B-again repair_timing -hold -hold_margin $::env(T_MARGIN) -verbose] }
  }
}
t_state after
t_try placement check_placement -verbose
t_try save write_db out_$::env(T_RUN).odb
puts "TCL DONE"
