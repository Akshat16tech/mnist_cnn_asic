# Images 340, 449, 460 at max_ss and min_ff, the two corners of one image in parallel.
cd "$(dirname "$0")"
for i in 340 449 460; do
  e=$(cat golden_$i.txt)
  for c in max_ss_100C_1v60 min_ff_n40C_1v95; do
    env IMGFILE=pixels_$i.hex EXTRA_DEFS="+define+IMGNO=$i +define+EXPECTD=$e" RUNTAG=_i$i bash run_gls3.sh sdf:$c &
  done
  wait
done
