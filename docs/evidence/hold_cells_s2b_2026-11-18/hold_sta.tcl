proc out {s} { puts $s; flush stdout }
set n 0; set e 0
foreach c [get_cells hold*] {
  set nm [get_full_name $c]
  if {[catch {set pes [find_timing_paths -through [get_pins $nm/X] -path_delay min -group_count 1]} err]} { incr e; continue }
  foreach pe $pes {
    out [format "H %s %.4f %s %s" $nm [get_property $pe slack] [get_full_name [get_property $pe startpoint]] [get_full_name [get_property $pe endpoint]]]
    incr n
  }
}
out "paths $n errors $e"
out "STAGE done"
