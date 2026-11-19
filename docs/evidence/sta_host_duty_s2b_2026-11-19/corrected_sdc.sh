# Corrected-SDC check of s2b: host-model I/O SDC per corner with the clk waveform at 45 and 55 percent duty.
# usage: bash corrected_sdc.sh OUTDIR PDK_ROOT_SKY130A CORNER_TCL
set -u
O=$1; PDK=$2; CT=$3
R=pnr/openlane/runs/p119_final_t1550_s2b
H=docs/evidence/io_budget_host_s2b_2026-11-17/sdc
E=docs/evidence/sta_est_9corner_s2b_2026-10-30/est_v3b
mkdir -p $O/sdc $O/sta
for f in $H/*.sdc; do c=$(basename $f .sdc); x=${c%%_*}; l=${c#*_}
  SL=$(sed -n 2p $E/$c.tcl | sed 's/^read_liberty {\(.*\)}$/\1/')
  for d in 45 55; do w=$(python3 -c "print(round(15.5*$d/100, 4))")
    s=$O/sdc/${c}_d$d.sdc
    sed "s#^create_clock -name clk -period 15.5 \[get_ports clk\]#create_clock -name clk -period 15.5 -waveform {0 $w} [get_ports clk]#" $f > $s
    n=$(grep -c "waveform {0 $w}" $s)
    if [ "$n" = 1 ]; then
      env STDLIB=$PDK/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__$l.lib SRAMLIB=$SL ODB=$R/09-odb-cellfrequencytables/mnist_cnn_top.odb SPEF=$R/10-openroad-rcx/$x/mnist_cnn_top.$x.spef SDC=$s \
        openroad -no_init -no_splash -exit $CT < /dev/null > $O/sta/${c}_d$d.log 2>&1
      echo "$c d$d rc $? sram $(basename $SL) $(grep '^RESULT' $O/sta/${c}_d$d.log | grep -v ' n_' | cut -d' ' -f2- | tr '\n' ' ')"
    else echo "$c d$d SKIP: waveform lines $n"; fi
  done
done
