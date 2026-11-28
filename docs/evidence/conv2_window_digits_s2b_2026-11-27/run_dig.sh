set -u
G=$HOME/s_a24_dig; P=$HOME/g10_power_2026-11-18; L=/tmp/pd_core4.lock; CORE=${CORE:-3}
cd $G || exit 1
for e in 3:0 2:1 1:2 4:4 8:5 11:6 61:8; do
  IFS=: read n g <<< "$e"
  D=$G/run3_sdf_max_ss_100C_1v60_15.5_img${n}_conv2
  if [ -e $D ]; then if grep -q "TCL DONE" $D/pw.log 2>/dev/null; then echo "img $n: done before, skipped"; continue; else echo "img $n: $D exists without a finished power run, stop"; break; fi; fi
  if [ -e pixels_$n.hex ]; then cmp -s pixels_$n.hex $HOME/s_v11u/pixels_$n.hex || { echo "img $n: pixels differ from s_v11u, stop"; break; }; else cp -p $HOME/s_v11u/pixels_$n.hex pixels_$n.hex; fi
  date "+%F %T img $n digit $g start, input $(sha256sum < pixels_$n.hex | cut -c1-16)"
  RUNTAG=_img${n}_conv2 IMGFILE=pixels_$n.hex EXTRA_DEFS="+define+FV=0 +define+VW_WS=200000 +define+VW_WL=2000 +define+IMGNO=$n +define+EXPECTD=$g" flock $L taskset -c $CORE bash ./run_gls3.sh sdf:max_ss_100C_1v60@15.5
  r=$(grep -m1 '^RESULT' $D/sim.log 2>/dev/null); echo "img $n $r" | cut -c1-150; grep -h VCDWIN $D/sim.log | tr '\n' ' '; echo
  case "$r" in "RESULT image=$n digit=$g expected=$g MATCH polls="*"x_reads=0 "*) ;; *) echo "img $n: not image $n digit $g MATCH with x_reads 0, stop"; break ;; esac
  if [ -s $D/w.vcd ]; then :; else echo "img $n: no VCD, stop"; break; fi
  python3 $G/shift3.py $D/w.vcd $D/w0.vcd 2000 15500; python3 $P/xcount2.py $D/w0.vcd > $D/xcount.txt; head -3 $D/xcount.txt
  sed -e "s#VCDFILE#$D/w0.vcd#" $P/pw_template.tcl > $D/pw.tcl
  ( cd $HOME/mnist_cnn_asic && flock $L taskset -c $CORE timeout 3600 openroad -no_init -no_splash -exit $D/pw.tcl ) > $D/pw.log 2>&1
  echo "img $n power rc $? done $(grep -c 'TCL DONE' $D/pw.log) $(grep -h Annotated $D/pw.log) STA-1452 $(grep -c STA-1452 $D/pw.log)"
  awk '/BEGIN_VCD/{f=1} f && /^Total/{print "img '$n' digit '$g' VCD total W", $5; exit}' $D/pw.log
  echo "img $n vcd sha16 $(sha256sum < $D/w.vcd | cut -c1-16) bytes $(stat -c %s $D/w.vcd)" >> $G/vcd_sha.txt
done
date '+%F %T all done'
