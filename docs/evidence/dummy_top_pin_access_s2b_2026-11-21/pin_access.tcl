set P /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref
read_lef $P/sky130_fd_sc_hd/techlef/sky130_fd_sc_hd__nom.tlef
read_lef $P/sky130_fd_sc_hd/lef/sky130_fd_sc_hd.lef
read_lef $::env(BLEF)
read_liberty $::env(BLIB)
read_verilog $::env(DV)
link_design dummy_top
initialize_floorplan -die_area {0 0 2400 2400} -core_area {20 20 2380 2380} -site unithd
make_tracks
set b [ord::get_db_block]; set u [$b getDbUnitsPerMicron]
set i [$b findInst u_blk]; $i setOrigin [expr {150 * $u}] [expr {150 * $u}]; $i setPlacementStatus FIRM
place_pins -hor_layers met3 -ver_layers met2
set_routing_layers -signal met1-met5
global_route
pin_access
detailed_route -output_drc $::env(OUT)/drc.rpt -verbose 1
set nets 0; set nowire 0
foreach n [$b getNets] { if {[$n getSigType] eq "SIGNAL"} { incr nets; if {[$n getWire] eq "NULL"} { incr nowire } } }
puts "signal nets $nets without wire $nowire"
puts "TCL DONE"
