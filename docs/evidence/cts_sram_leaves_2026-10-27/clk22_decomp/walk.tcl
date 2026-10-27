read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ss_100C_1v60.lib}
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib}
read_db {pnr/openlane/runs/p90_19ns_ring_c40h10_ant/final/odb/mnist_cnn_top.odb}
read_spef {pnr/openlane/runs/p90_19ns_ring_c40h10_ant/final/spef/max/mnist_cnn_top.max.spef}
read_sdc {pnr/openlane/runs/p90_19ns_ring_c40h10_ant/final/sdc/mnist_cnn_top.sdc}
set_propagated_clock [all_clocks]
report_worst_slack -max -digits 4
proc walk {sink} {
  set p [get_pins $sink]
  for {set i 0} {$i < 40} {incr i} {
    puts "IN [get_full_name $p] [get_property $p arrival_max_rise]"
    set n [get_nets -of_objects $p]
    set drv [get_pins -of_objects $n -filter "direction==output"]
    if {[llength $drv] == 0} { puts "PORT [get_full_name [get_ports -of_objects $n]] [get_full_name $n]"; return }
    set inst [get_cells -of_objects $drv]
    puts "DRV [get_full_name $drv] [get_property $inst ref_name] [get_property $drv arrival_max_rise] [get_full_name $n]"
    set p [lindex [get_pins -of_objects $inst -filter "direction==input"] 0]
  }
  puts "STOPPED after 40 stages"
}
set lo ""; set hi ""; set lv 1e9; set hv -1e9
foreach p [get_pins -hierarchical */CLK] { set a [get_property $p arrival_max_rise]; if {$a < $lv} { set lv $a; set lo [get_full_name $p] }; if {$a > $hv} { set hv $a; set hi [get_full_name $p] } }
set sinks [list $lo $hi]
foreach p [concat [get_pins -hierarchical */clk0] [get_pins -hierarchical */clk1]] { lappend sinks [get_full_name $p] }
foreach s $sinks { puts "SINK $s"; flush stdout; if {[catch {walk $s} e]} { puts "WALKERR $e" }; puts "END"; flush stdout }
exit
