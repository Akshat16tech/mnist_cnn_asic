read_liberty /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ss_100C_1v60.lib
read_liberty /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib
read_verilog /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/so_9cb842f_eco2/final/nl/mnist_cnn_top.nl.v
link_design mnist_cnn_top
read_spef /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/so_9cb842f_eco2/final/spef/max/mnist_cnn_top.max.spef
read_sdc /home/ak_4682/mnist_cnn_asic/syn/constraints.sdc
set_propagated_clock [all_clocks]
puts "WNS_SETUP [sta::worst_slack_cmd max]"
puts "TNS_SETUP [sta::total_negative_slack_cmd max]"
report_checks -path_delay max -group_count 1000 -endpoint_count 1 -fields {slew cap} -digits 3 > /home/ak_4682/scratch/sta_ss_eco2_2026-09-28/max_ss.rpt
report_check_types -max_slew -max_capacitance -violators > /home/ak_4682/scratch/sta_ss_eco2_2026-09-28/drv_ss.rpt
puts "DONE"
