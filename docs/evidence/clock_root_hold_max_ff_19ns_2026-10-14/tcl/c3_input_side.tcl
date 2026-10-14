proc pv {o k} { if {[catch {set v [get_property $o $k]}]} { return NA }; return $v }
set p [get_ports clk]; set a [get_pins clkbuf_0_clk/A]
puts "C3PORT port clk arr_max_rise [pv $p arrival_max_rise] arr_min_rise [pv $p arrival_min_rise] slew_max_rise [pv $p slew_max_rise] slew_min_rise [pv $p slew_min_rise]"
puts "C3PORT pin clkbuf_0_clk/A arr_max_rise [pv $a arrival_max_rise] arr_min_rise [pv $a arrival_min_rise] slew_max_rise [pv $a slew_max_rise] slew_min_rise [pv $a slew_min_rise]"
set b [ord::get_db_block]; set bt [$b findBTerm clk]
if {$bt ne "NULL"} { foreach pin [$bt getBPins] { foreach box [$pin getBoxes] { puts "C3PORT port_box_um [expr {[$box xMin]/1000.0}] [expr {[$box yMin]/1000.0}] [expr {[$box xMax]/1000.0}] [expr {[$box yMax]/1000.0}] layer [[$box getTechLayer] getName]" } } }
set ai [[$b findInst clkbuf_0_clk] getLocation]; puts "C3PORT clkbuf_0_clk_origin_um [expr {[lindex $ai 0]/1000.0}] [expr {[lindex $ai 1]/1000.0}]"
set dn [$b findNet clk]
if {$dn ne "NULL"} { set L 0; foreach w [list [$dn getWire]] { if {$w ne "NULL"} { if {[catch {set L [$w getLength]}]} { set L NA } } }; puts "C3PORT routed_wire_length_dbu $L" }
puts "### REPORT_NET_CLK"; report_net -digits 4 clk; puts "### END_REPORT_NET_CLK"
