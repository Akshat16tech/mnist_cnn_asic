read_liberty $::env(T_LIB)
read_liberty $::env(T_SRAM)
read_db $::env(T_ODB)
read_spef $::env(T_SPEF)
read_sdc $::env(T_SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
set c $::env(T_CORNER)
