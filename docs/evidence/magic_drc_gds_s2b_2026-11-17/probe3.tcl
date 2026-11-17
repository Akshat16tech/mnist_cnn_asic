source $::env(PROBE_ENV)
lef read $::env(TECH_LEF)
foreach l $::env(MACRO_LEFS) { lef read $l }
gds noduplicates yes
gds read $::env(PROBE_GDS)
load $::env(DESIGN_NAME)
set s sky130_sram_1kbyte_1rw1r_8x1024_8
puts "PROBE3 version [version]"
puts "PROBE3 sram child cells: [llength [cellname list children $s]]"
puts "PROBE3 top children with UZ_: [llength [lsearch -all [cellname list children $::env(DESIGN_NAME)] UZ_*]]"
load $s
box values 0 0 91060 89292
select area
puts "PROBE3 sram paint types: [lindex [what -list] 0]"
quit -noprompt
