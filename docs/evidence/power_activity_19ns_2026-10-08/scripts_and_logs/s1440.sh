set -u
# Step 1440: 5.3 activity-based power at 19 ns. Five gate-level runs of image 0 on p63_19ns_eco (zero delay, 19 ns clock), each
# dumping one window after start (vcd_ctrl and test_power.py from Step 1438), at most 3 at a time; each VCD is time-shifted to 0
# (Step 1439 fix) and read by OpenROAD at nom_tt. Energy per inference = sum over phases of power x clocks x 19 ns.
OUT=$HOME/scratch/s1440; S38=$HOME/scratch/s1438; TB=$HOME/mnist_cnn_asic/tb/test_top; RD=$HOME/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco/final
VP=/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref
V1=$VP/sky130_fd_sc_hd/verilog; V0=${PDK_ROOT:-none}/sky130A/libs.ref/sky130_fd_sc_hd/verilog; NL=$RD/nl/mnist_cnn_top.nl.v
WINS="load:100:1800 conv1:40000:2000 pool1:99000:2000 conv2:200000:2000 fc1:330000:5000"
[ -e $OUT ] && { echo "STOP: $OUT exists"; exit 1; }
for f in $S38/vcd_ctrl.v $S38/test_power.py $NL $RD/odb/mnist_cnn_top.odb $RD/spef/nom/mnist_cnn_top.nom.spef $RD/sdc/mnist_cnn_top.sdc $V1/primitives.v $V1/sky130_fd_sc_hd.v $V0/primitives.v $V0/sky130_fd_sc_hd.v $TB/sram_quiet.v $VP/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__tt_025C_1v80.lib $VP/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib; do [ -s $f ] || { echo "STOP: missing $f"; exit 1; }; done
mkdir -p $OUT; echo $$ > $OUT/sid; cp $S38/vcd_ctrl.v $S38/test_power.py $OUT/
log() { echo "$(date '+%F %T') $*" | tee -a $OUT/s1440.log; }
log "cell model files differ between copies: primitives.v $(diff $V0/primitives.v $V1/primitives.v | grep -c '^[<>]') lines, sky130_fd_sc_hd.v $(diff $V0/sky130_fd_sc_hd.v $V1/sky130_fd_sc_hd.v | grep -c '^[<>]') lines"
if iverilog -g2012 -DFUNCTIONAL -DUNIT_DELAY=#1 -s mnist_cnn_top -s vcd_ctrl -o $OUT/compile_check.vvp $V1/primitives.v $V1/sky130_fd_sc_hd.v $TB/sram_quiet.v $NL $OUT/vcd_ctrl.v > $OUT/compile_check.log 2>&1; then V=$V1; MOD="flow PDK 0fe599b2"; else V=$V0; MOD="Phase 1 PDK_ROOT copy (0fe599b2 models failed to compile: compile_check.log)"; fi
rm -f $OUT/compile_check.vvp; log "cell models: $MOD ($V)"
run() {
  local n=$1 ws=$2 wl=$3; mkdir -p $OUT/$n
  ( cd $TB && PYTHONPATH=$OUT:$TB IMG=0 CLK_NS=19 RESULT=$OUT/$n/result.csv COCOTB_RESULTS_FILE=$OUT/$n/results.xml timeout 7200 make -f Makefile.gls MODULE=test_power TESTCASE= \
    VERILOG_SOURCES="$V/primitives.v $V/sky130_fd_sc_hd.v $TB/sram_quiet.v $NL $OUT/vcd_ctrl.v" SIM_BUILD=$OUT/$n/sim_build \
    COMPILE_ARGS="-DFUNCTIONAL -DUNIT_DELAY=#1 -s vcd_ctrl" PLUSARGS="+WS=$ws +WL=$wl +VCD=$OUT/$n/w.vcd" ) > $OUT/$n/sim.log 2>&1
  echo $? > $OUT/$n/rc
}
k=0; for w in $WINS; do IFS=: read n ws wl <<< "$w"; log "sim $n start (+$ws for $wl clocks)"; run $n $ws $wl & k=$((k + 1)); if [ $k = 3 ]; then wait; k=0; fi; sleep 20; done; wait
log "all sims ended"
for w in $WINS; do IFS=: read n ws wl <<< "$w"; D=$OUT/$n
  log "$n: sim rc $(cat $D/rc 2>/dev/null), result $(cat $D/result.csv 2>/dev/null), $(grep -h 'start to done' $D/sim.log | sed 's/.*: //')"
  [ -s $D/w.vcd ] || { log "$n: NO VCD"; continue; }
  python3 - $D/w.vcd $D/w0.vcd $wl <<'PY' | tee -a $OUT/s1440.log
