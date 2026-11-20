set REGS {_29279_ _29444_ _29443_ _29439_ _29293_ _29440_}
proc loads {pin} { set n [get_nets -of_objects [get_pins $pin]]; return [get_pins -of_objects $n -filter direction==input] }
proc isbuf {i} { return [regexp {^(fanout|max_cap|wire)} $i] }
proc qpin {c} { return [get_full_name [lindex [get_pins -of_objects [get_cells $c] -filter direction==output] 0]] }
proc flatten {c} {
  set q [qpin $c]; set b1 ""; set deep {}
  foreach l [loads $q] { set i [get_full_name [get_cells -of_objects $l]]; if {[isbuf $i] && $b1 eq ""} { set b1 $i } }
  if {$b1 eq ""} { puts "FLAT $c no buffer"; return }
  set todo [list $b1]
  while {[llength $todo]} {
    set b [lindex $todo 0]; set todo [lrange $todo 1 end]
    foreach l [loads $b/X] { set i [get_full_name [get_cells -of_objects $l]]; if {[isbuf $i]} { lappend todo $i; if {$b ne $b1} { lappend deep $i } } }
  }
  set n1 [get_nets -of_objects [get_pins $b1/X]]
  foreach d $deep { set old [get_nets -of_objects [get_pins $d/A]]; disconnect_pin $old $d/A; connect_pin $n1 $d/A }
  puts "FLAT $c b1 $b1 moved [llength $deep] fanout_b1 [llength [loads $b1/X]]"
}
proc regslack {tag} { foreach c $::REGS { set pe [find_timing_paths -from [get_cells $c] -path_delay max]; puts "RES $tag $c [format %.4f [get_property $pe slack]]" } }
proc flat_all {} { foreach c $::REGS { flatten $c }; replace_cell fanout2934 sky130_fd_sc_hd__buf_8 }
