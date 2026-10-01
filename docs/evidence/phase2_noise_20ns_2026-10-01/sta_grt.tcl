# Post-global-route STA at one corner: ss std cells + SRAM TT lib, layer RC from LAYERS_RC/VIAS_RC,
# parasitics from a global route rerun with the flow step's own settings. Inputs from the environment: ODB STEP_ENV SDC OUT.
set V /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref
read_liberty $V/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ss_100C_1v60.lib
read_liberty $V/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib
read_db $::env(ODB)
set ::db [ord::get_db]
set ::chip [$::db getChip]
set ::block [$::chip getBlock]
set ::tech [$::db getTech]
read_sdc $::env(SDC)
set n 0
foreach item [split $::env(LAYERS_RC) ","] {
  lassign [string trim $item] l c r
  set_layer_rc -layer $l -capacitance $c -resistance $r; incr n
}
foreach item [split $::env(VIAS_RC) ","] {
  lassign [string trim $item] v r
  set_layer_rc -via $v -resistance $r; incr n
}
puts "LAYER_RC_SET $n"
source $::env(STEP_ENV)
set ::env(SCRIPTS_DIR) /home/ak_4682/.local/lib/python3.10/site-packages/openlane/scripts
set ::env(STEP_DIR) $::env(OUT)
source $::env(SCRIPTS_DIR)/openroad/common/grt.tcl
estimate_parasitics -global_routing
set_propagated_clock [all_clocks]
puts "INSTANCES [llength [get_cells *]]"
report_worst_slack -max -digits 3
report_tns -digits 3
report_checks -path_delay max -group_count 1 -format full -fields {slew cap fanout} -digits 3 > $::env(OUT)/worst_path.rpt
report_checks -path_delay max -group_count 5 -endpoint_count 1 -format end -digits 3 > $::env(OUT)/top5_end.rpt
