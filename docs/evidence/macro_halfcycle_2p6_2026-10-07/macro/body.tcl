set block [ord::get_db_block]; set dbu [$block getDefUnits]
puts "MDBU $dbu"
proc ctr {r} { return [list [expr {([$r xMin] + [$r xMax]) / 2}] [expr {([$r yMin] + [$r yMax]) / 2}]] }
set seen [dict create]
foreach inst [$block getInsts] {
  if {[string match sky130_sram* [[$inst getMaster] getName]] == 0} { continue }
  set b [$inst getBBox]
  puts "MINST [$inst getName] [$b xMin] [$b yMin] [$b xMax] [$b yMax] [$inst getOrient]"
  foreach it [$inst getITerms] {
    set n [$it getNet]
    if {$n eq "NULL" || $n eq ""} { continue }
    set st [$n getSigType]
    if {$st eq "POWER" || $st eq "GROUND"} { continue }
    set xs {}; set ys {}; set nt 0
    foreach o [$n getITerms] { set c [ctr [$o getBBox]]; lappend xs [lindex $c 0]; lappend ys [lindex $c 1]; incr nt }
    foreach o [$n getBTerms] { if {[catch {set c [ctr [$o getBBox]]}] == 0} { lappend xs [lindex $c 0]; lappend ys [lindex $c 1]; incr nt } }
    set hp [expr {[tcl::mathfunc::max {*}$xs] - [tcl::mathfunc::min {*}$xs] + [tcl::mathfunc::max {*}$ys] - [tcl::mathfunc::min {*}$ys]}]
    set len -1; set w [$n getWire]
    if {$w ne "NULL" && $w ne ""} { if {[catch {set len [$w getLength]}]} { set len -2 } }
    puts "MNET [$inst getName] [[$it getMTerm] getName] [$n getName] $hp $len $nt"
  }
}
proc worst {minmax args} {
  set pe [find_timing_paths -path_delay $minmax {*}$args]
  if {[llength $pe] == 0} { return [list none - -] }
  set p [lindex $pe 0]
  foreach q $pe { if {[get_property $q slack] < [get_property $p slack]} { set p $q } }
  return [list [get_property $p slack] [get_full_name [get_property $p startpoint]] [get_full_name [get_property $p endpoint]]]
}
foreach c [get_cells *] {
  if {[string match sky130_sram* [get_property $c ref_name]] == 0} { continue }
  set nm [get_full_name $c]
  puts "MSLK $nm setup_from [worst max -from $c]"
  puts "MSLK $nm setup_to [worst max -to $c]"
  puts "MSLK $nm hold_from [worst min -from $c]"
  puts "MSLK $nm hold_to [worst min -to $c]"
}
puts "MALL setup [worst max]"
puts "MALL hold [worst min]"
exit
