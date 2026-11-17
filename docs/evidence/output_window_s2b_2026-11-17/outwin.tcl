read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
set mx {}; set mn {}
foreach d {max min} {
  set ps [find_timing_paths -to [all_outputs] -path_delay $d -group_count 1000 -endpoint_count 1]
  puts "PATHS $d [llength $ps]"
  foreach p $ps { if {[catch {set a [get_property $p arrival]} e]} { puts "ERR arrival $e"; break }
    puts "ARR $d [get_full_name [get_property $p endpoint]] [format %.4f $a] [format %.4f [get_property $p slack]]" } }
exit
