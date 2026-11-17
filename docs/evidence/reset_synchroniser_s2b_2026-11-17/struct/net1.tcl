read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
set n [get_nets -of_objects [get_pins input1/X]]
puts "NET1 [get_full_name $n] pins [llength [get_pins -of_objects $n]]"
foreach p [get_pins -of_objects $n] { puts "NET1PIN [get_full_name $p] [get_property $p direction] [get_property [get_cells -of_objects $p] ref_name]" }
exit
