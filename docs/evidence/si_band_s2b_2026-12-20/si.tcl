set R /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final
set P /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib
set M /home/ak_4682/mnist_cnn_asic/docs/evidence/sram_corner_est_sta_2026-10-06/lib
read_liberty $P/sky130_fd_sc_hd__$::env(STDLIB).lib
read_liberty $M/$::env(SRAMLIB)
read_db $R/odb/mnist_cnn_top.odb
read_spef -coupling_reduction_factor $::env(CRF) $R/spef/max/mnist_cnn_top.max.spef
read_sdc /home/ak_4682/mnist_cnn_asic/syn/constraints_t1550.sdc
set_propagated_clock [all_clocks]
puts "TAG $::env(TAG) crf $::env(CRF)"
report_worst_slack -max -digits 4
report_worst_slack -min -digits 4