import sys
src, dst, wl = sys.argv[1], sys.argv[2], int(sys.argv[3]); t0 = None; last = 0; hdr = True; nb = 0
with open(src, errors='replace') as f, open(dst, 'w') as g:
    for l in f:
        nb += len(l)
        if hdr:
            if l.startswith('$enddefinitions'): hdr = False
            g.write(l); continue
        if l.startswith('#'):
            t = int(l[1:]); t0 = t if t0 is None else t0; last = t - t0; g.write('#%d\n' % last); continue
        g.write(l)
print('   vcd %.0f MB, span %d ps, want %d' % (nb / 1e6, last, wl * 19000))
PY
  sed -e "s#$S38/w.vcd#$D/w0.vcd#" $S38/pw.tcl > $D/pw.tcl
  ( cd $HOME/mnist_cnn_asic && timeout 3600 openroad -no_init -no_splash -exit $D/pw.tcl ) > $D/pw.log 2>&1
  log "$n: power rc $? done $(grep -c 'TCL DONE' $D/pw.log); $(grep -h 'Annotated' $D/pw.log); period warnings $(grep -c STA-1452 $D/pw.log)"
done
python3 - $OUT "$WINS" <<'PY' | tee -a $OUT/s1440.log
import sys
out, wins = sys.argv[1], sys.argv[2].split()
cyc = {'load': 2144, 'conv1': 95992, 'pool1': 5414 + 1606, 'conv2': 217316, 'fc1': 21374 + 470 + 11}
note = {'pool1': 'pool1 + pool2', 'fc1': 'fc1 + fc2 + argmax'}
def grab(p):
    try:
        t = open(p).read(); s = t[t.index('BEGIN_VCD'):t.index('END_VCD')]
    except (OSError, ValueError):
        return None
    d = {}
    for l in s.split('\n'):
        w = l.split()
        if len(w) >= 5 and w[0] in ('Sequential', 'Combinational', 'Clock', 'Macro', 'Total'): d[w[0]] = [float(x) * 1e3 for x in w[1:5]]
    return d if 'Total' in d else None
rows, E, C, bad = [], 0.0, 0, []
print('phase (clocks)                 | total mW | macro | sequential | clock | combinational | switching | energy uJ')
for w in wins:
    n = w.split(':')[0]; d = grab('%s/%s/pw.log' % (out, n))
    if d is None: bad.append(n); print('%-30s | MISSING' % n); continue
    e = d['Total'][3] * 1e-3 * cyc[n] * 19e-9 * 1e6; E += e; C += cyc[n]
    print('%-30s | %8.3f | %6.3f | %10.3f | %5.3f | %13.3f | %9.3f | %8.3f' % ('%s (%d)' % (note.get(n, n), cyc[n]), d['Total'][3], d['Macro'][3], d['Sequential'][3], d['Clock'][3], d['Combinational'][3], d['Total'][1], e))
if bad: print('INCOMPLETE: no power for', bad)
else:
    print('compute start to done: %d clocks = %.3f ms at 19 ns; energy %.2f uJ per inference; average %.2f mW' % (C, C * 19e-6, E, E / (C * 19e-9) * 1e-3))
PY
log "S1440 DONE"
