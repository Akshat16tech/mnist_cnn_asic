set -u
# Step 1446: 5.4 static IR drop and EM on the signed-off 19 ns database (p63_19ns_eco) with the committed Pack C method
# (scripts/signoff/pack_c/ir_em.tcl: ff_n40C_1v95 cells + TT SRAM lib, max SPEF, 1.95 V; STRAPS and edge-fed sources), in two
# activity variants: default (comparable with 2026-09-30) and the conv1 VCD window from 5.3. Read-only on runs and repo.
OUT=$HOME/scratch/s1446; R=$HOME/mnist_cnn_asic; RD=$HOME/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco/final
VP=/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref
FF=$VP/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ff_n40C_1v95.lib; SR=$VP/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib
VCD=$HOME/scratch/s1440/conv1/w0.vcd; P=$R/scripts/signoff/pack_c
[ -e $OUT ] && { echo "STOP: $OUT exists"; exit 1; }
for f in $FF $SR $RD/odb/mnist_cnn_top.odb $RD/spef/max/mnist_cnn_top.max.spef $RD/sdc/mnist_cnn_top.sdc $RD/def/mnist_cnn_top.def $VCD $P/ir_em.tcl $P/vsrc_edge.py; do [ -s $f ] || { echo "STOP: missing $f"; exit 1; }; done
mkdir -p $OUT; cd $R
python3 - $P/ir_em.tcl $OUT/ir_em_act.tcl <<'PY' || { echo "STOP: could not build the activity variant"; exit 1; }
import sys
s = open(sys.argv[1]).read(); a = 'set_propagated_clock [all_clocks]\n'
if not s.count(a) == 1: print('set_propagated_clock line found %d times' % s.count(a)); sys.exit(1)
s = s.replace(a, a + 'if {[info exists VCD]} { read_vcd -scope mnist_cnn_top $VCD }\nputs "BEGIN_POWER"; report_power -digits 6; puts "END_POWER"\n')
open(sys.argv[2], 'w').write(s); print('== activity variant written: read_vcd (conv1 only) + report_power after set_propagated_clock')
PY
python3 $P/vsrc_edge.py $RD/def/mnist_cnn_top.def $OUT 1.95 > $OUT/vsrc_edge.log 2>&1; echo "== vsrc_edge.py rc $?: $(cat $OUT/vsrc_edge.log | tr '\n' ' ' | cut -c1-200)"
for n in VDD VSS; do [ -s $OUT/vsrc_edge_$n.loc ] || { echo "STOP: no $OUT/vsrc_edge_$n.loc; $OUT has: $(ls $OUT | tr '\n' ' ')"; exit 1; }; echo "   vsrc_edge_$n.loc $(grep -c . $OUT/vsrc_edge_$n.loc) lines (2026-09-30 database: 106 sources per net)"; done
for M in straps edge; do for A in default conv1; do
  T=$OUT/ir_${M}_$A.tcl
  { echo "set FFLIB {$FF}"; echo "set SRAMLIB {$SR}"; echo "set ODB {$RD/odb/mnist_cnn_top.odb}"; echo "set SPEF {$RD/spef/max/mnist_cnn_top.max.spef}"
    echo "set SDC {$RD/sdc/mnist_cnn_top.sdc}"; echo "set O {$OUT/$A}"; echo "set MODE $M"; echo "set PITCH 12"; echo "set VDDV 1.95"
    [ $A = conv1 ] && echo "set VCD {$VCD}"; echo "source {$OUT/ir_em_act.tcl}"; echo "exit"; } > $T
  mkdir -p $OUT/$A; [ $M = edge ] && cp $OUT/vsrc_edge_VDD.loc $OUT/vsrc_edge_VSS.loc $OUT/$A/
  T0=$(date +%s); timeout 3600 openroad -no_init -no_splash -exit $T < /dev/null > $OUT/ir_${M}_$A.log 2>&1
  echo "== $M $A: rc $? in $(( $(date +%s) - T0 )) s; $(grep -c 'RESULT end' $OUT/ir_${M}_$A.log) of 2 nets; $(grep -h -m1 'Annotated' $OUT/ir_${M}_$A.log)"
done; done
python3 - $OUT <<'PY' | tee $OUT/summary.txt
import sys, re
o = sys.argv[1]; old = {('straps', 'VDD'): 0.150, ('straps', 'VSS'): 0.150, ('edge', 'VDD'): 0.773, ('edge', 'VSS'): 0.767}
rows = []; ann = {}
print('IR drop and EM at ff_n40C_1v95 (1.95 V), max SPEF, p63_19ns_eco; old = 2026-09-30 so_ef854d9_eco2 (30 ns, old RTL, default activity)')
for M in ('straps', 'edge'):
    for A in ('default', 'conv1'):
        t = open('%s/ir_%s_%s.log' % (o, M, A), errors='replace').read()
        pw = re.search(r'BEGIN_POWER(.*?)END_POWER', t, re.S); tot = None
        if pw:
            for l in pw.group(1).split('\n'):
                w = l.split()
                if len(w) >= 5 and w[0] == 'Total': tot = float(w[4]) * 1e3
        m = re.search(r'Annotated (\d+) pin', t); ann[(M, A)] = int(m.group(1)) if m else 0
        print('%-6s %-8s total power %s mW (ff 1.95 V)%s; VCD pins annotated %d' % (M, A, '%.3f' % tot if tot else 'MISSING', ' = %.2f mA' % (tot / 1.95) if tot else '', ann[(M, A)]))
        for b in re.split(r'RESULT start ', t)[1:]:
            net = b.split()[1]
            wc = re.search(r'Worstcase IR drop\s*:\s*([-0-9.eE+]+)', b); av = re.search(r'Average IR drop\s*:\s*([-0-9.eE+]+)', b)
            em = re.search(r'Maximum current\s*:\s*([-0-9.eE+]+)', b)
            f = lambda x: '%.4f' % (float(x.group(1)) * 1e3) if x else 'MISSING'
            rows.append((M, A, net, float(wc.group(1)) * 1e3 if wc else None))
            print('   %-3s worst %s mV, avg %s mV, %s of 90 mV, EM max segment current %s mA; old worst %.3f mV' % (net, f(wc), f(av), ('%.2f %%' % (float(wc.group(1)) * 1e3 / 90 * 100)) if wc else 'MISSING', f(em), old[(M, net)]))
ok = len(rows) == 8 and all(r[3] is not None and r[3] < 90 for r in rows) and ann[('straps', 'conv1')] > 0 and ann[('edge', 'conv1')] > 0
got = [r for r in rows if r[3] is not None]
w = max(got, key=lambda r: r[3]) if got else None
print('VERDICT %s: %d of 8 net results; worst %s; conv1 pins annotated straps %d edge %d' % ('PASS' if ok else 'FAIL', len(rows), ('%.4f mV (%s %s %s) = %.2f %% of 90 mV' % (w[3], w[0], w[1], w[2], w[3] / 90 * 100)) if w else 'none', ann[('straps', 'conv1')], ann[('edge', 'conv1')]))
PY
echo "== END step 1446 (outputs in $OUT)"
