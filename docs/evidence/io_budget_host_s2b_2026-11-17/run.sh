set -u
W=$1; R=$2; PDK=$3; V=$4
SL=$(ls $PDK/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT*.lib | head -1)
for f in $W/sdc/*.sdc; do c=$(basename $f .sdc); x=${c%%_*}; l=${c#*_}
  env STDLIB=$PDK/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__$l.lib SRAMLIB=$SL ODB=$R/09-odb-cellfrequencytables/mnist_cnn_top.odb SPEF=$R/10-openroad-rcx/$x/mnist_cnn_top.$x.spef SDC=$f SINKS=$W/sta/$c.sinks \
    openroad -no_init -no_splash -exit $V/corner.tcl < /dev/null > $W/sta/$c.log 2>&1; echo "$c rc $? results $(grep -c '^RESULT' $W/sta/$c.log)"
done
