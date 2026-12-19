read_liberty /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__tt_025C_1v80.lib
read_liberty /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib
read_db /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/odb/mnist_cnn_top.odb
read_spef /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/spef/nom/mnist_cnn_top.nom.spef
read_sdc /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/sdc/mnist_cnn_top.sdc
set_propagated_clock [all_clocks]
proc rp {tag} { puts "TAG $tag"; report_power -digits 6 }
proc act {tag a} { if {[catch {set_power_activity -input -activity $a -duty 0.5} e]} { puts "ERR $tag $e" }; rp $tag }
read_vcd -scope mnist_cnn_top /home/ak_4682/s_a24_dig/run3_sdf_max_ss_100C_1v60_15.5_img1_conv2/w0.vcd
rp vcd_img1_conv2
set d1 {}
set other {}
foreach p [get_pins -hierarchical *] {
  if {[get_property $p direction] ne "output"} { continue }
  if {[lindex [get_property $p activity] end] ne "unknown"} { continue }
  if {[string match "*dout1*" [get_full_name $p]]} { lappend d1 $p } else { lappend other $p }
}
puts "COUNT unknown dout1 [llength $d1] other [llength $other]"
foreach {name lst} [list other $other dout1 $d1] {
  if {[llength $lst] == 0} { continue }
  set q [lindex $lst 0]
  puts "PIN $name [get_full_name $q] before [get_property $q activity]"
  if {[catch {set_power_activity -pins $lst -activity 0.5 -duty 0.5} e]} { puts "ERR $name $e" }
  puts "PIN $name [get_full_name $q] after [get_property $q activity]"
  rp set_$name
}
puts "TCL DONE"
