foreach c {hold208 hold191 hold209 hold192 hold193 hold194 hold168 hold151 hold156} {
  puts "### CELL $c"
  report_checks -through [get_pins $c/X] -path_delay min -format end -group_count 60 -endpoint_count 1 -digits 4
}
