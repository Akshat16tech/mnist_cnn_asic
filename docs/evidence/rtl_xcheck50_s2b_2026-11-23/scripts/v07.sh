set -u
R=$HOME/mnist_cnn_asic; W=$HOME/s_v07
for i in $(seq ${FIRST:-0} ${LAST:-49}); do
  g=$(awk -v i=$i '$1 == i {print $3}' $W/expected.txt)
  bash $R/tb/test_rtlx/run_x.sh $W $R $i $g > /dev/null
  r=$(grep -m1 '^RESULT' $W/sim_i$i.log | cut -c1-120); ns=$(grep -c 'SHADOW MISMATCH' $W/sim_i$i.log)
  echo "$(date '+%F %T') V07 img $i expected $g: ${r:-no RESULT} shadow=$ns"
  case "$r" in *" MATCH "*"x_reads=0 "*) ;; *) echo "STOP at image $i"; exit 1 ;; esac
  if test "$ns" -gt 0; then echo "STOP at image $i (shadow)"; exit 1; fi
done
echo "all images passed"
