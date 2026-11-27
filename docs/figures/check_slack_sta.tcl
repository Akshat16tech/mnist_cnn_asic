read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
set o $::env(OUT)
report_worst_slack -max -digits 6
report_worst_slack -min -digits 6
proc to_file {f s} { set fh [open $f w]; puts -nonewline $fh $s; close $fh }
proc ends_of {s} {
  set prev ""; set res {}
  foreach l [split $s "\n"] {
    if {[regexp {(-?[0-9]+\.[0-9]+)\s+\((MET|VIOLATED)\)\s*$} $l -> v]} {
      set t [regexp -all -inline {\S+} $l]
      if {[llength $t] >= 6} { set n [lindex $t 0] } else { set n [lindex [regexp -all -inline {\S+} $prev] 0] }
      lappend res [list $n $v]
    }
    set prev $l
  }
  return [lsort -real -index 1 $res]
}
foreach d {max min} {
  sta::redirect_string_begin
  report_checks -path_delay $d -group_count 100000 -endpoint_count 1 -format end -digits 6
  set s [sta::redirect_string_end]
  to_file $o/end_$d.rpt $s
  set e [ends_of $s]
  puts "COUNT $d [llength $e]"
  set i 0
  foreach x [lrange $e 0 2] {
    set n [lindex $x 0]
    set q [string map {[ \\[ ] \\]} $n]
    set p [get_pins -quiet $q]
    if {[llength $p] == 0} { set p [get_ports -quiet $q] }
    sta::redirect_string_begin
    report_checks -to $p -path_delay $d -format full -digits 6
    set r [sta::redirect_string_end]
    to_file $o/retime_${d}_$i.rpt $r
    set rs NA
    regexp {(-?[0-9]+\.[0-9]+)\s+slack\s+\((MET|VIOLATED)\)} $r -> rs
    puts "RETIME $d $i $n [lindex $x 1] $rs"
    incr i
  }
}
exit
