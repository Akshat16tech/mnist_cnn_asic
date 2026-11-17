set -u
O=$1; R=$2; PDK=$3
SL=$(ls $PDK/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT*.lib | head -1)
for c in max_ss_100C_1v60 min_ss_100C_1v60 nom_ss_100C_1v60 max_tt_025C_1v80 min_tt_025C_1v80 nom_tt_025C_1v80 max_ff_n40C_1v95 min_ff_n40C_1v95 nom_ff_n40C_1v95; do x=${c%%_*}; l=${c#*_}
  if [ $c = max_ss_100C_1v60 ]; then S=1; else S=0; fi
  env STRUCT=$S STDLIB=$PDK/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__$l.lib SRAMLIB=$SL ODB=$R/09-odb-cellfrequencytables/mnist_cnn_top.odb SPEF=$R/10-openroad-rcx/$x/mnist_cnn_top.$x.spef SDC=$O/constraints_t1550_rst_timed.sdc \
    openroad -no_init -no_splash -exit $O/rstsync.tcl < /dev/null > $O/$c.log 2>&1; echo "$c rc $? async $(grep -c '^ASYNC ' $O/$c.log) negmin $(grep -m1 '^NEGMIN count' $O/$c.log)"
done
