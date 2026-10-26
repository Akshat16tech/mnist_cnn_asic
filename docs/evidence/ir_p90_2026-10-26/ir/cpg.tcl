read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ff_n40C_1v95.lib}
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib}
read_db {/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p90_19ns_ring_c40h10_ant/final/odb/mnist_cnn_top.odb}
foreach net {VDD VSS} { if {[catch {check_power_grid -net $net} m]} { puts "CPG $net ERROR $m" } else { puts "CPG $net OK $m" } }
exit
