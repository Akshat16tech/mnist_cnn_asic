source $::env(WI)/base.tcl
proc tslack {} { set p [find_timing_paths -from [get_cells _29279_] -to [get_cells _29723_] -path_delay max]; return [format %.4f [get_property $p slack]] }
proc wslack {} { set p [find_timing_paths -path_delay max -group_count 1 -sort_by_slack]; return [format %.4f [get_property [lindex $p 0] slack]] }
set db [ord::get_db]
puts "WI base [tslack] [wslack]"
foreach i [split [string trim [read [open $::env(WI)/insts.txt]]] "\n"] {
  set orig [get_property [get_cells $i] ref_name]
  regsub {_[0-9]+$} $orig {} base
  set w0 [[$db findMaster $orig] getWidth]
  foreach lc [get_lib_cells */${base}_*] {
    set c [get_property $lc name]
    if {$c == $orig} continue
    if {[regexp "^${base}_\[0-9\]+\$" $c] == 0} continue
    if {[$db findMaster $c] == "NULL"} continue
    if {[catch {replace_cell [get_cells $i] $lc} e]} { puts "WI $i $orig $c ERR $e"; continue }
    puts "WI $i $orig $c [tslack] [wslack] dw [expr {[[$db findMaster $c] getWidth] - $w0}]"
    replace_cell [get_cells $i] [lindex [get_lib_cells */$orig] 0]
  }
}
puts "WI check [tslack] [wslack]"
