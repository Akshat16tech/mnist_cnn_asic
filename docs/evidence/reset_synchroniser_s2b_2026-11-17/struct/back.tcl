read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_sdc $::env(SDC)
proc back {pin} {
  for {set i 0} {$i < 8} {incr i} {
    set n [get_nets -of_objects [get_pins $pin]]; set drv {}
    foreach p [get_pins -of_objects $n] { if {[get_property $p direction] eq "output"} { set drv $p } }
    if {$drv eq ""} { puts "BACK $pin net [get_full_name $n] has no cell driver (top-level port net), [llength [get_pins -of_objects $n]] pins"; foreach p [get_pins -of_objects $n] { puts "  LOAD [get_full_name $p] [get_property [get_cells -of_objects $p] ref_name]" }; return }
    set c [get_cells -of_objects $drv]; set r [get_property $c ref_name]
    puts "BACK $pin net [get_full_name $n] driver [get_full_name $drv] $r"
    set a {}; foreach p [get_pins -of_objects $c] { if {[get_property $p direction] eq "input"} { lappend a $p } }
    if {[llength $a] == 1} { set pin [get_full_name [lindex $a 0]] } else { puts "BACK stop: $r has [llength $a] inputs"; return } } }
foreach s {_29161_/SET_B _29162_/SET_B} { if {[catch {back $s} e]} { puts "ERR $s: $e" } }
if {[catch {puts "PORT rst [get_full_name [get_ports rst]] direction [get_property [get_ports rst] direction]"} e]} { puts "ERR port: $e" }
exit
