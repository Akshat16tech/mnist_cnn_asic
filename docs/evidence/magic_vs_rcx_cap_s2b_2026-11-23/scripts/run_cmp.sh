set -u
W=$HOME/s_a29b; R=$HOME/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/spef
for c in nom min max; do
  timeout 1800 python3 $HOME/s_a29/cmp_cap.py $W/mnist_cnn_top.spice $R/$c/mnist_cnn_top.$c.spef > $W/cmp/cmp_$c.txt 2>&1
  rc=$?
  echo "A29CMP $c rc=$rc | $(head -1 $W/cmp/cmp_$c.txt) | $(grep -m1 'ratio: median' $W/cmp/cmp_$c.txt)"
  if test "$rc" = 0 && grep -q 'ratio: median' $W/cmp/cmp_$c.txt; then :; else echo "STOP at $c"; exit 1; fi
done
