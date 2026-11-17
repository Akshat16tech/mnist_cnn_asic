set -u
W=$1; R=$2; PDK=$3; B=$4
SL=$(ls $PDK/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT*.lib | head -1)
for f in $B/sdc/*.sdc; do c=$(basename $f .sdc); x=${c%%_*}; l=${c#*_}
  env STDLIB=$PDK/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__$l.lib SRAMLIB=$SL ODB=$R/09-odb-cellfrequencytables/mnist_cnn_top.odb SPEF=$R/10-openroad-rcx/$x/mnist_cnn_top.$x.spef SDC=$f \
    openroad -no_init -no_splash -exit $W/outwin_end.tcl < /dev/null > $W/log2/$c.log 2>&1; echo "$c rc $? arr $(grep -c '^s_' $W/log2/$c.log) err $(grep -c -i 'error' $W/log2/$c.log)"
done
