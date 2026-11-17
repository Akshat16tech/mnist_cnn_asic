set -u
O=$1; R=$2; PDK=$3; SDC=$4
SRAM=$(ls $PDK/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT*.lib | head -1)
mkdir -p $O/variant_pc
grep '^LAT ' $O/latency.txt | while read a c b n d mn e mx rest; do
  x=${c%%_*}; l=${c#*_}
  sed -E -e "s/(-source -early +)0\.9155/\1$mn/" -e "s/(-source -late +)3\.2996/\1$mx/" $SDC > $O/variant_pc/$c.sdc
  env STDLIB=$PDK/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__$l.lib SRAMLIB=$SRAM ODB=$R/09-odb-cellfrequencytables/mnist_cnn_top.odb SPEF=$R/10-openroad-rcx/$x/mnist_cnn_top.$x.spef SDC=$O/variant_pc/$c.sdc SINKS=$O/variant_pc/$c.sinks \
    openroad -no_init -no_splash -exit $O/corner.tcl < /dev/null > $O/variant_pc/$c.log 2>&1
  echo "$c early $mn late $mx rc $? results $(grep -c '^RESULT' $O/variant_pc/$c.log)"
done
