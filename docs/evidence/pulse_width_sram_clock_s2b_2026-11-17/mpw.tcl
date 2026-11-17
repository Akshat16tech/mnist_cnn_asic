read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
puts "BEGIN checks"
if {[catch {report_check_types -min_pulse_width -min_period -digits 4} e]} { puts "ERR report_check_types $e" }
puts "END checks"
puts "BEGIN violators"
if {[catch {report_check_types -min_pulse_width -min_period -violators -digits 4} e]} { puts "ERR violators $e" }
puts "END violators"
foreach p [concat [get_pins -hierarchical */clk0] [get_pins -hierarchical */clk1]] {
  puts "CLKPIN [get_full_name $p] [get_property $p arrival_max_rise] [get_property $p arrival_max_fall] [get_property $p arrival_min_rise] [get_property $p arrival_min_fall]" }
exit
