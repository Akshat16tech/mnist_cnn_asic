set blk [ord::get_db_block]
set bt [$blk findBTerm clk]; if {$bt eq "NULL"} { puts "RESULT ctw ERROR no clk port"; exit }
set queue [list [$bt getNet]]; set seen [dict create]; set tree [dict create]; set sinks [dict create]; set loads [dict create]; set nets 0
while {[llength $queue]} {
  set n [lindex $queue 0]; set queue [lrange $queue 1 end]
  set nn [$n getName]; if {[dict exists $seen $nn]} { continue }; dict set seen $nn 1; incr nets
  foreach it [$n getITerms] {
    if {[$it getIoType] ne "INPUT"} { continue }
    set inst [$it getInst]; set m [[$inst getMaster] getName]
    set outs {}
    foreach o [$inst getITerms] { if {[$o getIoType] eq "OUTPUT" && [$o getNet] ne "NULL"} { lappend outs [$o getNet] } }
    if {[regexp {__(clkbuf|clkinv|clkinvlp|buf|inv|bufinv|clkdlybuf)[a-z0-9]*_\d+$} $m]} {
      if {[llength $outs]} { dict incr tree $m; foreach o $outs { lappend queue $o } } else { dict incr loads $m }
    } else { dict incr sinks $m }
  }
}
set f [open $O/clock_tree_connectivity.txt w]
puts $f "method: walk from the clk port net through buffer and inverter cells (OpenDB connectivity, no names); clock nets visited $nets"
puts $f "tree cells (buffer/inverter with a driven output):"; dict for {k v} $tree { puts $f "  $k $v" }
puts $f "load-only buffer/inverter cells (no output net, e.g. CTS dummy loads):"; dict for {k v} $loads { puts $f "  $k $v" }
puts $f "sinks by master:"; dict for {k v} $sinks { puts $f "  $k $v" }
close $f
set tt 0; dict for {k v} $tree { incr tt $v }; set tl 0; dict for {k v} $loads { incr tl $v }; set ts 0; dict for {k v} $sinks { incr ts $v }
puts "RESULT ctw nets $nets tree_cells $tt load_cells $tl sinks $ts"
