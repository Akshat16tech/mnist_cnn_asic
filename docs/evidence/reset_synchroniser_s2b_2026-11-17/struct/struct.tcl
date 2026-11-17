read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_spef $::env(SPEF)
read_sdc $::env(SDC)
proc safe {tag body} { if {[catch {uplevel 1 $body} e]} { puts "ERR $tag: $e" } }
proc pinfo {p} { set c [get_cells -of_objects $p]; return "[get_full_name $p] [get_property $p direction] [get_property $c ref_name]" }
safe rstport { set n [get_nets -of_objects [get_ports rst]]; puts "RSTNET [get_full_name $n] pins [llength [get_pins -of_objects $n]]"; foreach p [get_pins -of_objects $n] { puts "RSTPIN [pinfo $p]" } }
safe rstfanout { set e [all_fanout -from [get_ports rst] -endpoints_only -flat]; puts "RSTEND count [llength $e]"; foreach x $e { puts "RSTEND [get_full_name $x]" } }
foreach f {_29161_ _29162_} { foreach pn {D Q CLK SET_B} {
  safe "$f/$pn" { set n [get_nets -of_objects [get_pins $f/$pn]]; set ps [get_pins -of_objects $n]
    set drv {}; foreach p $ps { if {[get_property $p direction] eq "output"} { lappend drv [pinfo $p] } }
    puts "CONN $f/$pn net [get_full_name $n] pins [llength $ps] driver [join $drv {, }]"
    if {[llength $ps] <= 6} { foreach p $ps { puts "  PIN [pinfo $p]" } } } } }
safe syncq { set e [all_fanout -from [get_pins _29162_/Q] -endpoints_only -flat]; set na 0; set kinds {}
  foreach x $e { if {[catch {get_property $x lib_pin_name} ln]} { set ln port }; if {[regexp {^(SET_B|RESET_B|SET|RESET)$} $ln]} { incr na; puts "SYNCQ async [get_full_name $x]" }; dict incr kinds $ln }
  puts "SYNCQ endpoints [llength $e] async $na kinds $kinds" }
exit
