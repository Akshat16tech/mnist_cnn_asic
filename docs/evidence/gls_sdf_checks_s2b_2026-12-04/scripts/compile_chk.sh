# Compile only: reads the $sdf_annotate error count with the SRAM model named in ./env_ren.sh.
# Same compile line as run_gls3.sh line 16; no simulation is started.
set -u
cd "$(dirname "$0")"; . ./env_ren.sh
ulimit -v 4000000
for m in "$@"; do
  D=chk_${m//[:@]/_}; mkdir -p $D; cp tb_gls.v weights_all.hex nettype_wire.v arrmon.vh xcheck.vh vw.vh pixels.hex $D/
  c=${m#sdf:}; per=""; case $c in *@*) per=${c#*@}; c=${c%@*} ;; esac; f=$SDFDIR/$c/mnist_cnn_top__$c.sdf
  if test -f "$f"; then :; else echo "$m: no $f"; continue; fi
  echo "\$sdf_annotate(\"$f\", tb.dut);" > $D/sdf_inc.vh; defs="+define+WITHSDF +define+TPERIOD=$per"
  ( cd $D && /usr/bin/time -v -o compile.time $C $defs tb_gls.v $NL $V/primitives.v $SRAM -v $LIB > compile.log 2>&1 )
  echo "$m | SRAM $SRAM | cvcsim $(test -x $D/cvcsim && echo built || echo missing) | $(grep -h 'SDF errors' $D/compile.log | head -1 | cut -c1-40)"
done
