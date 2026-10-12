set -u
# Step 1484 (strike 2 of 1461; 1461 streamed the stale tb/test_top/weights_all.hex): 6.2 part 3, SDF gate-level simulation of the signed-off 19 ns netlist under OSS-CVC with the Phase 1 harness
# (docs/evidence/sdf_gls_cvc_2026-10-05 and _images_2026-10-05): images 0, 340, 449, 460 at max_ss@19 and min_ff@19, plus
# the timing canary max_ss@12 on image 0. New: renamed copies of the 19 ns netlist and SDFs, the committed weights file
# weights/hex/weights_all.hex (the file cocotb's WEIGHT_HEX reads, sha 6ea31994...), golden digits and pixel files checked against the current Python golden model.
# Prep runs in the foreground; the 9 runs go one after another in the background (setsid nohup), about 3 h.
OUT=$HOME/scratch/s1484; R=$HOME/mnist_cnn_asic; TB=$R/tb/test_top; G=$HOME/scratch/cvc_gls
RD=$HOME/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco/final; NL0=$RD/nl/mnist_cnn_top.nl.v
NSHA=2675fa59b215fbc0e0273fc4fbe84b80cc7e87bea382cecc91b2b16e0329696b
[ -e $OUT ] && { echo "STOP: $OUT exists"; exit 1; }
for f in $NL0 $RD/sdf/max_ss_100C_1v60/mnist_cnn_top__max_ss_100C_1v60.sdf $RD/sdf/min_ff_n40C_1v95/mnist_cnn_top__min_ff_n40C_1v95.sdf $G/env_ren.sh $G/run_gls3.sh $G/tb_gls.v $G/nettype_wire.v $G/arrmon.vh $G/xcheck.vh $G/ren/ren_escaped.py $G/pixels.hex $G/pixels_340.hex $G/pixels_449.hex $G/pixels_460.hex $G/golden_340.txt $G/golden_449.txt $G/golden_460.txt $R/weights/hex/weights_all.hex; do [ -s $f ] || { echo "STOP: missing $f"; exit 1; }; done
[ "$(sha256sum $NL0 | cut -d' ' -f1)" = $NSHA ] || { echo "STOP: netlist sha differs"; exit 1; }
I=$R/docs/evidence/sdf_gls_cvc_images_2026-10-05
cmp -s $G/run_gls3.sh $I/scripts/run_gls3.sh && echo "== run_gls3.sh = committed copy" || { echo "STOP: $G/run_gls3.sh differs from $I/scripts/run_gls3.sh"; exit 1; }
T=$(ls $I/runs/*/tb_gls.v 2>/dev/null | head -n 1); [ -n "$T" ] && cmp -s $G/tb_gls.v $T && echo "== tb_gls.v = the copy in $T" || { echo "STOP: $G/tb_gls.v differs from the committed run copy ($T)"; exit 1; }
mkdir -p $OUT/ren/sdf/max_ss_100C_1v60 $OUT/ren/sdf/min_ff_n40C_1v95
cp $G/run_gls3.sh $G/tb_gls.v $G/nettype_wire.v $G/arrmon.vh $G/xcheck.vh $OUT/; cp $R/weights/hex/weights_all.hex $OUT/
for i in 340 449 460; do cp $G/pixels_$i.hex $OUT/; done; cp $G/pixels.hex $OUT/pixels_0.hex
python3 $G/ren/ren_escaped.py $NL0 $OUT/ren/mnist_cnn_top.nl.v $OUT/ren/map.tsv \
  $RD/sdf/max_ss_100C_1v60/mnist_cnn_top__max_ss_100C_1v60.sdf:$OUT/ren/sdf/max_ss_100C_1v60/mnist_cnn_top__max_ss_100C_1v60.sdf \
  $RD/sdf/min_ff_n40C_1v95/mnist_cnn_top__min_ff_n40C_1v95.sdf:$OUT/ren/sdf/min_ff_n40C_1v95/mnist_cnn_top__min_ff_n40C_1v95.sdf > $OUT/ren/ren.log 2>&1 || { echo "STOP: ren_escaped.py failed"; cat $OUT/ren/ren.log; exit 1; }
echo "== ren_escaped: $(tr '\n' ' ' < $OUT/ren/ren.log | cut -c1-300)"
echo "== map rows $(grep -c . $OUT/ren/map.tsv); backslashes left: netlist $(grep -c '\\' $OUT/ren/mnist_cnn_top.nl.v), max_ss sdf $(grep -c '\\' $OUT/ren/sdf/max_ss_100C_1v60/*.sdf), min_ff sdf $(grep -c '\\' $OUT/ren/sdf/min_ff_n40C_1v95/*.sdf)"
sed -e "s#NL=[^;]*#NL=$OUT/ren/mnist_cnn_top.nl.v#" -e "s#SDFDIR=.*#SDFDIR=$OUT/ren/sdf#" $G/env_ren.sh > $OUT/env_ren.sh
echo "== env_ren.sh:"; tr ';' '\n' < $OUT/env_ren.sh | sed 's/^ *//'
grep -q "NL=$OUT/ren/mnist_cnn_top.nl.v" $OUT/env_ren.sh && grep -q "SDFDIR=$OUT/ren/sdf" $OUT/env_ren.sh || { echo "STOP: env_ren.sh not rewritten"; exit 1; }
echo "== weights used: weights/hex/weights_all.hex $(sha256sum $OUT/weights_all.hex | cut -c1-16); Phase 1 CVC copy $(sha256sum $G/weights_all.hex | cut -c1-16); stale tb/test_top copy (not used) $(sha256sum $TB/weights_all.hex | cut -c1-16)"
[ "$(sha256sum $OUT/weights_all.hex | cut -c1-16)" = 6ea31994e312178c ] || { echo "STOP: weights file sha is not 6ea31994e312178c"; exit 1; }
grep -q '"weights", "hex", "weights_all.hex"' $TB/test_real_mnist.py || { echo "STOP: cocotb WEIGHT_HEX does not point at weights/hex/weights_all.hex"; exit 1; }
( cd $TB && PYTHONPATH=$TB timeout 600 python3 - $OUT <<'PY' ) > $OUT/golden_check.txt 2>&1
import sys
o = sys.argv[1]
try:
    import numpy as np
    from test_real_mnist import load_mnist, quantize_pixel, golden
except Exception as e:
    print('IMPORT_FAILED %r' % (e,)); sys.exit(0)
imgs, labels = load_mnist(461); params = golden.load_params()
old = {0: 7}
for i in (340, 449, 460): old[i] = int(open('%s/../cvc_gls/golden_%d.txt' % (o, i)).read().split()[0])
for i in (0, 340, 449, 460):
    q = [quantize_pixel(int(b)) for b in imgs[i]]
    sp = [v - 256 if v > 127 else v for v in q]
    py, _ = golden.predict(np.array(sp, dtype=np.int64), params)
    f = [int(x, 16) for x in open('%s/pixels_%d.hex' % (o, i)).read().split() if not x.startswith('//')]
    enc = 'quantized' if f == q else ('raw' if f == [int(b) for b in imgs[i]] else 'NEITHER')
    open('%s/golden_%d.txt' % (o, i), 'w').write('%d\n' % py)
    print('IMG %d label %d golden_now %d golden_phase1 %d %s; pixels file %d values, matches %s' % (i, int(labels[i]), py, old[i], 'SAME' if py == old[i] else 'DIFFERENT', len(f), enc))
PY
cat $OUT/golden_check.txt
grep -q IMPORT_FAILED $OUT/golden_check.txt && { for i in 340 449 460; do cp $G/golden_$i.txt $OUT/; done; echo 7 > $OUT/golden_0.txt; echo "== golden model not importable: Phase 1 golden digits used; cross-check against the 500-image CSV later"; }
for i in 0 340 449 460; do [ -s $OUT/golden_$i.txt ] || { echo "STOP: no golden_$i.txt (see golden_check.txt)"; exit 1; }; done
[ "$(grep -c '^IMG ' $OUT/golden_check.txt)" = 4 ] && grep -q NEITHER $OUT/golden_check.txt && { echo "STOP: a pixel file matches neither encoding"; exit 1; }
cat > $OUT/runs.sh <<EOS
echo \$\$ > $OUT/sid
cd $OUT || exit 1
echo "START \$(date '+%F %T')"
for i in 0 340 449 460; do e=\$(cat golden_\$i.txt)
  for c in max_ss_100C_1v60@19 min_ff_n40C_1v95@19; do
    env IMGFILE=pixels_\$i.hex EXTRA_DEFS="+define+IMGNO=\$i +define+EXPECTD=\$e" RUNTAG=_i\$i bash run_gls3.sh sdf:\$c < /dev/null; echo "RUN \$i \$c END \$(date '+%F %T')"
  done
done
env IMGFILE=pixels_0.hex EXTRA_DEFS="+define+IMGNO=0 +define+EXPECTD=\$(cat golden_0.txt)" RUNTAG=_canary bash run_gls3.sh sdf:max_ss_100C_1v60@12 < /dev/null; echo "RUN canary END \$(date '+%F %T')"
echo "ALL END \$(date '+%F %T')"
EOS
setsid nohup bash $OUT/runs.sh > $OUT/runs.log 2>&1 < /dev/null &
sleep 60
P=$(cat $OUT/sid); echo "== launched: sid $P; $(ps -o pid=,etime= -p $P 2>/dev/null | tr -s ' ')"; cat $OUT/runs.log; ls $OUT | grep '^run3' ; free -m | sed -n 2p
echo "== END step 1484 (9 runs in the background, about 3 h; progress: cat $OUT/result.csv)"
