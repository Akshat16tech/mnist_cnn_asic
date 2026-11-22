set -u
R=$HOME/mnist_cnn_asic; D=$HOME/s_v06; P=$R/docs/evidence/sdf_gls_cvc_images_2026-10-05/inputs
sed 's/ -s tb / -s tb -s fi_probe fi_probe.v /' $R/tb/test_rtlx/run_x.sh > $D/run_fi_x.sh
while read n tgt val a b exp; do
  W=$D/w$n; mkdir -p $W
  cp $R/weights/hex/weights_all.hex $R/tb/test_rtlx/tb_rtlx.v $P/pixels_340.hex $W/
  sed -e "s#TARGET#$tgt#g; s#VALUE#$val#; s#START#$a#; s#STOP#$b#; s#NN#$n#g" $D/fi_template.v > $W/fi_probe.v
  bash $D/run_fi_x.sh $W $R 340 3 > $W/run.out 2>&1
  L=$W/sim_i340.log
  echo "FI$n target=$tgt expect=[$exp] first=[$(grep -m1 'SHADOW MISMATCH' $L | cut -c17-45)] lines=$(grep -c 'SHADOW MISMATCH' $L) forced=$(grep -c 'FI force' $L) $(grep -m1 '^RESULT' $L | cut -c1-48)"
done < $D/faults.txt
date '+%F %T fi done'
