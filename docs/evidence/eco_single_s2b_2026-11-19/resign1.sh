set -u
TV=""; if command -v /usr/bin/time > /dev/null; then TV="/usr/bin/time -v"; fi
H=/home/ak_4682; M=$H/mnist_cnn_asic; RA=$M/pnr/openlane/runs/p119_final_t1550_s2b; D=$RA/10-openroad-rcx
OL=$H/.local/lib/python3.10/site-packages/openlane/scripts; E=$H/s338_eco_2026-11-18
P=$M/docs/evidence/path_groups_s2b_2026-11-18; CC=$M/docs/evidence/corner_checks_s2b_2026-11-18
OUT=$1; X=$OUT/resign
[ "$(git -C $M rev-parse --short HEAD)" = "33b7ea0" ] || { echo "STOP head"; exit 1; }
[ -f $OUT/eco.def ] || { echo "STOP no eco.def"; exit 1; }
[ -d $X ] && { echo "STOP $X exists"; exit 1; }
mkdir -p $X/rcx $X/sta $X/lvs $X/cec
for ck in nom:0 min:1 max:2; do
  c=${ck%%:*}; k=${ck##*:}; mkdir -p $X/rcx/$c
  sed -e "s#$D/#$X/rcx/#g" -e "s#^set ::env(CURRENT_DEF) .*#set ::env(CURRENT_DEF) $OUT/eco.def#" $D/_env_ThreadPoolExecutor-2_$k.tcl > $X/rcx/env_$c.tcl
  [ "$(grep -c 'p119_final_t1550_s2b/10-' $X/rcx/env_$c.tcl)" = 0 ] || { echo "STOP env $c"; exit 1; }
  ( cd $X/rcx && SCRIPTS_DIR=$OL _TCL_ENV_IN=$X/rcx/env_$c.tcl $TV prlimit --as=7000000000 openroad -exit -no_splash $OL/openroad/rcx.tcl > rcx_$c.log 2>&1; echo "rcx $c rc=$? $(date '+%T')" )
done
for f in $P/*_*_*.tcl $CC/ss_n40C.tcl; do
  n=$(basename $f .tcl)
  sed -e "s#$RA/final/odb/mnist_cnn_top.odb#$OUT/eco.odb#" -e "s#$RA/final/spef/\([a-z]*\)/mnist_cnn_top\.\([a-z]*\)\.spef#$X/rcx/\1/mnist_cnn_top.\2.spef#" $f > $X/sta/$n.tcl
  [ "$(grep -c "$RA/final" $X/sta/$n.tcl)" = 0 ] || { echo "STOP sta paths $n"; exit 1; }
  ( cd $X/sta && $TV prlimit --as=7000000000 timeout 1800 openroad -no_splash -exit $n.tcl < /dev/null > $n.log 2>&1; echo "sta $n rc=$? $(date '+%T')" )
done
for f in $X/sta/*.log; do
  n=$(basename $f .log); r=$P/$n.log; [ -f $r ] || r=$CC/$n.log
  echo "$n record $(grep -E 'PG all max 1 ' $r | awk '{print $5}') $(grep -E 'PG all min 1 ' $r | awk '{print $5}') eco $(grep -E 'PG all max 1 ' $f | awk '{print $5}') $(grep -E 'PG all min 1 ' $f | awk '{print $5}')"
done | tee $X/sta/compare.txt
export PDK_ROOT=$H/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af PDK=sky130A SCRIPTS_DIR=$OL
( cd $X/lvs && ODB=$OUT/eco.odb OUT=$X/lvs/mnist_cnn_top.pnl.v openroad -exit -no_splash $H/lvs_eco_2026-11-18/pnl.tcl > pnl.log 2>&1; echo "pnl rc=$?" )
sed -e "s#^set ::env(CURRENT_DEF) .*#set ::env(CURRENT_DEF) $OUT/eco.def#" -e "s#^set ::env(SAVE_SPICE) .*#set ::env(SAVE_SPICE) $X/lvs/mnist_cnn_top.spice#" $RA/21-magic-spiceextraction/_env.tcl > $X/lvs/_env.tcl
( cd $X/lvs && STEP_DIR=$X/lvs _TCL_ENV_IN=$X/lvs/_env.tcl _MAGIC_SCRIPT=$OL/magic/extract_spice.tcl $TV prlimit --as=6000000000 magic -dnull -noconsole -rcfile $M/pnr/openlane/sky130A.magicrc $OL/magic/wrapper.tcl > magic.log 2>&1 < /dev/null; echo "magic rc=$? $(date '+%T')" )
sed -e "s#$RA/21-magic-spiceextraction/mnist_cnn_top.spice#$X/lvs/mnist_cnn_top.spice#" -e "s#$RA/08-openroad-fillinsertion/mnist_cnn_top.pnl.v#$X/lvs/mnist_cnn_top.pnl.v#" -e "s#$RA/23-netgen-lvs/reports/lvs.netgen.rpt#$X/lvs/lvs.netgen.rpt#" $RA/23-netgen-lvs/lvs_script.lvs > $X/lvs/lvs_script.lvs
( cd $X/lvs && netgen -batch source lvs_script.lvs > netgen.log 2>&1 )
grep -h "Final result" $X/lvs/lvs.netgen.rpt 2>/dev/null || echo "LVS NO REPORT"
cp $H/cec_eco_b_2026-11-18/cut_netlist.py $X/cec/
sed -e "s#/home/ak_4682/cec_eco_b_2026-11-18#$X/cec#g" -e "s#$E/out2/eco.nl.v#$OUT/eco.nl.v#g" $H/cec_eco_b_2026-11-18/cec_eco.sh > $X/cec/cec.sh
( bash $X/cec/cec.sh > $X/cec/run.out 2>&1; echo "cec rc=$?" )
grep -E "^== .*miter|SATISFIABLE" $X/cec/cec.log
