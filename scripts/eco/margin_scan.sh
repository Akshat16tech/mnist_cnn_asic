#!/usr/bin/env bash
# margin_scan_v2.sh: 0.60 ns slew scan of any routed run, 10-28. Usage: R=run_dir O=out_dir S=out.tsv bash margin_scan_v2.sh
# v2: run, output folder and TSV come from the environment; the list is made by slewfix_v2.py (SRAM clock pins
# become sramclk rows). v1 header follows.
# margin_scan_v1.sh: slew list for ECO pass 3 at a 0.60 ns limit.
# Re-runs STA on the routed run R at all 9 corners, the way the flow's stapostpnr step
# does (corner library + TT SRAM library + corner SPEF + the config's signoff SDC, propagated clocks).
# Check 1: at the SDC's own 0.75 ns limit the slew violator count must equal the flow's checks.rpt, corner by corner.
# Then the same report at 0.60 ns goes into a stapostpnr-shaped folder so slewfix_v2.py makes the TSV unchanged.
# Read-only on the repo; writes O and S.
K=$(cd "$(dirname "$0")" && pwd)   # slewfix_v2.py sits next to this script
cd ~/mnist_cnn_asic || exit 1
R=${R:?set R}; C=${C:-pnr/openlane/config_final_t1550.json}
O=${O:?set O}; S=${S:?set S}
VP=/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref
SR=$VP/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib
for x in $O $S; do [ -e $x ] && { echo "STOP: $x exists"; exit 1; }; done
FS=$(ls -d $R/*-openroad-stapostpnr | sort -t/ -k5 -n | tail -1); echo "flow STA step: $FS"
ODB=$R/final/odb/mnist_cnn_top.odb; for x in $ODB $SR $K/slewfix_v2.py; do [ -s $x ] || { echo "STOP: $x missing"; exit 1; }; done
SDC=$(python3 -c "
import json,os,sys; c=json.load(open('$C')); v=c.get('SIGNOFF_SDC_FILE') or c.get('PNR_SDC_FILE')
v or sys.exit('none'); v=v.replace('dir::',''); print(os.path.abspath(os.path.join(os.path.dirname('$C'),v)))") || { echo "STOP: no SDC in $C"; exit 1; }
echo "SDC $SDC sha $(sha256sum $SDC | cut -c1-16); max_transition line: $(grep -n 'set_max_transition' $SDC | head -2 | tr '\n' ' ')"
mkdir -p $O/run/99-openroad-stapostpnr
bad=0
for c in max_ss_100C_1v60 nom_ss_100C_1v60 min_ss_100C_1v60 max_tt_025C_1v80 nom_tt_025C_1v80 min_tt_025C_1v80 max_ff_n40C_1v95 nom_ff_n40C_1v95 min_ff_n40C_1v95; do
  m=${c%%_*}; pv=${c#*_}; SP=$R/final/spef/$m/mnist_cnn_top.$m.spef
  [ -s $SP ] || { echo "STOP: $SP missing"; exit 1; }
  a=$(awk '/MemAvailable/{print int($2/1048576)}' /proc/meminfo); [ "$a" -ge 4 ] || { echo "STOP: MemAvailable $a GB < 4 before $c"; exit 1; }
  printf 'read_liberty {%s}\nread_liberty {%s}\nread_db {%s}\nread_spef {%s}\nread_sdc {%s}\nset_propagated_clock [all_clocks]\nputs "MARK a"\nreport_check_types -max_slew -violators\nputs "MARK b"\nset_max_transition 0.60 [current_design]\nputs "MARK c"\nreport_check_types -max_slew -violators\nputs "MARK d"\nexit\n' \
    $VP/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__$pv.lib $SR $PWD/$ODB $PWD/$SP $SDC > $O/$c.tcl
  t0=$(date +%s); ( timeout 1800 nice openroad -no_init -no_splash -exit $O/$c.tcl > $O/$c.log 2>&1 < /dev/null ); rc=$?
  n75=$(sed -n '/^MARK a/,/^MARK b/p' $O/$c.log | grep -c VIOLATED)
  fl=$(awk '/^max slew/{s=1;next} /^max (cap|fanout)/{s=0} s&&/VIOLATED/' $FS/$c/checks.rpt | grep -c .)
  mkdir -p $O/run/99-openroad-stapostpnr/$c; { echo "max slew"; sed -n '/^MARK c/,/^MARK d/p' $O/$c.log | grep -v '^MARK'; } > $O/run/99-openroad-stapostpnr/$c/checks.rpt
  n60=$(grep -c VIOLATED $O/run/99-openroad-stapostpnr/$c/checks.rpt)
  [ "$rc" = 0 ] && [ "$n75" = "$fl" ] || bad=1
  echo "== $c: rc $rc $(( $(date +%s) - t0 )) s; at 0.75 here $n75 flow $fl $([ "$n75" = "$fl" ] && echo match || echo MISMATCH); at 0.60 $n60; errors $(grep -c -E '^\[?ERROR' $O/$c.log)"
done
[ $bad = 0 ] || { echo "STOP: a corner failed or did not match the flow at 0.75; no TSV"; exit 1; }
python3 $K/slewfix_v2.py $O/run $S || exit 1
echo "== list (address pins left out by slewfix):"; cut -c1-150 $S
echo "== kinds: $(tail -n +2 $S | cut -f1 | sort | uniq -c | tr '\n' ' ')"
