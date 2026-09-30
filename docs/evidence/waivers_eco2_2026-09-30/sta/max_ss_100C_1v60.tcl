read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ss_100C_1v60.lib}
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib}
read_db {pnr/openlane/runs/so_ef854d9_eco2/final/odb/mnist_cnn_top.odb}
read_spef {pnr/openlane/runs/so_ef854d9_eco2/final/spef/max/mnist_cnn_top.max.spef}
read_sdc syn/constraints.sdc
set_propagated_clock [all_clocks]
puts "RESULT setup [format %.3f [expr {[sta::worst_slack_cmd max]*1e9}]]"
puts "RESULT hold [format %.3f [expr {[sta::worst_slack_cmd min]*1e9}]]"
set sram_in {}
foreach i [get_cells *] { if {[string match sky130_sram* [get_property $i ref_name]]} { foreach p [get_pins -of_objects $i] { if {[get_property $p direction] == "input"} { lappend sram_in $p } } } }
puts "RESULT sram_input_pins [llength $sram_in]"
report_checks -path_delay max -to $sram_in -digits 3 > /home/ak_4682/scratch/eco2_sta_694/max_ss_100C_1v60_sram_setup.rpt
report_checks -path_delay min -to $sram_in -digits 3 > /home/ak_4682/scratch/eco2_sta_694/max_ss_100C_1v60_sram_hold.rpt
set rn [get_nets -hierarchical *rst_conv*]; set nm {}; foreach x $rn { lappend nm [get_full_name $x] }
puts "RESULT rst_conv_nets [llength $rn] [lrange $nm 0 3]"
if {[llength $rn]} { report_checks -path_delay max -through $rn -digits 3 > /home/ak_4682/scratch/eco2_sta_694/max_ss_100C_1v60_rst_setup.rpt; report_checks -path_delay min -through $rn -digits 3 > /home/ak_4682/scratch/eco2_sta_694/max_ss_100C_1v60_rst_hold.rpt }
report_check_types -max_slew -violators > /home/ak_4682/scratch/eco2_sta_694/max_ss_100C_1v60_slew.rpt
exit
