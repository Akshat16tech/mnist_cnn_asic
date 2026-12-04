set -u
cd $HOME/s_v11b
C=${CORNER:?}
for i in $(seq ${FIRST:-1} ${LAST:-50}); do
  g=$(awk -v i=$i '$1 == i {print $3}' expected.txt)
  RUNTAG=_img$i IMGFILE=pixels_$i.hex EXTRA_DEFS="+define+FV=0 +define+IMGNO=$i +define+EXPECTD=$g" bash ./run_gls3.sh sdf:$C@15.5
  d=run3_sdf_${C}_15.5_img$i
  r=$(grep -m1 '^RESULT' $d/sim.log | cut -c1-140); tv=$(grep -c 'timing violation' $d/sim.log)
  echo "$(date '+%F %T') img $i expected $g: ${r:-no RESULT} violations=$tv"
  case "$r" in *" MATCH "*) ;; *) echo "STOP at image $i"; exit 1 ;; esac
  if test "$tv" -gt 0; then echo "STOP at image $i (timing violations)"; exit 1; fi
done
echo "all images passed"
