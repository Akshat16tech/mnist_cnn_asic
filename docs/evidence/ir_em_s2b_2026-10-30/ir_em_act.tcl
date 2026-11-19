# Static IR drop and EM on the final database. Needs globals: FFLIB SRAMLIB ODB SPEF SDC O MODE (straps|edge) PITCH VDDV
read_liberty $FFLIB
read_liberty $SRAMLIB
read_db $ODB
read_spef $SPEF
read_sdc $SDC
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
puts "BEGIN_POWER"; report_power -digits 6; puts "END_POWER"
set_pdnsim_net_voltage -net VDD -voltage $VDDV
set_pdnsim_net_voltage -net VSS -voltage 0
if {$MODE == "straps"} { set_pdnsim_source_settings -strap_track_pitch $PITCH }
foreach net {VDD VSS} {
  set args [list -net $net -enable_em -em_outfile $O/em_${MODE}_$net.csv -voltage_file $O/v_${MODE}_$net.csv -error_file $O/err_${MODE}_$net.rpt]
  if {$MODE == "straps"} { lappend args -source_type STRAPS } else { lappend args -vsrc $O/vsrc_edge_$net.loc }
  puts "RESULT start $MODE $net [clock format [clock seconds] -format %T]"
  analyze_power_grid {*}$args
  puts "RESULT end $MODE $net [clock format [clock seconds] -format %T]"
}
