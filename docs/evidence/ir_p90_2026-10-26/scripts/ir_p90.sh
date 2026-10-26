set -u
OUT=$HOME/ir_p90_2026-10-26; R=$HOME/mnist_cnn_asic; RD=$R/pnr/openlane/runs/p90_19ns_ring_c40h10_ant/final
VP=/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref
FF=$VP/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ff_n40C_1v95.lib; SR=$VP/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib
LEF=$VP/sky130_fd_sc_hd/techlef/sky130_fd_sc_hd__nom.tlef; P=$R/scripts/signoff/pack_c
[ -e $OUT ] && { echo "STOP: $OUT exists"; exit 1; }
for f in $FF $SR $LEF $RD/odb/mnist_cnn_top.odb $RD/spef/max/mnist_cnn_top.max.spef $RD/sdc/mnist_cnn_top.sdc $RD/def/mnist_cnn_top.def $P/ir_em.tcl $P/vsrc_edge.py $P/ir_report.py; do [ -s $f ] || { echo "STOP: missing $f"; exit 1; }; done
mkdir -p $OUT/default; cd $R
python3 - $P/ir_em.tcl $OUT/ir_em_act.tcl <<'PY' || { echo "STOP: could not build the power variant"; exit 1; }
import sys
s = open(sys.argv[1]).read(); a = 'set_propagated_clock [all_clocks]\n'
if not s.count(a) == 1: print('set_propagated_clock line found %d times' % s.count(a)); sys.exit(1)
open(sys.argv[2], 'w').write(s.replace(a, a + 'puts "BEGIN_POWER"; report_power -digits 6; puts "END_POWER"\n'))
PY
python3 $P/vsrc_edge.py $RD/def/mnist_cnn_top.def $OUT 1.95 > $OUT/vsrc_edge.log 2>&1; echo "== vsrc_edge.py rc $?: $(tr '\n' ' ' < $OUT/vsrc_edge.log | cut -c1-200)"
for n in VDD VSS; do [ -s $OUT/vsrc_edge_$n.loc ] || { echo "STOP: no vsrc_edge_$n.loc"; exit 1; }; done
{ echo "read_liberty {$FF}"; echo "read_liberty {$SR}"; echo "read_db {$RD/odb/mnist_cnn_top.odb}"
  echo 'foreach net {VDD VSS} { if {[catch {check_power_grid -net $net} m]} { puts "CPG $net ERROR $m" } else { puts "CPG $net OK $m" } }'; echo "exit"; } > $OUT/cpg.tcl
timeout 1800 openroad -no_init -no_splash -exit $OUT/cpg.tcl < /dev/null > $OUT/cpg.log 2>&1; echo "== check_power_grid rc $?"; grep -h '^CPG' $OUT/cpg.log | cut -c1-300
for M in straps edge; do
  T=$OUT/ir_${M}_default.tcl
  { echo "set FFLIB {$FF}"; echo "set SRAMLIB {$SR}"; echo "set ODB {$RD/odb/mnist_cnn_top.odb}"; echo "set SPEF {$RD/spef/max/mnist_cnn_top.max.spef}"
    echo "set SDC {$RD/sdc/mnist_cnn_top.sdc}"; echo "set O {$OUT/default}"; echo "set MODE $M"; echo "set PITCH 12"; echo "set VDDV 1.95"
    echo "source {$OUT/ir_em_act.tcl}"; echo "exit"; } > $T
  [ $M = edge ] && cp $OUT/vsrc_edge_VDD.loc $OUT/vsrc_edge_VSS.loc $OUT/default/
  T0=$(date +%s); timeout 3600 openroad -no_init -no_splash -exit $T < /dev/null > $OUT/ir_${M}_default.log 2>&1; rc=$?
  echo "== $M: rc $rc in $(( $(date +%s) - T0 )) s; $(grep -c 'RESULT end' $OUT/ir_${M}_default.log) of 2 nets"
  grep -h -E 'RESULT start|Worstcase IR drop|Average IR drop' $OUT/ir_${M}_default.log | cut -c1-160
  ln -s $OUT/ir_${M}_default.log $OUT/default/ir_$M.log
done
( cd $OUT/default && timeout 1800 python3 $P/ir_report.py $OUT/default $RD/def/mnist_cnn_top.def $LEF 90 < /dev/null ) > $OUT/default/ir_report.out 2>&1; echo "== ir_report rc $?"
cat $OUT/default/ir_report.out
echo "== END ir_p90 (outputs in $OUT)"
