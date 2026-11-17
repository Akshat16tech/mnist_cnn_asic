set -u
O=$1; R=$2; PDK=$3; SDC=$4
SRAM=$(ls $PDK/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT*.lib | head -1); echo "sram lib $SRAM"
C="max_ss_100C_1v60 min_ss_100C_1v60 nom_ss_100C_1v60 max_tt_025C_1v80 min_tt_025C_1v80 nom_tt_025C_1v80 max_ff_n40C_1v95 min_ff_n40C_1v95 nom_ff_n40C_1v95"
run() { local p=$1 s=$2 c x l; mkdir -p $O/$p; for c in $C; do x=${c%%_*}; l=${c#*_}
  env STDLIB=$PDK/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__$l.lib SRAMLIB=$SRAM ODB=$R/09-odb-cellfrequencytables/mnist_cnn_top.odb SPEF=$R/10-openroad-rcx/$x/mnist_cnn_top.$x.spef SDC=$s SINKS=$O/$p/$c.sinks \
    openroad -no_init -no_splash -exit $O/corner.tcl > $O/$p/$c.log 2>&1; echo "$(date +%T) $p $c rc $? results $(grep -c '^RESULT' $O/$p/$c.log)"; done; }
run record $SDC
python3 $O/summary.py gate $O $R/final/metrics.json || { echo "STOP: record pass does not reproduce the flow"; exit 3; }
python3 $O/summary.py lat $O | tee $O/latency.txt
read _ E _ L < <(tail -n 1 $O/latency.txt)
sed -E -e "s/(-source -early +)0\.9155/\1$E/" -e "s/(-source -late +)3\.2996/\1$L/" $SDC > $O/constraints_t1550_vclk_s2b.sdc
diff $SDC $O/constraints_t1550_vclk_s2b.sdc
run variant $O/constraints_t1550_vclk_s2b.sdc
python3 $O/summary.py table $O | tee $O/table.txt
