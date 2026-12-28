set blk_nets /home/ak_4682/review_tmp/long_nets_2026-12-28/nets.txt
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ss_100C_1v60.lib}
read_liberty {/home/ak_4682/mnist_cnn_asic/docs/evidence/sram_corner_est_sta_2026-10-06/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_SS_1p6V_100C_EST.lib}
read_db {/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/odb/mnist_cnn_top.odb}
read_spef {/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/spef/max/mnist_cnn_top.max.spef}
read_sdc {/home/ak_4682/mnist_cnn_asic/syn/constraints_t1550.sdc}
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
puts "CONTROL worst setup [get_property [lindex [find_timing_paths -path_delay max] 0] slack]"
set fh [open $blk_nets]; set names [split [string trim [read $fh]] "\n"]; close $fh
foreach n $names {
  puts "NET $n"
  if {[catch {foreach p [get_pins -of_objects [get_nets $n]] {
    puts "PIN [get_full_name $p] [get_property $p direction]"
    report_slews $p
  }} e]} { puts "ERR slew $n: $e" }
  if {[catch {
    set q [find_timing_paths -path_delay max -through [get_nets $n]]
    if {[llength $q]} { puts "SLACK $n [get_property [lindex $q 0] slack]" } else { puts "SLACK $n none" }
  } e]} { puts "ERR slack $n: $e" }
}
exit
