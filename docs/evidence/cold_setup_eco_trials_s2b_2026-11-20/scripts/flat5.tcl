read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_sdc $::env(SDC)
set_propagated_clock [all_clocks]
set_wire_rc -signal -layer met2
set_wire_rc -clock -layer met5
proc show {tag} {
  estimate_parasitics -placement
  puts "RES $tag wns=[format %.4f [sta::worst_slack_cmd max]] tns=[format %.4f [sta::total_negative_slack_cmd max]]"
  foreach n {_18113_ _18241_ _18436_ _18439_ _18665_ _18666_ _18554_} {
    set o [lindex [get_pins -of_objects [get_cells $n] -filter direction==output] 0]
    puts "RES $tag $n [format %.4f [get_property $o slack_max]]"
  }
  foreach b {fanout2938 fanout2934} { puts "RES $tag $b arr=[format %.4f [get_property [get_pins $b/X] arrival_max_rise]]" }
}
puts "BEGIN flat"
show before
set n1 [get_nets -of_objects [get_pins fanout2938/X]]
foreach b {fanout2936 fanout2935 fanout2934} {
  set old [get_nets -of_objects [get_pins $b/A]]
  disconnect_pin $old $b/A
  connect_pin $n1 $b/A
}
replace_cell fanout2934 sky130_fd_sc_hd__buf_8
show after
report_checks -from [get_pins _29279_/CLK] -path_delay max -fields {slew cap fanout} -digits 4
puts "END flat"
exit
