read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
proc pv {p q} { if {[catch {set v [format %.4f [get_property $p $q]]}]} { return ERR }; return $v }
proc esc {s} { return [string map [list "\[" "\\\[" "\]" "\\\]"] $s] }
foreach p [concat [get_pins -hierarchical */clk0] [get_pins -hierarchical */clk1]] { puts "SRAMPIN [get_full_name $p] late_r [pv $p arrival_max_rise] early_r [pv $p arrival_min_rise] late_f [pv $p arrival_max_fall] early_f [pv $p arrival_min_fall] slew_r [pv $p slew_max_rise] slew_f [pv $p slew_max_fall]" }
foreach n {_29279_/CLK _29726_/CLK _29428_/CLK _29236_/CLK} { set p [get_pins $n]; puts "CLKPIN $n late_r [pv $p arrival_max_rise] early_r [pv $p arrival_min_rise] slew_r [pv $p slew_max_rise]" }
foreach n {eco_s65 eco_s66 eco_s67 eco_s68 eco_s69} { if {[catch {set p [get_pins $n/X]}]} { puts "ECOBUF $n missing" } else { puts "ECOBUF $n/X late_r [pv $p arrival_max_rise] slew_r [pv $p slew_max_rise]" } }
puts "BEGIN useful"
report_checks -from [get_pins _29726_/CLK] -path_delay max -format end -digits 4
report_checks -to [get_pins _29726_/D] -path_delay min -format end -digits 4
puts "END useful"
set blk [ord::get_db_block]
foreach nn {clk clknet_5_10__leaf_clk clknet_5_21__leaf_clk clknet_5_0__leaf_clk} {
  set n [$blk findNet $nn]; if {$n eq "NULL"} { puts "LEAF $nn missing"; continue }
  foreach bt [$n getBTerms] { puts "LEAF $nn port [$bt getName]" }
  foreach it [$n getITerms] { set i [$it getInst]; lassign [$i getLocation] x y; set pin "[$i getName]/[[$it getMTerm] getName]"; set ar ERR; catch {set ar [pv [get_pins [esc $pin]] arrival_max_rise]}; puts "LEAF $nn $pin [[$i getMaster] getName] [expr {$x/1000.0}] [expr {$y/1000.0}] $ar" }
}
set cn 0; array set drv {}
foreach n [$blk getNets] { if {[$n getSigType] eq "CLOCK"} { incr cn; foreach it [$n getITerms] { if {[$it isOutputSignal]} { set m [[[$it getInst] getMaster] getName]; if {[info exists drv($m)]} { incr drv($m) } else { set drv($m) 1 } } } } }
puts "SIGCLOCK nets $cn"; foreach m [lsort [array names drv]] { puts "SIGCLOCK drv $m $drv($m)" }
proc trace {pin} { set blk [ord::get_db_block]; set it [$blk findITerm $pin]; if {$it eq "NULL"} { puts "LEVELS $pin notfound"; return }; set lv 0; set path {}
  while {$lv < 40} { set n [$it getNet]; if {$n eq "NULL"} break; set d ""; foreach t [$n getITerms] { if {[$t isOutputSignal]} { set d $t } }
    if {$d eq ""} { lappend path "port:[$n getName]"; break }; set i [$d getInst]; lappend path "[$i getName]:[[$i getMaster] getName]"; incr lv
    set it ""; foreach t [$i getITerms] { if {[$t isInputSignal]} { set it $t; break } }; if {$it eq ""} break }
  puts "LEVELS $pin $lv [join $path { <- }]" }
foreach p {_29279_/CLK _29726_/CLK _29428_/CLK _29236_/CLK} { trace $p }
exit
