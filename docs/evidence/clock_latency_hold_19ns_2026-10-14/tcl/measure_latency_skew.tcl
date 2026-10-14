# Clock-sink latency, clock nets and drivers, hold skew report, and (min_ff) capture endpoint of every hold cell.
proc fn {o} { return [get_full_name $o] }
set per [get_property [lindex [all_clocks] 0] period]
set pf [open $OUT/period.txt w]; puts $pf $per; close $pf
set fl [lindex [get_pins */CLK] 0]
if {[catch {set a [get_property $fl arrival_max_rise]} e]} { puts "PROBE_FAIL arrival property: $e"; exit }
puts "PROBE_OK [fn $fl] arrival_max_rise $a period $per"
set f [open $OUT/sinks.tsv w]
puts $f "pin\tgroup\tmaster\tnet\tdriver\tdriver_master\tarr_max_rise\tarr_max_fall\tarr_min_rise\tarr_min_fall"
set n 0
foreach {pat grp} {*/CLK flop */clk0 sram_clk0 */clk1 sram_clk1} {
  foreach p [get_pins -quiet $pat] {
    set m [get_property [get_cells -of_objects $p] ref_name]
    if {$grp eq "flop" && [regexp {__(df|edf|sdf)} $m] == 0} continue
    if {$grp ne "flop" && [string match *sky130_sram* $m] == 0} continue
    set net [get_nets -quiet -of_objects $p]; set nn -; set dn -; set dm -
    if {[llength $net]} {
      set nn [fn $net]
      set d [get_pins -quiet -of_objects $net -filter "direction==output"]
      if {[llength $d]} { set dc [get_cells -of_objects [lindex $d 0]]; set dn [fn $dc]; set dm [get_property $dc ref_name] }
    }
    set v {}
    foreach k {arrival_max_rise arrival_max_fall arrival_min_rise arrival_min_fall} { if {[catch {lappend v [get_property $p $k]}]} { lappend v NA } }
    puts $f "[fn $p]\t$grp\t$m\t$nn\t$dn\t$dm\t[join $v \t]"; incr n
  }
}
close $f; puts "SINKS $n"
puts "### SKEW_HOLD"; report_clock_skew -hold -digits 4; puts "### END_SKEW_HOLD"
puts "### SKEW_SETUP"; report_clock_skew -setup -digits 4; puts "### END_SKEW_SETUP"
if {$DO_HOLDS} {
  set h [open $OUT/holds.tsv w]; puts $h "hold\tendpoint\tslack"; set nh 0; set nf 0
  foreach c [get_cells -quiet hold*] {
    set hp [get_pins -quiet [fn $c]/X]
    if {[llength $hp] == 0} { incr nf; continue }
    if {[catch {set pe [lindex [find_timing_paths -through $hp -path_delay min -group_path_count 1 -endpoint_path_count 1] 0]} e] || $pe eq ""} { incr nf; continue }
    if {[catch {puts $h "[fn $c]\t[fn [get_property $pe endpoint]]\t[get_property $pe slack]"} e]} { if {$nf == 0} { puts "HOLD_PROBE_FAIL $e" }; incr nf; continue }
    incr nh
  }
  close $h; puts "HOLDS_TRACED $nh FAILED $nf"
}
