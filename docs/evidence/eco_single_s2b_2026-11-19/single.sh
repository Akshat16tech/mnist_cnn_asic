set -u
F=/home/ak_4682/s338_single_2026-11-19; E=/home/ak_4682/s338_eco_2026-11-18; M=/home/ak_4682/mnist_cnn_asic
S=$M/docs/evidence/eco_method_s2b_2026-11-18/scripts; RD=$M/pnr/openlane/runs/p119_final_t1550_s2b/final/def/mnist_cnn_top.def
OUT=$F/out1
[ -e $OUT ] && { echo "STOP $OUT exists"; exit 1; }
for p in openroad magic magicdnull klayout yosys; do if pgrep -x $p > /dev/null; then echo "STOP $p running"; exit 1; fi; done
TV=""; if command -v /usr/bin/time > /dev/null; then TV="/usr/bin/time -v"; fi
echo "time wrapper: ${TV:-none}"
mkdir $OUT
( cd $OUT && ECO_IN=$E/in.odb ECO_OUT=$OUT SWAPS="fanout2936 sky130_fd_sc_hd__buf_12" $TV prlimit --as=7000000000 openroad -exit -no_splash $S/eco_local3.tcl > eco.log 2>&1; echo "eco rc=$? $(date '+%T')" )
grep -E '^ECO:' $OUT/eco.log
[ -s $OUT/eco.def ] || { echo "STOP no eco.def"; exit 1; }
python3 $E/defdiff_full.py $RD $OUT/eco.def > $OUT/defdiff_full.txt
N=$(awk '/^nets changed/{f=1;next} /^components A/{f=0} f{print $1}' $OUT/defdiff_full.txt | paste -sd,)
echo "nets changed: $N"
if [ -n "$N" ]; then python3 $E/touched.py $OUT/eco.def fanout2936 "$N" > $OUT/touched.txt; tail -2 $OUT/touched.txt; fi
bash $F/resign1.sh $OUT
echo "--- peak RSS per call"
grep -H 'Maximum resident set size' $OUT/eco.log $OUT/resign/rcx/*.log $OUT/resign/sta/*.log $OUT/resign/lvs/magic.log 2>/dev/null | sed "s#$OUT/##"
echo DONE
