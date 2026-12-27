read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ss_100C_1v60.lib}
read_liberty {/home/ak_4682/mnist_cnn_asic/docs/evidence/sram_corner_est_sta_2026-10-06/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_SS_1p6V_100C_EST.lib}
read_db {/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/odb/mnist_cnn_top.odb}
read_spef {/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/spef/max/mnist_cnn_top.max.spef}
read_sdc {/home/ak_4682/mnist_cnn_asic/syn/constraints_t1550.sdc}
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
source {/home/ak_4682/review_tmp/sram_arc_2026-12-28/common.tcl}
proc slack_of {pin} {
  report_checks -through $pin -path_delay max -format full_clock_expanded -digits 6 > $::env(OUT)/path.rpt
  set f [open $::env(OUT)/path.rpt]; set t [read $f]; close $f
  if {[regexp {(-?[0-9.]+)\s+slack} $t all s]} { return $s }
  return ""
}
set best ""; set worst 1e9
foreach p [get_pins *u_sram*/dout1*] {
  set s [slack_of $p]
  if {$s ne "" && $s < $worst} { set worst $s; set best $p }
}
if {$best eq ""} { puts "STOP no path through an SRAM output"; exit 1 }
set name [get_property $best full_name]
set clk ""
foreach q [get_pins -of_objects [get_cells -of_objects $best]] { if {[string match */clk1 [get_property $q full_name]]} { set clk $q } }
if {$clk eq ""} { puts "STOP no clk1 pin"; exit 1 }
puts "RESULT pin $name"
puts "RESULT library $worst"
slack_of $best; file copy $::env(OUT)/path.rpt $::env(OUT)/path_library.rpt
foreach d {6.0 6.5 14.0} {
  set_assigned_delay -cell -from $clk -to $best $d
  puts "RESULT $d [slack_of $best]"
}
