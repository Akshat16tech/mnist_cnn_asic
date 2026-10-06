read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ss_100C_1v60.lib}
read_liberty {/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib}
read_db {pnr/openlane/runs/so_ef854d9_eco2/final/odb/mnist_cnn_top.odb}
read_spef {pnr/openlane/runs/so_ef854d9_eco2/final/spef/max/mnist_cnn_top.max.spef}
read_sdc syn/constraints.sdc
set_propagated_clock [all_clocks]
set seen [dict create]; set nsram 0; set npin 0; set nerr 0
foreach i [get_cells *] {
  if {[catch {set rn [get_property $i ref_name]} e]} { incr nerr; if {$nerr < 4} { puts "ERR ref_name $e" }; continue }
  if {[string match sky130_sram* $rn] == 0} { continue }
  incr nsram; set iname [get_full_name $i]
  if {[catch {set ps [get_pins -of_objects $i]} e]} { puts "ERR get_pins_of $iname $e"; if {[catch {set ps [get_pins $iname/*]} e2]} { puts "ERR get_pins_glob $iname $e2"; continue } }
  foreach p $ps {
    if {[catch {set pn [get_full_name $p]} e]} { puts "ERR pin_name $e"; continue }
    if {[regexp {/(addr0|addr1|wmask0)} $pn] == 0} { continue }
    incr npin
    if {[catch {set n [get_nets -of_objects $p]} e]} { puts "ERR get_nets $pn $e"; continue }
    if {$n eq ""} { puts "PINNET $pn NONE"; continue }
    set nn [get_full_name $n]; puts "PINNET $pn $nn"
    if {[dict exists $seen $nn] == 0} { dict set seen $nn 1; puts "NETBEGIN $nn"; if {[catch {report_net -digits 5 $nn} e]} { puts "NETERR $e" }; puts "NETEND $nn" }
  }
}
puts "COUNT srams $nsram addr_wmask_pins $npin ref_name_errors $nerr"
exit
