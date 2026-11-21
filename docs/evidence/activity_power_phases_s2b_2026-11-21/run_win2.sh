set -u
G=/home/ak_4682/s_a24_win/w; P=/home/ak_4682/g10_power_2026-11-18; cd $G
for w in pool2:321200:1500 fc2:347152:460; do
  IFS=: read n ws wl <<< "$w"; date "+%F %T $n start"
  RUNTAG=_$n IMGFILE=pixels_0.hex EXTRA_DEFS="+define+FV=0 +define+VW_WS=$ws +define+VW_WL=$wl" bash ./run_gls3.sh sdf:max_ss_100C_1v60@15.5
  D=$G/run3_sdf_max_ss_100C_1v60_15.5_$n; r=$(grep -m1 '^RESULT' $D/sim.log); echo "$n $r" | cut -c1-150; grep -h VCDWIN $D/sim.log | tr '\n' ' '; echo
  case "$r" in *" MATCH polls="*"x_reads=0 "*) ;; *) echo "$n: not MATCH with x_reads 0, stop"; break ;; esac
  if [ -s $D/w.vcd ]; then :; else echo "$n: no VCD, stop"; break; fi
  python3 $G/shift3.py $D/w.vcd $D/w0.vcd $wl 15500; python3 $P/xcount2.py $D/w0.vcd > $D/xcount.txt; head -3 $D/xcount.txt
  sed -e "s#VCDFILE#$D/w0.vcd#" $P/pw_template.tcl > $D/pw.tcl
  ( cd $HOME/mnist_cnn_asic && timeout 3600 openroad -no_init -no_splash -exit $D/pw.tcl ) > $D/pw.log 2>&1
  echo "$n power rc $? done $(grep -c 'TCL DONE' $D/pw.log) $(grep -h Annotated $D/pw.log) STA-1452 $(grep -c STA-1452 $D/pw.log)"
done
date '+%F %T all done'
