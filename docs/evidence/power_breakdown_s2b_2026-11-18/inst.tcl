set PDK /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref
set R /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final
read_liberty $PDK/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__tt_025C_1v80.lib
read_liberty $PDK/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib
read_db $R/odb/mnist_cnn_top.odb
read_spef $R/spef/nom/mnist_cnn_top.nom.spef
read_sdc $R/sdc/mnist_cnn_top.sdc
set_propagated_clock [all_clocks]
puts "BEGIN_VECTORLESS"; report_power -digits 6; puts "END_VECTORLESS"
read_vcd -scope mnist_cnn_top /home/ak_4682/g10_sdf_2026-11-18/run3_sdf_max_ss_100C_1v60_15.5_conv1/w0.vcd
if {[catch {report_activity_annotation} e]} { puts "annotation report not available: $e" }
puts "BEGIN_INST"
report_power -instances [get_cells *] -digits 8
puts "END_INST"
puts "TCL DONE"
