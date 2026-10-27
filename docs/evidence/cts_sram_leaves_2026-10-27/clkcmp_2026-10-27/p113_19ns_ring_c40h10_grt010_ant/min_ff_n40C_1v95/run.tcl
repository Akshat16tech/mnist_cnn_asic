read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ff_n40C_1v95.lib}
read_liberty {/home/ak_4682/mnist_cnn_asic/docs/evidence/sram_corner_est_sta_2026-10-06/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_FF_1p95V_n40C_EST.lib}
read_db {/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p113_19ns_ring_c40h10_grt010_ant/final/odb/mnist_cnn_top.odb}
read_spef {/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p113_19ns_ring_c40h10_grt010_ant/final/spef/min/mnist_cnn_top.min.spef}
read_sdc {/home/ak_4682/mnist_cnn_asic/syn/constraints.sdc}
set_propagated_clock [all_clocks]
report_parasitic_annotation
set OUT /home/ak_4682/clkcmp_2026-10-27/p113_19ns_ring_c40h10_grt010_ant/min_ff_n40C_1v95
set DO_HOLDS 1
source /home/ak_4682/mnist_cnn_asic/docs/evidence/clock_latency_hold_19ns_2026-10-14/tcl/measure_latency_skew.tcl
set sf [open $OUT/sram_slew.tsv w]
puts $sf "pin\tslew_max_rise\tslew_min_rise"
foreach p [concat [get_pins -quiet */clk0] [get_pins -quiet */clk1]] {
  if {[string match *sky130_sram* [get_property [get_cells -of_objects $p] ref_name]] == 0} continue
  set v {}
  foreach k {slew_max_rise slew_min_rise} { if {[catch {lappend v [get_property $p $k]}]} { lappend v NA } }
  puts $sf "[get_full_name $p]\t[join $v \t]"
}
close $sf
exit
