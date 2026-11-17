set -u
O=$1; R=$2; PDK=$3; E=$4
TT=$(ls $PDK/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT*.lib | head -1); echo "tt sram lib $TT"
C="max_ss_100C_1v60 min_ss_100C_1v60 nom_ss_100C_1v60 max_tt_025C_1v80 min_tt_025C_1v80 nom_tt_025C_1v80 max_ff_n40C_1v95 min_ff_n40C_1v95 nom_ff_n40C_1v95"
for s in tt est; do mkdir -p $O/$s; for c in $C; do x=${c%%_*}; l=${c#*_}
  if [ $s = tt ]; then SL=$TT; else SL=$(grep -o '/[^ }]*EST\.lib' $E/$c.tcl | head -1); fi
  for d in 45 50 55; do
    env STDLIB=$PDK/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__$l.lib SRAMLIB=$SL ODB=$R/09-odb-cellfrequencytables/mnist_cnn_top.odb SPEF=$R/10-openroad-rcx/$x/mnist_cnn_top.$x.spef SDC=$O/duty$d.sdc \
      openroad -no_init -no_splash -exit $O/corner_duty.tcl < /dev/null > $O/$s/${c}_d$d.log 2>&1
    echo "$(date +%T) $s $c d$d rc $? results $(grep -c '^RESULT' $O/$s/${c}_d$d.log) sram $(basename $SL)"
  done; done; done
