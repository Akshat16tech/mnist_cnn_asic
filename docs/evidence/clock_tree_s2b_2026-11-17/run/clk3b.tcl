read_db $::env(ODB)
proc out {s} { puts $s; flush stdout }
set blk [ord::get_db_block]
out "STAGE leaf"
foreach nn {clk clknet_5_10__leaf_clk clknet_5_21__leaf_clk clknet_5_0__leaf_clk} {
  set n [$blk findNet $nn]; if {$n eq "NULL"} { out "LEAF $nn missing"; continue }
  foreach bt [$n getBTerms] { out "LEAF $nn port [$bt getName]" }
  foreach it [$n getITerms] { set i [$it getInst]; lassign [$i getLocation] x y; out "LEAF $nn [$i getName]/[[$it getMTerm] getName] [[$i getMaster] getName] [expr {$x/1000.0}] [expr {$y/1000.0}]" }
}
out "STAGE levels"
proc trace {pin} { set blk [ord::get_db_block]; set it [$blk findITerm $pin]; if {$it eq "NULL"} { out "LEVELS $pin notfound"; return }; set lv 0; set path {}
  while {$lv < 40} { set n [$it getNet]; if {$n eq "NULL"} break; set d ""; foreach t [$n getITerms] { if {[$t isOutputSignal]} { set d $t } }
    if {$d eq ""} { lappend path "port:[$n getName]"; break }; set i [$d getInst]; lappend path "[$i getName]:[[$i getMaster] getName]"; incr lv
    set it ""; foreach t [$i getITerms] { if {[$t isInputSignal]} { set it $t; break } }; if {$it eq ""} break }
  out "LEVELS $pin $lv [join $path { <- }]" }
foreach p {_29279_/CLK _29726_/CLK _29428_/CLK _29236_/CLK _29781_/CLK} { trace $p }
out "STAGE done"
exit
