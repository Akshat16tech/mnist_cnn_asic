# Four OpenSTA runs on s2b, one at a time: max_ss and max_ff, propagated and ideal clocks.
set -u
cd $HOME/mnist_cnn_asic
R=$PWD/pnr/openlane/runs/p119_final_t1550_s2b; G=$PWD/scripts/run; O=$HOME/s_a11_2026-11-20
P=$(find $HOME/OpenLane/pdks/volare -path '*0fe599b2*' -path '*sky130A/libs.ref*' -name 'sky130_fd_sc_hd__ss_100C_1v60.lib' | head -1)
export SRAMLIB=$(find $HOME/OpenLane/pdks/volare -path '*0fe599b2*' -name 'sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib' | head -1)
export ODB=$R/final/odb/mnist_cnn_top.odb SDC=$PWD/syn/constraints_t1550.sdc
export SPEF=$(find $R/10-openroad-rcx -name '*max*.spef' | head -1)
echo "start $(date)"; echo "openroad $(command -v openroad)"; echo "stdss $P"; echo "sram $SRAMLIB"; echo "odb $ODB"; echo "spef $SPEF"
for f in "$P" "$SRAMLIB" "$ODB" "$SPEF" "$SDC"; do [ -s "$f" ] || { echo "missing $f"; exit 1; }; done
sha256sum $ODB $SPEF $SDC | cut -c1-16
for c in max_ss max_ff; do
  if [ $c = max_ss ]; then export STDLIB=$P; else export STDLIB=$(dirname $P)/sky130_fd_sc_hd__ff_n40C_1v95.lib; fi
  for m in prop ideal; do
    if [ -e $HOME/runlogs/run_ideal_${c}_${m}.out ]; then echo "refuse: run_ideal_${c}_${m} exists"; continue; fi
    export MODE=$m CORNER=$c
    $G/run_guarded.sh ideal_${c}_${m} $HOME/runlogs $G/power_watch.sh -- openroad -no_init $O/ideal_skew.tcl
    cp $HOME/runlogs/run_ideal_${c}_${m}.out $O/sta/
    grep -a -A1 -E 'BEGIN ws_max|BEGIN ws_min' $HOME/runlogs/run_ideal_${c}_${m}.out | grep -a -v BEGIN | sed "s/^/$c $m /"
  done
done
echo "end $(date)"
