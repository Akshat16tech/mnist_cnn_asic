read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ff_n40C_1v95.lib}
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib}
read_db {pnr/openlane/runs/so_3660582/final/odb/mnist_cnn_top.odb}
read_spef {pnr/openlane/runs/so_3660582/final/spef/min/mnist_cnn_top.min.spef}
read_sdc syn/constraints.sdc
set_propagated_clock [all_clocks]
unset_timing_derate
set_timing_derate -early 0.95
set_timing_derate -late 1.05
set srams {}
foreach c [get_cells *] { if {[get_property $c ref_name] eq "sky130_sram_1kbyte_1rw1r_8x1024_8"} { lappend srams $c } }
puts "SRAMCELLS [llength $srams]"
set pins {}
foreach c $srams { foreach p [get_pins -of_objects $c] { if {[get_property $p direction] eq "input" && ![string match *clk* [get_property $p name]]} { lappend pins $p } } }
puts "SRAMINPINS [llength $pins]"
report_checks -path_delay max -to $pins -group_count 5 -endpoint_count 1 -format end -digits 3 > docs/evidence/sdc_derate_n2_2026-09-29/out/sram_pins_min_ff_n40C_1v95_setup.rpt
report_checks -path_delay min -to $pins -group_count 5 -endpoint_count 1 -format end -digits 3 > docs/evidence/sdc_derate_n2_2026-09-29/out/sram_pins_min_ff_n40C_1v95_hold.rpt
report_checks -path_delay max -to $pins -format full_clock_expanded -digits 3 > docs/evidence/sdc_derate_n2_2026-09-29/out/sram_pins_min_ff_n40C_1v95_worst_setup_path.rpt
exit
