set B sky130_sram_1kbyte_1rw1r_8x1024_8
set NAMED {u_feat_buf.g_sram[7].u_sram/clk1}
set srams {}
foreach c [get_cells *] { if {[get_property $c ref_name] eq $B} { lappend srams $c } }
puts "MARK srams [llength $srams]"
puts "MARK end"
set worst [dict create]
set dout {}
set named {}
foreach c $srams {
  foreach p [get_pins -of_objects $c] {
    set n [get_full_name $p]
    if {[regexp {/((clk0|clk1|csb0|csb1|web0|wmask0|addr0|addr1|din0|dout1)(\[[0-9]+\])?)$} $n -> port k]} {
      set v {}
      foreach q {slew_max_rise slew_max_fall slew_min_rise slew_min_fall} { if {[catch {set x [get_property $p $q]}]} { set x ERR }; lappend v $x }
      puts "PIN [get_full_name $c] $port [join $v { }]"
      set s 0.0
      foreach x [lrange $v 0 1] { if {[string is double -strict $x] && $x > $s} { set s $x } }
      if {[dict exists $worst $k] == 0 || $s > [lindex [dict get $worst $k] 1]} { dict set worst $k [list $p $s] }
      if {$k eq "dout1"} { lappend dout $p }
      if {$n eq $NAMED} { set named $p }
    }
  }
}
puts "MARK violators"
if {[catch {report_check_types -max_slew -violators -digits 4} e]} { puts "REPORT_ERR $e" }
puts "MARK end"
set targets {}
if {[llength $named]} { lappend targets [list NAMED $named] } else { puts "MARK verbose NAMED missing"; puts "REPORT_ERR pin $NAMED not found"; puts "MARK end" }
foreach k {clk0 clk1 csb0 csb1 web0 din0} { if {[dict exists $worst $k]} { lappend targets [list $k [lindex [dict get $worst $k] 0]] } }
foreach t $targets {
  set p [lindex $t 1]
  puts "MARK verbose [lindex $t 0] [get_full_name $p]"
  if {[catch {report_check_types -max_slew -verbose -digits 4 -net [get_nets -of_objects $p]} e]} { puts "REPORT_ERR $e" }
  puts "MARK end"
}
foreach d {max min} {
  puts "MARK dout $d"
  if {[catch {report_checks -through $dout -path_delay $d -format full_clock_expanded -fields {cap slew input_pins} -digits 4} e]} { puts "REPORT_ERR $e" }
  puts "MARK end"
}
