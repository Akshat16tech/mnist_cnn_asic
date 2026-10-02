foreach {name mode} {bug asis fixhalf half} {
  load $name
  box 0um 0um 1um 1um
  paint metal1
  box 0um 0um 2200um 2200um
  set b [box values]
  if {$mode == "half"} { set b [list [expr {[lindex $b 0]/2}] [expr {[lindex $b 1]/2}] [expr {[lindex $b 2]/2}] [expr {[lindex $b 3]/2}]] }
  property FIXED_BBOX $b
  puts "PRB $name: set with {$b}, read back {[property FIXED_BBOX]}"
  save $name
  gds write $name.gds
}
quit -noprompt
