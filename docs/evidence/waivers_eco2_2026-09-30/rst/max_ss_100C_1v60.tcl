read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ss_100C_1v60.lib}
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib}
read_db {pnr/openlane/runs/so_ef854d9_eco2/final/odb/mnist_cnn_top.odb}
read_spef {pnr/openlane/runs/so_ef854d9_eco2/final/spef/max/mnist_cnn_top.max.spef}
read_sdc syn/constraints.sdc
set_propagated_clock [all_clocks]
set ck {}; set nm {}
foreach i [get_cells *] { if {[string match sky130_fd_sc_hd__dfstp* [get_property $i ref_name]]} { lappend nm [get_full_name $i]; foreach p [get_pins -of_objects $i] { if {[string match */CLK [get_full_name $p]]} { lappend ck $p } } } }
puts "RESULT sync_flops [llength $nm] clk_pins [llength $ck] names [lrange $nm 0 3]"
if {[llength $ck]} { report_checks -path_delay max -from $ck -digits 3 > /home/ak_4682/scratch/eco2_rst_695/max_ss_100C_1v60_setup.rpt; report_checks -path_delay min -from $ck -digits 3 > /home/ak_4682/scratch/eco2_rst_695/max_ss_100C_1v60_hold.rpt }
exit
