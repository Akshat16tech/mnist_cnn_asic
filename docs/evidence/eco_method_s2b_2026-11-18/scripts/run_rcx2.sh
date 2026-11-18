set -u
H=/home/ak_4682; M=$H/mnist_cnn_asic; RA=$M/pnr/openlane/runs/p119_final_t1550_s2b; D=$RA/10-openroad-rcx
OL=$H/.local/lib/python3.10/site-packages/openlane/scripts; E=$H/s338_eco_2026-11-18; X=$E/rcx2
[ "$(git -C $M rev-parse --short HEAD)" = "038cffe" ] || { echo "STOP head"; exit 1; }
cd $X
for job in ctl:max:2 eco:max:2 eco:nom:0 eco:min:1; do
  v=${job%%:*}; r=${job#*:}; c=${r%%:*}; k=${r##*:}
  O=$X/$v; mkdir -p $O/$c
  [ -f $O/$c/mnist_cnn_top.$c.spef ] && { echo "STOP exists $v $c"; exit 1; }
  if [ $v = eco ]; then DEF=$E/out2/eco.def; else DEF=$RA/09-odb-cellfrequencytables/mnist_cnn_top.def; fi
  sed -e "s#$D/#$O/#g" -e "s#^set ::env(CURRENT_DEF) .*#set ::env(CURRENT_DEF) $DEF#" $D/_env_ThreadPoolExecutor-2_$k.tcl > $O/env_$c.tcl
  n=$(grep -c "p119_final_t1550_s2b/10-" $O/env_$c.tcl)
  [ "$n" = 0 ] || { echo "STOP $n paths still point into step 10"; exit 1; }
  grep -E "SAVE_|CURRENT_DEF|RCX_LEF" $O/env_$c.tcl | sed 's#/home/ak_4682/##' | cut -c1-150
  echo "== $(date '+%T') $v $c"
  ( cd $O && SCRIPTS_DIR=$OL _TCL_ENV_IN=$O/env_$c.tcl prlimit --as=7000000000 openroad -exit -no_splash $OL/openroad/rcx.tcl > rcx_$c.log 2>&1; echo "rc=$? $(date '+%T')" )
done
H2='^\*(DATE|VENDOR|PROGRAM|VERSION|DESIGN_FLOW) '
echo "ctl max against record, differing lines: $(diff <(grep -v -E "$H2" ctl/max/mnist_cnn_top.max.spef) <(grep -v -E "$H2" $RA/final/spef/max/mnist_cnn_top.max.spef) | wc -l)"
sha256sum */*/*.spef | cut -c1-16
