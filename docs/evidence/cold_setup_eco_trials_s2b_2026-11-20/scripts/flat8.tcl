read_liberty $::env(STDLIB)
read_liberty $::env(SRAMLIB)
read_db $::env(ODB)
read_sdc $::env(SDC)
set_propagated_clock [all_clocks]
set_wire_rc -signal -layer met2
set_wire_rc -clock -layer met5
source $::env(FLATLIB)
puts "BEGIN f"
estimate_parasitics -placement; regslack before
flat_all
estimate_parasitics -placement; regslack after
puts "END f"
exit
