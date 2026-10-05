read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ss_100C_1v60.lib}
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib}
read_db {pnr/openlane/runs/so_ef854d9_eco2/final/odb/mnist_cnn_top.odb}
read_spef {pnr/openlane/runs/so_ef854d9_eco2/final/spef/max/mnist_cnn_top.max.spef}
read_sdc /home/ak_4682/scratch/sta_simlike_prop/p30_simlike.sdc
set_propagated_clock [all_clocks]
unset_timing_derate
report_worst_slack -max -digits 3 > /home/ak_4682/scratch/sta_simlike_prop/p30_simlike_wns.txt
report_tns -digits 3 >> /home/ak_4682/scratch/sta_simlike_prop/p30_simlike_wns.txt
if {[catch {report_checks -path_delay max -format end -slack_max 0 -group_count 100000 > /home/ak_4682/scratch/sta_simlike_prop/p30_simlike_viol.txt}]} {report_checks -path_delay max -format end -slack_max 0 -group_path_count 100000 > /home/ak_4682/scratch/sta_simlike_prop/p30_simlike_viol.txt}
report_checks -path_delay max -format full_clock_expanded -digits 3 > /home/ak_4682/scratch/sta_simlike_prop/p30_simlike_worst.txt
report_checks -path_delay max -through [get_pins _40546_/Q] -format full -digits 3 > /home/ak_4682/scratch/sta_simlike_prop/p30_simlike_arc40546.txt
report_checks -path_delay max -to [get_pins _41427_/D] -format full -digits 3 > /home/ak_4682/scratch/sta_simlike_prop/p30_simlike_to41427.txt
exit
