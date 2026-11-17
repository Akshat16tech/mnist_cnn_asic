set -u
W=$1; R=$2; PDK=$3; SDC=$4
SL=$(ls $PDK/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT*.lib | head -1)
for c in max_ss_100C_1v60 min_ss_100C_1v60 nom_ss_100C_1v60 max_tt_025C_1v80 min_tt_025C_1v80 nom_tt_025C_1v80 max_ff_n40C_1v95 min_ff_n40C_1v95 nom_ff_n40C_1v95; do x=${c%%_*}; l=${c#*_}
  env STDLIB=$PDK/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__$l.lib SRAMLIB=$SL ODB=$R/09-odb-cellfrequencytables/mnist_cnn_top.odb SPEF=$R/10-openroad-rcx/$x/mnist_cnn_top.$x.spef SDC=$SDC \
    openroad -no_init -no_splash -exit $W/mpw.tcl < /dev/null > $W/log/$c.log 2>&1
  echo "$c rc $? err $(grep -c '^ERR' $W/log/$c.log) violated $(sed -n '/BEGIN violators/,/END violators/p' $W/log/$c.log | grep -c -i 'VIOLATED') clkpins $(grep -c '^CLKPIN' $W/log/$c.log)"
done
