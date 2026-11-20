read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
proc loads {pin} { set n [get_nets -of_objects [get_pins $pin]]; return [get_pins -of_objects $n -filter direction==input] }
proc walk {pin depth drv} {
  foreach l [loads $pin] {
    set c [get_cells -of_objects $l]; set inst [get_full_name $c]
    if {[regexp {^(fanout|max_cap|wire)} $inst]} { walk "$inst/X" [expr {$depth + 1}] $inst } else {
      set o [get_pins -of_objects $c -filter direction==output]
      set s [get_property [lindex $o 0] slack_max]
      puts "LEAF L$depth $drv $inst [get_property $c ref_name] $s"
    }
  }
}
puts "BEGIN leaves"; walk _29279_/Q 0 Q; puts "END leaves"
puts "BEGIN path"
report_checks -from [get_pins _29279_/CLK] -path_delay max -fields {slew cap fanout} -digits 4
puts "END path"
exit
