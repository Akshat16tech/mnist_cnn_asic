read_db $::env(ODB)
set b [ord::get_db_block]; set dbu [$b getDbUnitsPerMicron]
proc xy {it} { if {[catch {set r [$it getAvgXY]}]} { return {na na} }; if {[llength $r] == 3} { return [lrange $r 1 2] }; return $r }
set f [open $::env(OUT)/pins.tsv w]
foreach inst [$b getInsts] {
  if {[string match "sky130_sram*" [[$inst getMaster] getName]] == 0} { continue }
  foreach it [$inst getITerms] {
    set m [[$it getMTerm] getName]
    if {[regexp {^(addr0|addr1)\[|^clk1$} $m] == 0} { continue }
    set n [$it getNet]; if {$n == "NULL"} { puts $f "[$inst getName]\t$m\tnonet"; continue }
    set drv "none"; set dm "-"; set d "na"; set sinks 0
    foreach t [$n getITerms] { if {[[$t getMTerm] getIoType] == "OUTPUT"} { set drv [[$t getInst] getName]; set dm [[[$t getInst] getMaster] getName]; set dx $t } else { incr sinks } }
    if {[string equal $drv "none"] == 0} { lassign [xy $it] px py; lassign [xy $dx] qx qy; if {[string equal $px "na"] == 0 && [string equal $qx "na"] == 0} { set d [format %.1f [expr {(abs($px-$qx)+abs($py-$qy))/double($dbu)}]] } }
    puts $f "[$inst getName]\t$m\t[$n getName]\t$drv\t$dm\t$d\t$sinks"
  }
}
close $f
set g [open $::env(OUT)/fanout.txt w]
set fi [$b findInst fanout2620]
if {$fi == "NULL"} { puts $g "fanout2620 not found" } else {
  set n [[$fi findITerm X] getNet]; array set c {}
  foreach t [$n getITerms] { set mm [[[$t getInst] getMaster] getName]; if {[info exists c($mm)]} { incr c($mm) } else { set c($mm) 1 } }
  puts $g "net [$n getName] driver [[$fi getMaster] getName]"; foreach k [lsort [array names c]] { puts $g "  $k $c($k)" }
}
close $g; puts "TCL DONE"
