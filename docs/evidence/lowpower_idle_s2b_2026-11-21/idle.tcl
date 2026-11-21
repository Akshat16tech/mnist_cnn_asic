set PDK /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref
set R /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final
read_liberty $PDK/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__tt_025C_1v80.lib
read_liberty $PDK/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib
read_db $R/odb/mnist_cnn_top.odb
read_spef $R/spef/nom/mnist_cnn_top.nom.spef
read_sdc $R/sdc/mnist_cnn_top.sdc
set_propagated_clock [all_clocks]
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
set_power_activity -global -activity 0.0 -duty 0.5
set_power_activity -input -activity 0.0 -duty 0.5
puts "BEGIN_IDLE"; report_power -digits 6; puts "END_IDLE"
puts "TCL DONE"
