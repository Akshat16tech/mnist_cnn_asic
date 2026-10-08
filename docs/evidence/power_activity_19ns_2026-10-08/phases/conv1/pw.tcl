read_liberty /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__tt_025C_1v80.lib
read_liberty /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib
read_db /home/ak_4682/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco/final/odb/mnist_cnn_top.odb
read_spef /home/ak_4682/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco/final/spef/nom/mnist_cnn_top.nom.spef
read_sdc /home/ak_4682/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco/final/sdc/mnist_cnn_top.sdc
set_propagated_clock [all_clocks]
puts "BEGIN_VECTORLESS"; report_power -digits 6; puts "END_VECTORLESS"
read_vcd -scope mnist_cnn_top /home/ak_4682/scratch/s1440/conv1/w0.vcd
if {[catch {report_activity_annotation} e]} { puts "annotation report not available: $e" }
puts "BEGIN_VCD"; report_power -digits 6; puts "END_VCD"
puts "TCL DONE"
