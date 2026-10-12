read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ff_n40C_1v95.lib}
read_liberty {/home/ak_4682/mnist_cnn_asic/docs/evidence/sram_corner_est_sta_2026-10-06/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_FF_1p95V_n40C_EST.lib}
read_db {/home/ak_4682/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco/final/odb/mnist_cnn_top.odb}
read_spef {/home/ak_4682/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco/final/spef/min/mnist_cnn_top.min.spef}
read_sdc {/home/ak_4682/mnist_cnn_asic/syn/constraints.sdc}
set_propagated_clock [all_clocks]
puts "MARK annotation"
report_parasitic_annotation -report_unannotated
puts "MARK check_types"
report_check_types -recovery -removal -min_pulse_width -max_slew -max_capacitance -max_fanout -violators
puts "MARK end"
exit
