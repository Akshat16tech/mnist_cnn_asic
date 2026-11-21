cd /home/ak_4682/mnist_cnn_asic/tb/test_assert
for c in NONE STATE WL CLIP AXI; do
  if [ "$c" = NONE ]; then D=""; else D="+define+CANARY_$c"; fi
  make SIM_BUILD=/home/ak_4682/s_v05/b_$c SB_DEFS="$D" SB_IMAGES=0 SB_OUT=/home/ak_4682/s_v05/sb_$c.json COCOTB_RESULTS_FILE=/home/ak_4682/s_v05/r_$c.xml > /home/ak_4682/s_v05/log_$c.txt 2>&1
  echo "$c rc=$? $(grep -o -E 'PASS=[0-9]+ FAIL=[0-9]+' /home/ak_4682/s_v05/log_$c.txt | tail -1) $(grep -o -E 'A_[A-Z]+[^"]{0,30}' /home/ak_4682/s_v05/log_$c.txt | head -1)"
done
