set PDK /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref
set R /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final
read_liberty $PDK/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ff_n40C_1v95.lib
read_liberty $PDK/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib
read_db $R/odb/mnist_cnn_top.odb
read_spef $::env(SPEF)
read_sdc $R/sdc/mnist_cnn_top.sdc
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
set f [open $::env(GAP) w]
set h [open $::env(XY) r]
set ne 0
while {[gets $h p] >= 0} {
  if {[catch {
    set pin [get_pins -quiet $p]
    if {[llength $pin] == 0} { error "no such pin" }
    set inst [get_cells -quiet -of_objects $pin]
    set ref "NOCELL"; if {[llength $inst] > 0} { set ref [get_property $inst ref_name] }
    set nets [get_nets -quiet -of_objects $pin]
    set nn "NONET"; if {[llength $nets] > 0} { set nn [get_full_name $nets] }
    puts $f "$p\t$ref\t$nn"
  } msg]} { puts $f "$p\tERR\t$msg"; incr ne }
  flush $f
}
close $h; close $f; puts "TCL DONE errors $ne"
