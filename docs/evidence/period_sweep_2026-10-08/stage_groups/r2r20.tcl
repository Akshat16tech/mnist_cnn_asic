read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ss_100C_1v60.lib}
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib}
read_db {/home/ak_4682/scratch/p51/tree/pnr/openlane/runs/p51_20ns/final/odb/mnist_cnn_top.odb}
read_spef {/home/ak_4682/scratch/p51/tree/pnr/openlane/runs/p51_20ns/final/spef/max/mnist_cnn_top.max.spef}
read_sdc {/home/ak_4682/scratch/p51/sdc20/constraints.sdc}
set_propagated_clock [all_clocks]
puts "BEGIN_R2R"; report_checks -path_delay max -from [all_registers] -to [all_registers] -format full -digits 3; puts "END_R2R"
puts "BEGIN_IN"; report_checks -path_delay max -from [all_inputs] -format full -digits 3; puts "END_IN"
puts "BEGIN_OUT"; report_checks -path_delay max -to [all_outputs] -format full -digits 3; puts "END_OUT"
puts "BEGIN_ALL"; report_checks -path_delay max -format full -digits 3; puts "END_ALL"
puts "TCL DONE"
exit
