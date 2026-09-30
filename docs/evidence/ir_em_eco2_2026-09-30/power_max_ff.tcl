read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ff_n40C_1v95.lib}
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib}
read_db {pnr/openlane/runs/so_ef854d9_eco2/final/odb/mnist_cnn_top.odb}
read_spef {pnr/openlane/runs/so_ef854d9_eco2/final/spef/max/mnist_cnn_top.max.spef}
read_sdc syn/constraints.sdc
set_propagated_clock [all_clocks]
report_power -digits 6 > /home/ak_4682/scratch/packC_eco2/power_max_ff.rpt
set sram {}; foreach i [get_cells *] { if {[string match sky130_sram* [get_property $i ref_name]]} { lappend sram $i } }
puts "RESULT sram_cells [llength $sram]"
if {[llength $sram]} { report_power -instances $sram -digits 6 > /home/ak_4682/scratch/packC_eco2/power_sram_max_ff.rpt }
set tech [ord::get_db_tech]; set l [$tech findLayer met5]; set l4 [$tech findLayer met4]
puts "RESULT dbu_per_um [$tech getDbUnitsPerMicron] met5_pitch [$l getPitch] met4_pitch [$l4 getPitch] met5_dir [$l getDirection]"
exit
