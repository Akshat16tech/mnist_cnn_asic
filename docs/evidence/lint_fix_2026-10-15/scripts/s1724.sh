set -u
# Step 1724: lint fix proven on a scratch clone, master untouched.
# Control run: unedited clone must synthesize to the signed-off netlist (SHA16 ee2ad79bea12a5c8) with 443 lint warnings.
# Fix run: remove `timescale 1ns/1ps from the 12 synthesizable RTL files (sram_models kept) and wrap the rq_prod_r
# declaration in fsm_controller.v in a verilator lint_off/lint_on UNUSEDSIGNAL pair with its reason.
# Pass = fix netlist SHA16 equal to ee2ad79bea12a5c8, lint warnings 0, check_synth.py RESULT PASS.
G=$HOME/mnist_cnn_asic; S=$HOME/scratch/s1724; REF=ee2ad79bea12a5c8
IMG=ghcr.io/efabless/openlane2@sha256:37c3bd4ea0534a276cb2deb88d601044857bad2807b9bc5b36efe9d02c62624e
PR=$HOME/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af
OK=1
[ "$(git -C "$G" rev-parse --short HEAD)" = 246fc72 ] || { echo "STOP: HEAD is not 246fc72"; OK=0; }
[ "$(git -C "$G" status --porcelain | grep -v -c '^?? docs/figures/$')" = 0 ] || { echo "STOP: master not clean"; OK=0; }
[ -e "$S" ] && { echo "STOP: $S exists"; OK=0; }
[ -d "$PR/sky130A/libs.ref/sky130_fd_sc_hd" ] || { echo "STOP: PDK not at $PR"; OK=0; }
command -v docker > /dev/null || { echo "STOP: docker not found"; OK=0; }
run_synth() {
  docker run --rm -u "$(id -u):$(id -g)" -v "$HOME:$HOME" -w "$S/clone" "$IMG" \
    openlane --manual-pdk --pdk-root "$PR" --pdk sky130A --run-tag "$1" --to Yosys.Synthesis \
    -c "VERILOG_DEFINES=WEIGHT_HEX_PATH=\"$S/clone/weights/hex/weights_all.hex\",BIAS_HEX_DIR=\"$S/clone/weights/hex\"" \
    pnr/openlane/config.json > "$S/$1.log" 2>&1
  echo "RUN $1 rc $?"
}
report() {
  R=$S/clone/pnr/openlane/runs/$1; N=$(ls "$R"/*-yosys-synthesis/mnist_cnn_top.nl.v 2>/dev/null | head -1); L=$(ls "$R"/*-verilator-lint/verilator-lint.log 2>/dev/null | head -1)
  if [ -n "$N" ]; then NS=$(sha256sum "$N" | cut -c1-16); else NS=NONE; fi
  if [ -n "$L" ]; then NW=$(grep -c '%Warning-' "$L"); else NW=NONE; fi
  echo "$1 NETLIST_SHA16 $NS LINES $( [ -n "$N" ] && wc -l < "$N" ) SRC_ATTR_LINES $( [ -n "$N" ] && grep -c 'src =' "$N" ) LINT_WARNINGS $NW"
  [ -n "$L" ] && grep -oE '%Warning-[A-Z0-9_]+' "$L" | sort | uniq -c
}
if [ "$OK" = 1 ]; then
  mkdir -p "$S" && git clone -q "$G" "$S/clone" && echo "CLONE $(git -C "$S/clone" rev-parse --short HEAD)"
  echo "== control run (no edit)"; run_synth s1724_base; report s1724_base | tee "$S/base_report.txt"
  BS=$(sha256sum "$S/clone/pnr/openlane/runs/s1724_base/"*-yosys-synthesis/mnist_cnn_top.nl.v 2>/dev/null | cut -c1-16)
  if [ "$BS" = "$REF" ]; then
    echo "CONTROL_OK: unedited RTL reproduces $REF"
    python3 - "$S/clone" <<'EOF_PY' || { echo "STOP: edit failed"; exit 1; }
import sys, subprocess, os
c = sys.argv[1]
files = [f for f in subprocess.run(['git', '-C', c, 'ls-files', 'rtl'], capture_output=True, text=True).stdout.split() if f.endswith('.v') and not f.startswith('rtl/sram_models/')]
n = 0
for f in files:
    p = os.path.join(c, f); L = open(p).read().split('\n')
    hit = [i for i, l in enumerate(L) if l.strip() == '`timescale 1ns/1ps']
    if len(hit) > 1: sys.exit('STOP: %s has %d timescale lines' % (f, len(hit)))
    if hit:
        del L[hit[0]]; open(p, 'w').write('\n'.join(L)); n += 1; print('TIMESCALE_REMOVED', f)
if not n == 12: sys.exit('STOP: removed %d timescale lines, expected 12' % n)
p = os.path.join(c, 'rtl/control/fsm_controller.v'); s = open(p).read()
old = 'reg signed [54:0] rq_prod_r;\n'
if not s.count(old) == 1: sys.exit('STOP: rq_prod_r declaration found %d times' % s.count(old))
new = ('// rq_prod_r[22:0] are never read: requantization keeps rq_prod_r[54:23], a shift right by 23.\n'
       '// Synthesis removes the unused bits; the waiver only silences the lint report.\n'
       '/* verilator lint_off UNUSEDSIGNAL */\n' + old + '/* verilator lint_on UNUSEDSIGNAL */\n')
open(p, 'w').write(s.replace(old, new)); print('WAIVER_ADDED rtl/control/fsm_controller.v')
EOF_PY
    git -C "$S/clone" diff --stat | tail -3; git -C "$S/clone" diff > "$S/lint_fix.patch"; echo "PATCH $S/lint_fix.patch sha16 $(sha256sum "$S/lint_fix.patch" | cut -c1-16) lines $(wc -l < "$S/lint_fix.patch")"
    echo "== fix run"; run_synth s1724_fix; report s1724_fix | tee "$S/fix_report.txt"
    FS=$(sha256sum "$S/clone/pnr/openlane/runs/s1724_fix/"*-yosys-synthesis/mnist_cnn_top.nl.v 2>/dev/null | cut -c1-16)
    FW=$(grep -c '%Warning-' "$S/clone/pnr/openlane/runs/s1724_fix/"*-verilator-lint/verilator-lint.log 2>/dev/null)
    ( cd "$S/clone" && python3 scripts/ci/check_synth.py pnr/openlane/runs/s1724_fix ) > "$S/check_synth.txt" 2>&1; tail -4 "$S/check_synth.txt"
    if [ "$FS" = "$REF" ] && [ "$FW" = 0 ] && grep -q "RESULT PASS" "$S/check_synth.txt"; then echo "ALL_PASS: netlist identical to signoff, lint 0, check_synth PASS"; else echo "NOT_PASS: netlist $FS lint $FW (master untouched)"; fi
  else echo "STOP: control netlist $BS is not $REF; the command does not reproduce signoff synthesis, no edit made"; fi
else echo "STOP: nothing done"; fi
