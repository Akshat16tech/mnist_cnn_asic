set R /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final
set P /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib
set M /home/ak_4682/mnist_cnn_asic/docs/evidence/sram_corner_est_sta_2026-10-06/lib
read_liberty $P/sky130_fd_sc_hd__$::env(STDLIB).lib
read_liberty $M/$::env(SRAMLIB)
read_db $R/odb/mnist_cnn_top.odb
read_spef $R/spef/$::env(RC)/mnist_cnn_top.$::env(RC).spef
read_sdc $::env(SDC)
set_propagated_clock [all_clocks]
foreach mode {none cell net clock data} {
  set_timing_derate -early 1.0
  set_timing_derate -late  1.0
  switch $mode {
    cell  { set_timing_derate -cell_delay -early 0.95; set_timing_derate -cell_delay -late 1.05 }
    net   { set_timing_derate -net_delay  -early 0.95; set_timing_derate -net_delay  -late 1.05 }
    clock { set_timing_derate -clock      -early 0.95; set_timing_derate -clock      -late 1.05 }
    data  { set_timing_derate -data       -early 0.95; set_timing_derate -data       -late 1.05 }
  }
  puts "TAG $::env(TAG) mode $mode derate 5"
  report_worst_slack -max -digits 4
  report_worst_slack -min -digits 4
}
