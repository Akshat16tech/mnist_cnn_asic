set -u
W=$1; R=$2; PDK=$3; shift 3
SL=$(ls $PDK/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT*.lib | head -1); mkdir -p $W/logs_sta
for c in "$@"; do x=${c%%_*}; l=${c#*_}
  env STDLIB=$PDK/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__$l.lib SRAMLIB=$SL ODB=$R/09-odb-cellfrequencytables/mnist_cnn_top.odb SPEF=$R/10-openroad-rcx/$x/mnist_cnn_top.$x.spef SDC=$R/final/sdc/mnist_cnn_top.sdc \
    openroad -no_init -no_splash -exit $W/sta_dout_rst.tcl < /dev/null > $W/logs_sta/$c.log 2>&1
  echo "$c $(grep -m1 '^COUNT' $W/logs_sta/$c.log) $(awk '/^BEGIN/{s=$2} /slack \(/{v[s]=$1} END{printf "dout_min %s dout_max %s rst_min %s rst_max %s", v["dout_min"], v["dout_max"], v["rst_min"], v["rst_max"]}' $W/logs_sta/$c.log) err $(grep -c -i -E '^error|^\[ERROR' $W/logs_sta/$c.log)"
done
