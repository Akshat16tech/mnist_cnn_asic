read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ff_n40C_1v95.lib}
read_liberty {/home/ak_4682/mnist_cnn_asic/docs/evidence/sram_corner_est_sta_2026-10-06/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_FF_1p95V_n40C_EST.lib}
read_db {/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/odb/mnist_cnn_top.odb}
read_spef {/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/spef/max/mnist_cnn_top.max.spef}
read_sdc {/home/ak_4682/mnist_cnn_asic/syn/constraints_t1550.sdc}
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
set_timing_derate -early 1.0
set_timing_derate -late 1.0
source {/home/ak_4682/s312_paths_2026-11-17/pg.tcl}
report_checks -from [get_ports {s_araddr[1]}] -path_delay max -format full_clock_expanded -digits 4
report_checks -from [get_ports {s_araddr[0]}] -path_delay min -format full_clock_expanded -digits 4
report_checks -to [get_ports s_rvalid] -path_delay max -format full_clock_expanded -digits 4
report_checks -to [get_ports {s_rdata[2]}] -path_delay min -format full_clock_expanded -digits 4
exit
