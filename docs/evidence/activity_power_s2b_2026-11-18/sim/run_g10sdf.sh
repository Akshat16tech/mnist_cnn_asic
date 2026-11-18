set -u
G=$HOME/g10_sdf_2026-11-18; P=$HOME/g10_power_2026-11-18; cd $G
for w in conv1:40000:2000 load:100:1800 pool1:99000:2000 conv2:200000:2000 fc1:330000:5000; do
  IFS=: read n ws wl <<< "$w"; date "+%F %T $n start"
  RUNTAG=_$n IMGFILE=pixels_0.hex EXTRA_DEFS="+define+FV=0 +define+VW_WS=$ws +define+VW_WL=$wl" bash ./run_gls3.sh sdf:max_ss_100C_1v60@15.5
  D=$G/run3_sdf_max_ss_100C_1v60_15.5_$n; r=$(grep -m1 '^RESULT' $D/sim.log); echo "$n $r" | cut -c1-150; grep -h VCDWIN $D/sim.log | tr '\n' ' '; echo
  case "$r" in *" MATCH polls="*"x_reads=0 "*) ;; *) echo "$n: not MATCH with x_reads 0, stop"; break ;; esac
  [ -s $D/w.vcd ] || { echo "$n: no VCD, stop"; break; }
  python3 $G/shift3.py $D/w.vcd $D/w0.vcd $wl 15500; python3 $P/xcount2.py $D/w0.vcd > $D/xcount.txt; head -3 $D/xcount.txt
  sed -e "s#VCDFILE#$D/w0.vcd#" $P/pw_template.tcl > $D/pw.tcl
  ( cd $HOME/mnist_cnn_asic && timeout 3600 openroad -no_init -no_splash -exit $D/pw.tcl ) > $D/pw.log 2>&1
  echo "$n power rc $? done $(grep -c 'TCL DONE' $D/pw.log) $(grep -h Annotated $D/pw.log) STA-1452 $(grep -c STA-1452 $D/pw.log)"
  mkdir -p $G/phases/$n; cp -p $D/pw.log $G/phases/$n/pw.log
done
python3 $P/energy2.py $G/phases | tee $G/phases/energy.txt; date '+%F %T all done'
