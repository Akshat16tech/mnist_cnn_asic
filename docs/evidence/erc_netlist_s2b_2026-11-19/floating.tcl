read_db $::env(ODB)
set b [ord::get_db_block]
puts "MARK nets [llength [$b getNets]] insts [llength [$b getInsts]]"
puts "MARK base start"
report_floating_nets -verbose
puts "MARK base end"
foreach i [$b getInsts] { if {[string match *__buf_* [[$i getMaster] getName]]} { set it [$i findITerm A]; break } }
set n [odb::dbNet_create $b canary_float]
$it disconnect
$it connect $n
puts "MARK canary on [[$it getInst] getName] pin A"
report_floating_nets -verbose
puts "MARK canary end"
exit
