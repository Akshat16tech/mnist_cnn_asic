read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ss_100C_1v60.lib}
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib}
read_db {pnr/openlane/runs/so_ef854d9_eco2/final/odb/mnist_cnn_top.odb}
read_spef {pnr/openlane/runs/so_ef854d9_eco2/final/spef/max/mnist_cnn_top.max.spef}
read_sdc syn/constraints.sdc
set_propagated_clock [all_clocks]
set clk [lindex [all_clocks] 0]
set MODE setup
set srams {}
foreach i [get_cells *] { if {[string match sky130_sram* [get_property $i ref_name]]} { lappend srams $i } }
puts "RESULT sram_count [llength $srams]"
proc worst {minmax args} {
  set pe [find_timing_paths -path_delay $minmax {*}$args]
  if {[llength $pe] == 0} { return [list none - -] }
  set p [lindex $pe 0]
  foreach q $pe { if {[get_property $q slack] < [get_property $p slack]} { set p $q } }
  return [list [get_property $p slack] [get_full_name [get_property $p startpoint]] [get_full_name [get_property $p endpoint]]]
}
puts "RESULT base_setup_from_sram [worst max -from $srams]"
puts "RESULT base_setup_to_sram   [worst max -to $srams]"
puts "RESULT base_hold_from_sram  [worst min -from $srams]"
puts "RESULT base_hold_to_sram    [worst min -to $srams]"
puts "RESULT base_setup_all       [worst max]"
puts "RESULT base_hold_all        [worst min]"
proc slk {el minmax k} {
  global srams
  set_timing_derate $el -cell_delay $k $srams
  return [lindex [worst $minmax -from $srams] 0]
}
if {$MODE == "setup"} { set el -late; set mm max; set k0 1.05 } else { set el -early; set mm min; set k0 0.95 }
set s0 [slk $el $mm $k0]
puts "RESULT check_at_baseline k=$k0 slack=$s0"
if {$MODE == "setup"} {
  set lo $k0; set hi $k0; set s $s0
  while {$s >= 0 && $hi < 256} { set lo $hi; set hi [expr {$hi * 2}]; set s [slk $el $mm $hi]; puts "RESULT probe k=$hi slack=$s" }
  if {$s >= 0} { puts "RESULT crossing none_up_to_256" } else {
    for {set it 0} {$it < 20} {incr it} { set m [expr {($lo + $hi) / 2.0}]; if {[slk $el $mm $m] >= 0} { set lo $m } else { set hi $m } }
    puts "RESULT crossing k=[format %.4f $lo] (slack at k: [slk $el $mm $lo]; at [format %.4f $hi]: [slk $el $mm $hi])"
  }
} else {
  set sz [slk $el $mm 0.0]; puts "RESULT probe k=0 slack=$sz"
  if {$sz >= 0} { puts "RESULT crossing none_even_at_zero_delay" } else {
    set lo 0.0; set hi $k0
    for {set it 0} {$it < 20} {incr it} { set m [expr {($lo + $hi) / 2.0}]; if {[slk $el $mm $m] >= 0} { set hi $m } else { set lo $m } }
    puts "RESULT crossing k=[format %.4f $hi] (slack at k: [slk $el $mm $hi]; at [format %.4f $lo]: [slk $el $mm $lo])"
  }
}
set_timing_derate $el -cell_delay $k0 $srams
puts "RESULT restored k=$k0 all_worst [worst $mm]"
exit
