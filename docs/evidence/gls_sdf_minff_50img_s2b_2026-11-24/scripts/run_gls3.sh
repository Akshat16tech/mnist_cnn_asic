# One image of the signed-off netlist under OSS-CVC. Args: nosdf | sdf:<corner>[@<period ns>] (several, run in order).
# Each run: compile in run_<mode>/, simulate, append a row to result.csv.
set -u
cd "$(dirname "$0")"; . ./env_ren.sh
ulimit -v 4000000
[ -f result.csv ] || echo "mode,start,end,compile_s,compile_rss_kB,sim_s,sim_rss_kB,timing_violations,result" > result.csv
for m in "$@"; do
  D=run3_${m//[:@]/_}${RUNTAG:-}; mkdir -p $D; cp tb_gls.v weights_all.hex nettype_wire.v arrmon.vh xcheck.vh vw.vh $D/; cp ${IMGFILE:-pixels.hex} $D/pixels.hex; defs=""
  case $m in
    nosdf) ;;
    sdf:*) c=${m#sdf:}; per=""; case $c in *@*) per=${c#*@}; c=${c%@*} ;; esac; f=$SDFDIR/$c/mnist_cnn_top__$c.sdf; [ -f $f ] || { echo "$m: no $f"; continue; }
           echo "\$sdf_annotate(\"$f\", tb.dut);" > $D/sdf_inc.vh; defs=+define+WITHSDF; [ -n "$per" ] && defs="$defs +define+TPERIOD=$per" ;;
    *) echo "unknown mode $m"; continue ;;
  esac
  s=$(date '+%F %T'); t0=$(date +%s)
  ( cd $D && /usr/bin/time -v -o compile.time $C $defs ${EXTRA_DEFS:-} tb_gls.v $NL $V/primitives.v $SRAM -v $LIB > compile.log 2>&1 )
  t1=$(date +%s); cr=$(awk -F': ' '/Maximum resident/{print $2}' $D/compile.time)
  if [ -x $D/cvcsim ]; then
    ( cd $D && /usr/bin/time -v -o sim.time ./cvcsim > sim.log 2>&1 )
    sr=$(awk -F': ' '/Maximum resident/{print $2}' $D/sim.time)
  else sr=NA; echo "$m: compile failed" > $D/sim.log; fi
  t2=$(date +%s)
  res=$(grep -m1 '^RESULT' $D/sim.log | tr ',' ';'); tv=$(grep -c 'timing violation' $D/sim.log)
  echo "$m,$s,$(date '+%F %T'),$((t1 - t0)),${cr:-NA},$((t2 - t1)),$sr,$tv,${res:-none}" >> result.csv
done
