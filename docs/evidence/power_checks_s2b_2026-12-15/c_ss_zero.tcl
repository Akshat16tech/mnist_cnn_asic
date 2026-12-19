read_liberty /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ss_100C_1v60.lib
read_liberty /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib
read_db /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/odb/mnist_cnn_top.odb
read_spef /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/spef/max/mnist_cnn_top.max.spef
read_sdc /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/sdc/mnist_cnn_top.sdc
set_propagated_clock [all_clocks]
proc rp {tag} { puts "TAG $tag"; report_power -digits 6 }
proc act {tag a} { if {[catch {set_power_activity -input -activity $a -duty 0.5} e]} { puts "ERR $tag $e" }; rp $tag }
rp vectorless
set_power_activity -global -activity 0.0 -duty 0.5
rp global_zero
puts "TCL DONE"
