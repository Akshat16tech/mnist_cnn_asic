proc say {m} { puts "PG: $m"; flush stdout }
proc floating {} { set n 0; set cells 0
  foreach i [[ord::get_db_block] getInsts] { set f 0
    foreach t [$i getITerms] { if {[[$t getMTerm] getSigType] in {POWER GROUND} && [$t getNet] eq "NULL"} { incr f } }
    if {$f} { incr n $f; incr cells; if {$cells <= 3} { say "  e.g. [$i getName] ([[$i getMaster] getName]) $f floating power pins" } } }
  return "$n pins on $cells cells" }
read_db $::env(E)/loop2.odb
say "before: floating power/ground pins: [floating]"
add_global_connection -net VDD -pin_pattern {^VPWR$} -power
add_global_connection -net VDD -pin_pattern {^VPB$}
add_global_connection -net VSS -pin_pattern {^VGND$} -ground
add_global_connection -net VSS -pin_pattern {^VNB$}
global_connect
say "after:  floating power/ground pins: [floating]"
write_db $::env(E)/loop2_pg.odb; say "wrote loop2_pg.odb"
