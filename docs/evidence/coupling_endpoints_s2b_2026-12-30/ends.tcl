read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
set f [open $::env(OUT) w]; set n 0
foreach p [find_timing_paths -path_delay $::env(SIDE) -group_count 100000 -endpoint_count 1] { puts $f "[format %.6f [get_property $p slack]]\t[get_full_name [get_property $p startpoint]]\t[get_full_name [get_property $p endpoint]]"; incr n }
close $f; puts "RESULT endpoints $n"
exit
