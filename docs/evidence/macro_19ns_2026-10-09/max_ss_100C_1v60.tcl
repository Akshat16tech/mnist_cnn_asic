read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ss_100C_1v60.lib}
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib}
read_db {/home/ak_4682/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco/final/odb/mnist_cnn_top.odb}
read_spef {/home/ak_4682/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco/final/spef/max/mnist_cnn_top.max.spef}
read_sdc syn/constraints.sdc
set_propagated_clock [all_clocks]
source /home/ak_4682/mnist_cnn_asic/docs/evidence/macro_baseline_2026-10-06/body.tcl
