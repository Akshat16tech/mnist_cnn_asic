gds read $::env(GDS)
load sky130_sram_1kbyte_1rw1r_8x1024_8
select top cell
extract all
ext2spice hierarchy off
ext2spice format ngspice
ext2spice -o sram_flat.spice
quit -noprompt
