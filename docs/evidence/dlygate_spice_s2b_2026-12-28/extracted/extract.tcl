load /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/mag/sky130_fd_sc_hd__dlygate4sd3_1
select top cell
extract do local
extract all
ext2spice format ngspice
ext2spice scale off
ext2spice subcircuit on
ext2spice subcircuit top on
ext2spice cthresh 0
ext2spice rthresh infinite
ext2spice -o par.spice
quit -noprompt
