set -u
# Step 1725: same lint fix, but no line of any RTL file moves. Step 1724 deleted 12 lines and added 4; the netlist
# changed (120,288 -> 121,765 lines) with flops and SRAMs equal. Hypothesis: Yosys internal names carry source line
# numbers, so moved lines reorder synthesis. Test: replace each timescale line with a one-line comment and put the
# lint waiver on the rq_prod_r line itself. Works in the step 1724 scratch clone; master untouched.
G=$HOME/mnist_cnn_asic; S=$HOME/scratch/s1724; C=$S/clone; REF=ee2ad79bea12a5c8; T=s1725_keep
IMG=ghcr.io/efabless/openlane2@sha256:37c3bd4ea0534a276cb2deb88d601044857bad2807b9bc5b36efe9d02c62624e
PR=$HOME/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af
OK=1
[ "$(git -C "$G" rev-parse --short HEAD)" = 246fc72 ] || { echo "STOP: HEAD is not 246fc72"; OK=0; }
[ "$(git -C "$G" status --porcelain | grep -v -c '^?? docs/figures/$')" = 0 ] || { echo "STOP: master not clean"; OK=0; }
[ -s "$S/lint_fix.patch" ] || { echo "STOP: step 1724 patch missing"; OK=0; }
[ "$(git -C "$C" rev-parse --short HEAD 2>/dev/null)" = 246fc72 ] || { echo "STOP: scratch clone missing or not at 246fc72"; OK=0; }
[ -e "$C/pnr/openlane/runs/$T" ] && { echo "STOP: run $T exists"; OK=0; }
if [ "$OK" = 1 ]; then
  git -C "$C" checkout -q -- rtl && echo "CLONE_RTL_RESET (step 1724 edits kept in $S/lint_fix.patch)"
  python3 - "$C" <<'EOF_PY' || { echo "STOP: edit failed"; exit 1; }
import sys, subprocess, os
c = sys.argv[1]
files = [f for f in subprocess.run(['git', '-C', c, 'ls-files', 'rtl'], capture_output=True, text=True).stdout.split() if f.endswith('.v') and not f.startswith('rtl/sram_models/')]
n = 0
for f in files:
    p = os.path.join(c, f); s = open(p).read(); L = s.split('\n')
    hit = [i for i, l in enumerate(L) if l.strip() == '`timescale 1ns/1ps']
    if len(hit) > 1: sys.exit('STOP: %s has %d timescale lines' % (f, len(hit)))
    if hit:
        L[hit[0]] = '// Time unit: 1ns/1ps, set on the simulator command line.'
        t = '\n'.join(L)
        if not t.count('\n') == s.count('\n'): sys.exit('STOP: line count changed in ' + f)
        open(p, 'w').write(t); n += 1
if not n == 12: sys.exit('STOP: replaced %d timescale lines, expected 12' % n)
print('TIMESCALE_REPLACED_IN_PLACE', n)
p = os.path.join(c, 'rtl/control/fsm_controller.v'); s = open(p).read()
old = 'reg signed [54:0] rq_prod_r;\n'
if not s.count(old) == 1: sys.exit('STOP: rq_prod_r declaration found %d times' % s.count(old))
new = '/* verilator lint_off UNUSEDSIGNAL */ reg signed [54:0] rq_prod_r; /* verilator lint_on UNUSEDSIGNAL */ // [22:0] unread: requantization keeps [54:23]\n'
t = s.replace(old, new)
if not t.count('\n') == s.count('\n'): sys.exit('STOP: line count changed in fsm_controller.v')
open(p, 'w').write(t); print('WAIVER_ON_SAME_LINE rtl/control/fsm_controller.v')
EOF_PY
  git -C "$C" diff --stat | tail -1; git -C "$C" diff > "$S/lint_fix_keep.patch"; echo "PATCH $S/lint_fix_keep.patch sha16 $(sha256sum "$S/lint_fix_keep.patch" | cut -c1-16)"
  docker run --rm -u "$(id -u):$(id -g)" -v "$HOME:$HOME" -w "$C" "$IMG" \
    openlane --manual-pdk --pdk-root "$PR" --pdk sky130A --run-tag "$T" --to Yosys.Synthesis \
    -c "VERILOG_DEFINES=WEIGHT_HEX_PATH=\"$C/weights/hex/weights_all.hex\",BIAS_HEX_DIR=\"$C/weights/hex\"" \
    pnr/openlane/config.json > "$S/$T.log" 2>&1; echo "RUN $T rc $?"
  for t in s1724_base s1724_fix $T; do
    R=$C/pnr/openlane/runs/$t; N=$(ls "$R"/*-yosys-synthesis/mnist_cnn_top.nl.v 2>/dev/null | head -1)
    W=$(grep -c '%Warning-' "$R"/*-verilator-lint/verilator-lint.log 2>/dev/null)
    CELLS=$(grep -rhE "Number of cells" "$R"/*-yosys-synthesis/reports/ 2>/dev/null | tail -1 | grep -oE "[0-9]+" | tail -1)
    echo "$t NETLIST_SHA16 $( [ -n "$N" ] && sha256sum "$N" | cut -c1-16 ) LINES $( [ -n "$N" ] && wc -l < "$N" ) CELLS ${CELLS:-NA} LINT $W"
  done
  KS=$(sha256sum "$C/pnr/openlane/runs/$T/"*-yosys-synthesis/mnist_cnn_top.nl.v 2>/dev/null | cut -c1-16)
  KW=$(grep -c '%Warning-' "$C/pnr/openlane/runs/$T/"*-verilator-lint/verilator-lint.log 2>/dev/null)
  ( cd "$C" && python3 scripts/ci/check_synth.py "pnr/openlane/runs/$T" ) > "$S/check_synth_keep.txt" 2>&1; tail -2 "$S/check_synth_keep.txt"
  if [ "$KS" = "$REF" ] && [ "$KW" = 0 ] && grep -q "RESULT PASS" "$S/check_synth_keep.txt"; then echo "ALL_PASS: netlist identical to signoff, lint 0, check_synth PASS"; else echo "NOT_PASS: netlist $KS lint $KW (master untouched)"; fi
else echo "STOP: nothing done"; fi
