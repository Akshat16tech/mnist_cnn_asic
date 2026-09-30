read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ss_100C_1v60.lib}
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib}
read_db {pnr/openlane/runs/so_ef854d9_eco/final/odb/mnist_cnn_top.odb}
read_spef {pnr/openlane/runs/so_ef854d9_eco/final/spef/min/mnist_cnn_top.min.spef}
read_sdc syn/constraints.sdc
set_propagated_clock [all_clocks]
puts "RESULT setup [format %.3f [expr {[sta::worst_slack_cmd max]*1e9}]]"
report_check_types -max_slew -violators > /home/ak_4682/slew_682/so_ef854d9_eco_min_075.rpt
set_max_transition 0.3 [current_design]
report_check_types -max_slew -violators > /home/ak_4682/slew_682/so_ef854d9_eco_min_030.rpt
exit
