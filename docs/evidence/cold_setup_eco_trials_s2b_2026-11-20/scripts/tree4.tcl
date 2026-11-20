read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
set_propagated_clock [all_clocks]
puts "BEGIN pos"
report_worst_slack -max -digits 4
report_tns -digits 4
set b [ord::get_db_block]
foreach n {_29279_ fanout2938 fanout2937 fanout2936 fanout2935 fanout2934 _18113_ _18241_ _18436_ _18439_ _18665_ _18666_ _18554_} {
  set i [$b findInst $n]; set xy [$i getLocation]
  set c [get_cells $n]; set o [lindex [get_pins -of_objects $c -filter direction==output] 0]
  puts "POS $n [get_property $c ref_name] x=[expr {[lindex $xy 0]/1000.0}] y=[expr {[lindex $xy 1]/1000.0}] slack=[get_property $o slack_max]"
}
puts "END pos"
exit
