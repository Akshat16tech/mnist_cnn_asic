read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ff_n40C_1v95.lib}
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib}
read_db {pnr/openlane/runs/so_3660582/final/odb/mnist_cnn_top.odb}
read_spef {pnr/openlane/runs/so_3660582/final/spef/min/mnist_cnn_top.min.spef}
read_sdc syn/constraints.sdc
set_propagated_clock [all_clocks]
puts "RESULT min_ff_n40C_1v95 base_data_cell_only setup [format %.3f [expr {[sta::worst_slack_cmd max]*1e9}]] tns [format %.3f [expr {[sta::total_negative_slack_cmd max]*1e9}]] hold [format %.3f [expr {[sta::worst_slack_cmd min]*1e9}]] tns_hold [format %.3f [expr {[sta::total_negative_slack_cmd min]*1e9}]]"
unset_timing_derate
set_timing_derate -early 0.95
set_timing_derate -late 1.05
puts "RESULT min_ff_n40C_1v95 full_derate setup [format %.3f [expr {[sta::worst_slack_cmd max]*1e9}]] tns [format %.3f [expr {[sta::total_negative_slack_cmd max]*1e9}]] hold [format %.3f [expr {[sta::worst_slack_cmd min]*1e9}]] tns_hold [format %.3f [expr {[sta::total_negative_slack_cmd min]*1e9}]]"
report_checks -path_delay max -format full_clock_expanded -digits 3 > docs/evidence/sdc_derate_n2_2026-09-29/out/min_ff_n40C_1v95_worst_setup_fullderate.rpt
report_checks -path_delay min -format full_clock_expanded -digits 3 > docs/evidence/sdc_derate_n2_2026-09-29/out/min_ff_n40C_1v95_worst_hold_fullderate.rpt
exit
