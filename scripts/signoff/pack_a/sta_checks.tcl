# Sourced by run.sh after the design, parasitics and SDC are loaded. Needs globals C (corner) and O (out dir).
set sram {}
foreach i [get_cells *] { if {[string match sky130_sram* [get_property $i ref_name]]} { lappend sram [get_full_name $i] } }
set fh [open $O/sram_insts.txt w]; puts $fh [join $sram "\n"]; close $fh
puts "RESULT setup [format %.3f [expr {[sta::worst_slack_cmd max]*1e9}]] hold [format %.3f [expr {[sta::worst_slack_cmd min]*1e9}]]"
report_check_types -max_slew -max_capacitance -max_fanout -violators > $O/drv_$C.rpt
if {$C == "nom_tt_025C_1v80"} {
  set raw $O/unconstrained_raw.txt
  if {[catch {check_setup -verbose -unconstrained_endpoints > $raw} e]} {
    puts "RESULT check_setup redirect failed: $e"
    sta::redirect_file_begin $raw; check_setup -verbose -unconstrained_endpoints; sta::redirect_file_end
  }
  set fh [open $raw]; set lines [split [read $fh] "\n"]; close $fh
  set out [open $O/unconstrained.txt w]; set n 0; set conb 0; set skipped 0
  foreach l $lines {
    set t [string trim $l]
    if {$t == "" || [string match "Warning*" $t]} { continue }
    if {[llength [get_ports -quiet $t]]} { set obj [get_ports $t]; set own {} } elseif {[llength [get_pins -quiet $t]]} { set obj [get_pins $t]; set own [get_full_name [get_cells -of_objects $obj]] } else { incr skipped; puts $out "UNRESOLVED $t"; continue }
    incr n; set refs {}
    if {[catch {set blk [ord::get_db_block]; set u [string map {"\\" ""} $t]; if {$own eq ""} { set bt [$blk findBTerm $u]; if {$bt eq "NULL"} { error "no bterm $u" }; set dn [$bt getNet] } else { set k [string last / $u]; set in [string range $u 0 [expr {$k - 1}]]; set pn [string range $u [expr {$k + 1}] end]; set ii NULL; foreach cand [list $in [string range $t 0 [expr {[string last / $t] - 1}]] [string map {"[" "\\[" "]" "\\]"} $in]] { set ii [$blk findInst $cand]; if {$ii ne "NULL"} { break } }; if {$ii eq "NULL"} { error "no inst $in" }; set itm [$ii findITerm $pn]; if {$itm eq "NULL"} { error "no iterm $pn on [$ii getName]" }; set dn [$itm getNet] }; if {$dn eq "NULL"} { error "no net" }; foreach it [$dn getITerms] { if {[$it getIoType] eq "OUTPUT"} { lappend refs [[[$it getInst] getMaster] getName] } }} e]} { puts $out "ERROR odb $t: $e" }
    set refs [lsort -unique $refs]; set drv [expr {[llength $refs] ? [join $refs ,] : "none"}]
    if {[llength $refs] && [llength [lsearch -all -inline -not $refs *conb*]] == 0} { incr conb }
    puts $out "$t $drv"
  }
  puts $out "TOTAL $n CONB $conb UNRESOLVED $skipped"; close $out
  foreach net {VDD VSS} {
    if {[catch {check_power_grid -net $net} r]} { puts "RESULT pdn $net ERROR $r" } else { puts "RESULT pdn $net $r" }
  }
  report_floating_nets -verbose
}
