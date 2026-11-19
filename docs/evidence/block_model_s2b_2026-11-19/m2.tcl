read_lef /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/techlef/sky130_fd_sc_hd__nom.tlef
read_lef /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/lef/mnist_cnn_top.lef
read_liberty /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ss_100C_1v60.lib
read_liberty /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/lib/max_ss_100C_1v60/mnist_cnn_top__max_ss_100C_1v60.lib
read_verilog /home/ak_4682/s315_model_2026-11-19/wrap.v
link_design wrap
read_sdc /home/ak_4682/mnist_cnn_asic/syn/constraints_t1550.sdc
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
report_checks -from [get_ports {s_araddr[1]}] -path_delay max -format full_clock_expanded -digits 4
report_checks -from [get_ports {s_araddr[0]}] -path_delay min -format full_clock_expanded -digits 4
report_checks -to [get_ports s_rvalid] -path_delay max -format full_clock_expanded -digits 4
report_checks -to [get_ports {s_rdata[2]}] -path_delay min -format full_clock_expanded -digits 4
exit
