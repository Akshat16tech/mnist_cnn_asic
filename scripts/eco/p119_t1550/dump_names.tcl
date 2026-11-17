# dump_names_v1.tcl (2026-11-03): one row per name the s2b ECO lists use, read from an odb with the same lookups
# the ECO makes (sbfind of slew_buffers_v3.tcl for pass4.tsv, plain findInst for swaps.txt and list_2b.tsv).
# Row: list key inst pin master net sigtype (swap rows: list key inst - master - to:new_master); MISSING_* marks a miss.
# Env: DN_ODB DN_PASS4 DN_SWAPS DN_L2B DN_OUT. Usage: env DN_...=... openroad -no_init -no_splash -exit dump_names_v1.tcl
foreach v {DN_ODB DN_PASS4 DN_SWAPS DN_L2B DN_OUT} { if {[info exists ::env($v)] == 0} { puts "DN STOP $v not set"; exit 1 } }
read_db $::env(DN_ODB)
set b [ord::get_db_block]; set db [ord::get_db]
proc dnfind {b name esc} {
  set i [$b findInst $name]
  if {$esc && ($i eq "NULL" || $i eq "")} { set i [$b findInst [string map [list "\[" "\\\[" "\]" "\\\]"] $name]] }
  return $i
}
proc dnrow {b list key iname pin esc} {
  set i [dnfind $b $iname $esc]
  if {$i eq "NULL" || $i eq ""} { return [list $list $key $iname $pin MISSING_INST - -] }
  set m [[$i getMaster] getName]
  if {$pin eq "-"} { return [list $list $key $iname - $m - -] }
  set it [$i findITerm $pin]
  if {$it eq "NULL" || $it eq ""} { return [list $list $key $iname $pin $m MISSING_PIN -] }
  set n [$it getNet]
  if {$n eq "NULL" || $n eq ""} { return [list $list $key $iname $pin $m MISSING_NET -] }
  return [list $list $key $iname $pin $m [$n getName] [$n getSigType]]
}
set out {}
set f [open $::env(DN_PASS4) r]; gets $f hdr; set k 0
while {[gets $f l] >= 0} { if {[string length [string trim $l]]} { incr k; lassign [split $l "\t"] kind iname pin; lappend out [dnrow $b pass4 $k:$kind $iname $pin 1] } }
close $f
set f [open $::env(DN_SWAPS) r]; set sw [string trim [read $f]]; close $f; set k 0
foreach {iname mname} $sw {
  incr k; set r [dnrow $b swap $k $iname - 0]; set tm [$db findMaster $mname]
  if {$tm eq "NULL" || $tm eq ""} { set r [lreplace $r 6 6 MISSING_TARGET_MASTER] } else { set r [lreplace $r 6 6 to:$mname] }
  lappend out $r
}
set f [open $::env(DN_L2B) r]; set k 0
while {[gets $f l] >= 0} { if {[string length [string trim $l]]} { incr k; lassign [split $l "\t"] sl iname pin; lappend out [dnrow $b l2b $k $iname $pin 0] } }
close $f
set o [open $::env(DN_OUT) w]; foreach r $out { puts $o [join $r "\t"] }; close $o
set miss 0; foreach r $out { foreach c [lrange $r 4 6] { if {[string match MISSING* $c]} { incr miss; break } } }
puts "DN rows [llength $out] missing $miss insts [llength [$b getInsts]] nets [llength [$b getNets]]"
