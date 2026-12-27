read_liberty $::env(T_FF); read_liberty $::env(T_SRAM); read_db $::env(T_ODB); read_spef $::env(T_SPEF); read_sdc $::env(T_SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
puts "POWER vectorless"; report_power -digits 6
read_vcd -scope mnist_cnn_top $::env(T_VCD)
puts "POWER activity"; report_power -digits 6
set_pdnsim_net_voltage -net VDD -voltage 1.95; set_pdnsim_net_voltage -net VSS -voltage 0
foreach net {VDD VSS} { puts "NET $net"; analyze_power_grid -net $net -vsrc $::env(T_LOC)/vsrc_edge_$net.loc -voltage_file v_vcd_$net.csv -error_file err_vcd_$net.rpt }
puts "TCL DONE"; exit
