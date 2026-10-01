read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ss_100C_1v60.lib}
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib}
read_db {pnr/openlane/runs/so_ef854d9_eco2/final/odb/mnist_cnn_top.odb}
read_spef {pnr/openlane/runs/so_ef854d9_eco2/final/spef/max/mnist_cnn_top.max.spef}
read_sdc {/home/ak_4682/scratch/canary/sta/constraints_canary.sdc}
set_propagated_clock [all_clocks]
set C {max_ss_100C_1v60}; set O {/home/ak_4682/scratch/tns_b}
puts "RESULT tns $C setup [format %.4f [expr {[sta::total_negative_slack_cmd max]*1e9}]] hold [format %.4f [expr {[sta::total_negative_slack_cmd min]*1e9}]] ws_setup [format %.4f [expr {[sta::worst_slack_cmd max]*1e9}]] ws_hold [format %.4f [expr {[sta::worst_slack_cmd min]*1e9}]]"
if {[catch {report_tns -digits 4} e]} { puts "report_tns ERROR $e" }
exit
