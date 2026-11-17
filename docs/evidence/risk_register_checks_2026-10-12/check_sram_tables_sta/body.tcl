set B sky130_sram_1kbyte_1rw1r_8x1024_8
set srams {}
foreach c [get_cells *] { if {[get_property $c ref_name] eq $B} { lappend srams $c } }
puts "MARK srams [llength $srams]"
set cls [dict create]
foreach c $srams {
  foreach p [get_pins -of_objects $c] {
    set n [get_full_name $p]
    if {[regexp {/((clk0|clk1|csb0|csb1|web0|wmask0|addr0|addr1|din0|dout1)(\[[0-9]+\])?)$} $n -> port k]} {
      set v {}
      foreach q {slew_max_rise slew_max_fall slew_min_rise slew_min_fall slack_max slack_min} {
        if {[catch {set x [get_property $p $q]}]} { set x ERR }
        lappend v $x
      }
      puts "PIN [get_full_name $c] $port [join $v { }]"
      dict lappend cls $k $p
    }
  }
}
foreach k {addr0 addr1} {
  foreach d {max min} {
    puts "MARK path $k $d"
    if {[dict exists $cls $k]} {
      if {[catch {report_checks -to [dict get $cls $k] -path_delay $d -format full_clock_expanded -fields {slew input_pins} -digits 4} e]} { puts "REPORT_ERR $e" }
    } else { puts "REPORT_ERR no $k pins" }
    puts "MARK end"
  }
}
