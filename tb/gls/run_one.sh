# One image of the s2b final netlist under OSS-CVC with SDF. Args: corner image tag.
# Writes a new folder $OUT/<tag>_<corner>_img<image> and one row in $OUT/result.csv.
# SDF names another SDF file, FV the start value of _29394_, DEFS more defines.
set -u
cd "$(dirname "$0")" || exit 1; . ./env.sh
c=${1:?corner}; i=${2:?image}; tag=${3:?tag}
F=${SDF:-$SDFDIR/$c/mnist_cnn_top__$c.sdf}; P=$IMGDIR/pixels_$i.hex
for x in "$CVC" "$NL" "$LIB" "$SRAM" "$F" "$P" "$WEIGHTS" "$EXPECTED"; do [ -f "$x" ] || { echo "no $x"; exit 1; }; done
g=$(awk -v i="$i" '$1 == i {print $3}' "$EXPECTED"); [ -n "$g" ] || { echo "no expected digit for image $i"; exit 1; }
mkdir -p "$OUT"; D=$OUT/${tag}_${c}_img$i; mkdir "$D" || exit 1
cp tb_gls.v csb_xcheck.vh rstmon.vh "$D/"; cp "$P" "$D/pixels.hex"; cp "$WEIGHTS" "$D/weights_all.hex"
sha256sum "$NL" "$LIB" "$SRAM" "$F" tb_gls.v csb_xcheck.vh "$P" "$WEIGHTS" > "$D/inputs.sha256"
printf '$sdf_annotate("%s", tb.dut);\n' "$F" > "$D/sdf_inc.vh"
s=$(date '+%F %T'); t0=$(date +%s); ulimit -v 4000000
( cd "$D" && "$CVC" +define+WITHSDF +define+TPERIOD=15.5 +define+FV=${FV:-0} +define+IMGNO=$i +define+EXPECTD=$g ${DEFS:-} \
    tb_gls.v "$NL" "$V/primitives.v" "$SRAM" -v "$LIB" > compile.log 2>&1 )
[ -x "$D/cvcsim" ] || { echo "compile failed, see $D/compile.log"; exit 1; }
( cd "$D" && ./cvcsim ${PLUS:-} > sim.log 2>&1 )
e=$(awk '/SDF errors during/{sub(/^[ *]*/, ""); print $1; exit}' "$D/compile.log")
a=$(grep -c '\[3106\]' "$D/compile.log")
v=$(grep -c 'timing violation' "$D/sim.log"); vs=$(grep 'timing violation' "$D/sim.log" | grep -c '_u_sram')
r=$(grep -m1 '^RESULT' "$D/sim.log" | tr ',' ';'); h=$(sha256sum < "$D/sim.log" | cut -c1-64)
[ -f "$OUT/result.csv" ] || echo "tag,corner,image,fv,defs,start,wall_s,sdf_errors,sdf_net_warnings,violations,sram_violations,sim_log_sha256,result" > "$OUT/result.csv"
echo "$tag,$c,$i,${FV:-0},${DEFS:-},$s,$(( $(date +%s) - t0 )),${e:-0},$a,$v,$vs,$h,${r:-none}" | tee -a "$OUT/result.csv"
