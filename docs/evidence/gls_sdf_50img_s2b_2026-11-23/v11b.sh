set -u
cd /home/ak_4682/s_v11b
for i in $(seq ${FIRST:-1} ${LAST:-50}); do
  g=$(awk -v i=$i '$1 == i {print $3}' expected.txt)
  RUNTAG=_img$i IMGFILE=pixels_$i.hex EXTRA_DEFS="+define+FV=0 +define+IMGNO=$i +define+EXPECTD=$g" bash ./run_gls3.sh sdf:max_ss_100C_1v60@15.5
  r=$(grep -m1 '^RESULT' run3_sdf_max_ss_100C_1v60_15.5_img$i/sim.log | cut -c1-140)
  echo "$(date '+%F %T') img $i expected $g: ${r:-no RESULT}"
  case "$r" in *" MATCH "*) ;; *) echo "STOP at image $i"; exit 1 ;; esac
done
echo "MATCH $(grep -c ' MATCH ' result.csv) MISMATCH $(grep -c MISMATCH result.csv) of $(grep -c '^sdf' result.csv)"
