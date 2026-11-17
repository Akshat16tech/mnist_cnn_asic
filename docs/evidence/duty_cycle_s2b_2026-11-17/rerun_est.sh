set -u
O=$1; R=$2; PDK=$3; E=$4
for f in $(grep -L '^RESULT' $O/est/*.log); do b=$(basename $f .log); c=${b%_d*}; d=${b##*_d}; x=${c%%_*}; l=${c#*_}
  mv $f $O/est/$b.failed_nolib
  SL=$(grep -o 'read_liberty {[^}]*sram[^}]*}' $E/$c.tcl | sed -e 's/read_liberty {//' -e 's/}$//')
  env STDLIB=$PDK/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__$l.lib SRAMLIB=$SL ODB=$R/09-odb-cellfrequencytables/mnist_cnn_top.odb SPEF=$R/10-openroad-rcx/$x/mnist_cnn_top.$x.spef SDC=$O/duty$d.sdc \
    openroad -no_init -no_splash -exit $O/corner_duty.tcl < /dev/null > $O/est/$b.log 2>&1
  echo "$(date +%T) est $c d$d rc $? results $(grep -c '^RESULT' $O/est/$b.log) sram $(basename $SL)"
done
