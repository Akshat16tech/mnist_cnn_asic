set -u
O=$1; PDK=$2; E=$3; RF=$4; RB=$5; SDC=$6
TT=$(ls $PDK/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT*.lib | head -1)
for lay in final base; do
  if [ $lay = final ]; then ODB=$RF/09-odb-cellfrequencytables/mnist_cnn_top.odb; SP=$RF/10-openroad-rcx; else ODB=$(ls $RB/final/odb/*.odb 2>/dev/null | head -1); SP=$RB/final/spef; fi
  [ -s "$ODB" ] || { echo "$lay: no odb, skipped"; continue; }
  for c in min_ff_n40C_1v95 max_ff_n40C_1v95; do x=${c%%_*}; l=${c#*_}; SPEF=$(ls $SP/$x/*.spef | head -1)
    for s in tt est; do if [ $s = tt ]; then SL=$TT; else SL=$(grep -o 'read_liberty {[^}]*sram[^}]*}' $E/$c.tcl | sed -e 's/read_liberty {//' -e 's/}$//'); fi
      env STDLIB=$PDK/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__$l.lib SRAMLIB=$SL ODB=$ODB SPEF=$SPEF SDC=$SDC openroad -no_init -no_splash -exit $O/sramhold.tcl < /dev/null > $O/${lay}_${c}_$s.log 2>&1
      echo "$(date +%T) $lay $c $s rc $? hold lines $(grep -c '^HOLD' $O/${lay}_${c}_$s.log) clk lines $(grep -c '^CLK' $O/${lay}_${c}_$s.log) odb $(sha256sum $ODB | cut -c1-16)"
    done; done; done
