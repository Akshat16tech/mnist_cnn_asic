set -u
G=$HOME/g10_sdf_2026-11-18; n=$1
I=$HOME/mnist_cnn_asic/docs/evidence/sdf_gls_cvc_images_2026-10-05/inputs/pixels_$n.hex
cd $G
D=run3_sdf_max_ss_100C_1v60_15.5_img${n}_conv2
if [ -e $D ]; then echo "EXISTS $D, stop"; exit 1; fi
if [ -e pixels_$n.hex ]; then cmp pixels_$n.hex $I || { echo "pixels_$n.hex differs, stop"; exit 1; }; else cp -p $I pixels_$n.hex; fi
echo "$(date '+%F %T') image $n start, input $(sha256sum pixels_$n.hex | cut -c1-16)"
RUNTAG=_img${n}_conv2 IMGFILE=pixels_$n.hex EXTRA_DEFS="+define+FV=0 +define+VW_WS=200000 +define+VW_WL=2000" bash ./run_gls3.sh sdf:max_ss_100C_1v60@15.5
grep -h -E "^RESULT|VCDWIN" $D/sim.log
ls -la $D/w.vcd 2>/dev/null | awk '{print "vcd bytes", $5}'
echo "$(date '+%F %T') image $n done"
