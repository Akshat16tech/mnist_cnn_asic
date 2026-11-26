set -u
cd $HOME/s_v11u
for i in $(seq ${FIRST:?} ${STEP:-1} ${LAST:?}); do
  g=$(awk -v i=$i '$1 == i {print $3}' expected.txt)
  RUNTAG=_ud_fv1_img$i IMGFILE=pixels_$i.hex EXTRA_DEFS="+define+FV=1 +define+UNIT_DELAY=#1 +define+TPERIOD=15.5 +define+IMGNO=$i +define+EXPECTD=$g +define+FUNCTIONAL" bash ./run_gls3.sh nosdf
  d=run3_nosdf_ud_fv1_img$i
  r=$(grep -m1 '^RESULT' $d/sim.log | cut -c1-140); tv=$(grep -c 'timing violation' $d/sim.log)
  echo "$(date '+%F %T') img $i expected $g: ${r:-no RESULT} violations=$tv"
  case "$r" in *" MATCH "*) ;; *) echo "STOP at image $i"; exit 1 ;; esac
  if test "$tv" -gt 0; then echo "STOP at image $i (timing violations)"; exit 1; fi
done
echo "all images passed"
