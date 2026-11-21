set PDK /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref
set R /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final
read_liberty $PDK/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ff_n40C_1v95.lib
read_liberty $PDK/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib
read_db $R/odb/mnist_cnn_top.odb
read_spef $::env(SPEF)
read_sdc $R/sdc/mnist_cnn_top.sdc
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
set f [open $::env(OUT) w]
set n 0
set bad 0
set g [open $::env(BAD) w]
foreach p [get_pins -hierarchical -filter "direction == output" *] {
  if {[catch {
    set nets [get_nets -quiet -of_objects $p]
    if {[llength $nets] == 0} { continue }
    set s [get_property $p slew_max]
    puts $f "[get_full_name $p]\t[get_full_name $nets]\t$s"
    incr n
  } err]} {
    incr bad
    if {[catch {puts $g "[get_full_name $p]\t$err"}]} { puts $g "UNNAMED\t$err" }
  }
}
foreach q [get_ports -filter "direction == input" *] { puts $f "PORT\t[get_full_name $q]\t0.15" }
close $f
close $g
puts "output pins written: $n  failed: $bad"
puts "TCL DONE"
