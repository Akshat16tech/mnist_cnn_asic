source load.tcl
set todo [list [list [get_pins _29162_/Q] 0]]; set ends {}; set maxl 0; set total 0
while {[llength $todo] > 0} {
  set next {}
  foreach t $todo {
    foreach {drv lv} $t {}
    incr nets($lv); set nl 0
    foreach p [get_pins -of_objects [get_nets -of_objects $drv]] {
      if {[get_property $p direction] ne "input"} { continue }
      set i [get_cells -of_objects $p]; set ref [get_property $i ref_name]
      if {[string match *__diode_* $ref]} { continue }
      incr nl
      if {[regexp {__(buf|clkbuf|bufinv|inv|clkinv|clkinvlp|dlygate4sd[123]|dlymetal6s[246]s|clkdlybuf4s[0-9]+)_[0-9]+$} $ref]} {
        foreach q [get_pins -of_objects $i] { if {[get_property $q direction] eq "output"} { lappend next [list $q [expr {$lv + 1}]] } }
      } else { lappend ends [list $p $lv $ref] }
    }
    if {$nl > $maxl} { set maxl $nl }; incr total
  }
  set todo $next
}
puts "TREE $c nets $total logic_inputs [llength $ends] max_loads $maxl levels [array size nets]"
flush stdout
set w 0; set wn none
foreach e $ends { foreach {p lv ref} $e {}; set s [get_property $p slew_max]; if {$s > $w} { set w $s; set wn "[get_full_name $p] $ref level $lv" } }
puts "SLEW $c worst [format %.4f $w] ns at $wn"
puts "TCL DONE"
