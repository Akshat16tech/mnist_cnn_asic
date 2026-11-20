#!/usr/bin/env bash
# One-command reproduction of the signed-off 19 ns database (p63_19ns_eco) from a fresh clone of this repo.
# Usage: bash scripts/reproduce_19ns.sh WORKDIR   (WORKDIR must not exist; takes hours, so start it with setsid nohup)
# Stages: clone HEAD; record tools; full flow at 19 ns; post-route ECO (217 swaps, 93 address-pin buffers,
# clk1 buffer, net split: scripts/eco/eco_19ns); signoff from the ECO state; hybrid Magic DRC; 11 STA runs (9 corners
# with the SS/FF SRAM estimate libraries, 2 TT controls); comparison with the committed p63_19ns_eco evidence.
# Environment: PDK_ROOT (open_pdks 0fe599b2 under volare) or REPRO_PDK_DIR (the sky130A folder); REPRO_PYFIX (a folder
# holding antlr4-python3-runtime 4.13.2; default: pip install --target into WORKDIR). Magic 8.3.489 is enforced by
# scripts/magic_pin.sh through scripts/run_flow.sh. repro.log ends with a line REPRO RESULT PASS, REVIEW or FAIL
# (PASS: every check below holds; REVIEW: checks hold but a non-timing metric differs by more than 1 % or is missing).
set -u
SRC=$(cd "$(dirname "$0")/.." && pwd)
W=${1:?usage: scripts/reproduce_19ns.sh WORKDIR}
[ -e "$W" ] && { echo "error: $W exists" >&2; exit 1; }
mkdir -p "$W" && W=$(cd "$W" && pwd) || exit 1
echo $$ > "$W/sid"; LOG=$W/repro.log
log() { echo "$(date '+%F %T') $*" | tee -a "$LOG"; }
fail() { log "FAIL: $*"; log "REPRO RESULT FAIL"; exit 1; }
P=19; TAG=r19; ETAG=r19_eco; CL=$W/mnist_cnn_asic; EV=docs/evidence/eco_19ns_2026-10-08
PDKD=${REPRO_PDK_DIR:-${PDK_ROOT:-$HOME/OpenLane/pdks}/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A}
ECO_LIB=$PDKD/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__tt_025C_1v80.lib
[ -s "$ECO_LIB" ] || fail "missing $ECO_LIB (set PDK_ROOT or REPRO_PDK_DIR)"
d=$W; if [ -d "$d" ]; then F=$(df -BG --output=avail "$d" | tail -n 1 | tr -dc 0-9); [ "$F" -ge 20 ] || fail "$F GB free on $d (need 20)"; fi
log "START clone of $SRC at $(git -C "$SRC" rev-parse --short HEAD) into $CL"
git clone -q --no-hardlinks "$SRC" "$CL" || fail "git clone"
H=$(git -C "$CL" rev-parse HEAD); [ "$H" = "$(git -C "$SRC" rev-parse HEAD)" ] || fail "clone HEAD differs from the source HEAD"
[ -z "$(git -C "$SRC" status --porcelain)" ] || log "NOTE: the source tree has uncommitted changes; the clone holds HEAD only"
if [ -n "${REPRO_PYFIX:-}" ]; then PF=$REPRO_PYFIX; else PF=$W/pyfix
  python3 -m pip install -q --target "$PF" antlr4-python3-runtime==4.13.2 > "$W/pip.log" 2>&1 || fail "pip install antlr4-python3-runtime 4.13.2 (pip.log)"; fi
V=$(PYTHONPATH=$PF python3 -c "import importlib.metadata as m; print(m.version('antlr4-python3-runtime'))" 2>/dev/null)
[ "$V" = 4.13.2 ] || fail "antlr4 from $PF is '$V', want 4.13.2"
YV='Yosys 0.46 (git sha1 e97731b9'; printf 'pass\n' > "$W/yosys_probe.py"
yosys -y "$W/yosys_probe.py" > "$W/yosys_probe.out" 2>&1 || fail "yosys -y probe failed (yosys_probe.out)"
grep -q -F "$YV" "$W/yosys_probe.out" || fail "yosys -y does not report $YV; install scripts/tools/yosys_docker_wrapper.sh as yosys (yosys_probe.out)"
h16() { sha256sum "$1" 2>/dev/null | cut -c1-16; }
{ echo "clone $CL HEAD $H"
  for t in openroad yosys klayout netgen python3; do p=$(command -v $t); echo "$t ${p:-missing} $(h16 "${p:-/nonexistent}")"; done
  echo "openroad version: $(openroad -version 2>&1 | head -n 1)"; echo "yosys -V (native route): $(yosys -V 2>&1 | head -n 1)"
  echo "yosys -y (synthesis route): $(grep -m1 -o 'Yosys [0-9.]* (git sha1 [0-9a-f]*' "$W/yosys_probe.out")"
  python3 -c "import importlib.metadata as m; print('openlane', m.version('openlane'))" 2>&1 | tail -n 1
  echo "antlr4 $V from $PF"; echo "PDK_ROOT ${PDK_ROOT:-unset}; PDK dir $PDKD"
  for d in libs.ref/sky130_fd_sc_hd/lib libs.ref/sky130_sram_macros libs.tech/openlane; do
    echo "PDK tree $d $(cd "$PDKD/$d" 2>/dev/null && find . -type f | LC_ALL=C sort | xargs -r sha256sum | sha256sum | cut -c1-16)"; done
} > "$W/deps.txt" 2>&1; log "tools recorded in deps.txt ($(wc -l < "$W/deps.txt") lines)"
fl() { ( cd "$CL" && set -a && . pnr/openlane/rc_calibration.env && set +a && export PYTHONPATH=$PF${PYTHONPATH:+:$PYTHONPATH} && \
  exec nice -n 10 timeout 14400 bash scripts/run_flow.sh "$@" -c CLOCK_PERIOD=$P -c PNR_SDC_FILE=$CL/syn/constraints_pnr.sdc -c SIGNOFF_SDC_FILE=$CL/syn/constraints.sdc ) < /dev/null; }
log "START full flow $TAG"; fl $TAG > "$W/flow_full.out" 2>&1; rc=$?
RUN=$CL/pnr/openlane/runs/$TAG; grep -h 'magic pin' "$W/flow_full.out" | head -n 1 | tee -a "$LOG"
[ $rc = 0 ] && [ -s "$RUN/final/metrics.json" ] || fail "full flow rc $rc (flow_full.out)"
SL=$(ls "$RUN"/*-yosys-synthesis/yosys-synthesis.log 2>/dev/null | head -n 1)
[ -n "$SL" ] && grep -q -F "$YV" "$SL" || fail "synthesis log does not show $YV (${SL:-no synthesis log})"
log "synthesis ran $(grep -m1 -o 'Yosys [0-9.]* (git sha1 [0-9a-f]*' "$SL")"
log "END full flow"; E=$CL/scripts/eco
log "START ECO (ECO inputs from scripts/eco/eco_19ns)"
( cd "$CL" && ECO_LIB=$ECO_LIB ECO_SWAPS="$(cat "$E/eco_19ns/swaps.txt")" ECO_INSERT=$E/eco_19ns/insert.tcl ECO_FAIL=$E/eco_19ns/list.tsv ECO_NADDR=93 ECO_LOOPS=4 \
  bash "$E/post_route_insert.sh" "$RUN" "$W/eco" ) > "$W/eco.out" 2>&1 < /dev/null; erc=$?
grep -E '^(ECO:|input|state:|ECO did not)' "$W/eco.out" | grep -v '^ECO: swap ' | tee -a "$LOG"
NS=$(grep -c '^ECO: swap ' "$W/eco.out"); log "swap lines $NS (p63: 217)"
[ $erc = 0 ] && [ -s "$W/eco/state_eco.json" ] && [ "$NS" = 217 ] || fail "ECO rc $erc, swap lines $NS (eco.out)"
log "START signoff $ETAG from the ECO state"; fl $ETAG --from Odb.RemoveRoutingObstructions -i "$W/eco/state_eco.json" > "$W/flow.out" 2>&1; src=$?
RD=$CL/pnr/openlane/runs/$ETAG; [ $src = 0 ] && [ -s "$RD/final/metrics.json" ] || fail "signoff rc $src (flow.out)"
CK=$(grep -h -E '^create_clock' "$RD"/final/sdc/*.sdc | head -n 1); log "final SDC clock: $CK"
case "$CK" in *"-period $P "*|*"-period $P.0"*) ;; *) fail "final SDC period is not $P";; esac
log "START hybrid Magic DRC"; ( cd "$CL" && bash scripts/magic_drc_hybrid.sh "$RD" "$W/mdrc" ) > "$W/mdrc.out" 2>&1 < /dev/null; mrc=$?
log "hybrid Magic DRC: $(grep -E '^(control|result|INVALID)' "$W/mdrc.out" | tr '\n' ' ')"
[ "$mrc" = 0 ] || fail "hybrid Magic DRC rc $mrc: nonzero or missing count (mdrc.out)"
CPD=docs/evidence/clock_period_eco2_2026-09-30; LIBD=$CL/docs/evidence/sram_corner_est_sta_2026-10-06/lib; B=sky130_sram_1kbyte_1rw1r_8x1024_8
CORNERS="min_ss_100C_1v60 nom_ss_100C_1v60 max_ss_100C_1v60 min_tt_025C_1v80 nom_tt_025C_1v80 max_tt_025C_1v80 min_ff_n40C_1v95 nom_ff_n40C_1v95 max_ff_n40C_1v95"
RUNS=""; for c in $CORNERS; do case $c in *ss_*) RUNS="$RUNS $c:$c:SS";; *ff_*) RUNS="$RUNS $c:$c:FF";; *) RUNS="$RUNS $c:$c:TT";; esac; done
RUNS="$RUNS ctl_max_ss_TT:max_ss_100C_1v60:TT ctl_max_ff_TT:max_ff_n40C_1v95:TT"
mkdir -p "$W/tcl" "$W/log"; log "START 11 STA runs"
for r in $RUNS; do n=${r%%:*}; x=${r#*:}; c=${x%%:*}; t=${x#*:}
  case $t in SS) L=$LIBD/${B}_SS_1p6V_100C_EST.lib;; FF) L=$LIBD/${B}_FF_1p95V_n40C_EST.lib;; *) L="";; esac
  grep -E '^(read_liberty|read_db|read_spef)( |$)' "$CL/$CPD/$c.tcl" | awk -v L="$L" -v B="$B" '{ if (length(L) > 0 && index($0, "sky130_sram_macros/lib/" B "_TT_1p8V_25C.lib")) print "read_liberty {" L "}"; else print }' \
    | sed -E "s#[^ {]*so_ef854d9_eco2/final/#$RD/final/#" > "$W/tcl/$n.tcl"
  printf 'read_sdc {%s}\nset_propagated_clock [all_clocks]\nsource %s\nexit\n' "$CL/syn/constraints.sdc" "$CL/scripts/sta/body_19ns.tcl" >> "$W/tcl/$n.tcl"
  [ "$(grep -c "$RD/final/" "$W/tcl/$n.tcl")" = 2 ] || log "  WARNING $n: db/spef not both from $ETAG"
  ( cd "$CL" && timeout 1800 openroad -no_init -no_splash "$W/tcl/$n.tcl" > "$W/log/$n.log" 2>&1 < /dev/null )
done
log "STA done: $(grep -l '^RESULT setup_all' "$W"/log/*.log | wc -l) of 11 logs have results"
ST=$(ls -d "$RD"/[0-9]*-openroad-stapostpnr 2>/dev/null | LC_ALL=C sort -t- -k1,1n | tail -n 1)
find "${ST:-/nonexistent}" -type f \( -name '*max_slew*' -o -name '*checks*' \) 2>/dev/null | LC_ALL=C sort > "$W/slew_files.txt"
python3 "$CL/scripts/eco/summary_19ns.py" $P "$W" "$RD/final/metrics.json" "$RUNS" "$RD/final/nl/mnist_cnn_top.nl.v" "$W/slew_files.txt" > "$W/summary.txt" 2>&1
if [ -s "$CL/$EV/summary_p63_19.txt" ]; then diff "$CL/$EV/summary_p63_19.txt" "$W/summary.txt" > "$W/summary_diff.txt"
  log "summary.txt lines differing from p63: $(grep -c '^[<>]' "$W/summary_diff.txt")"; else log "NOTE: $EV/summary_p63_19.txt missing; summary not compared"; fi
log "END stages; comparing with p63 (outputs in $W)"
python3 - "$CL/$EV/metrics_p63_19ns_eco.json" "$RD/final/metrics.json" "$W/summary.txt" "$W/log" "$CL/$EV/sta_logs" <<'PY' | tee "$W/compare.txt" | tee -a "$LOG"
import json, re, sys, os, glob
rj, nj, summ, nlog, rlog = sys.argv[1:6]
r = json.load(open(rj)); n = json.load(open(nj))
def f(x):
    try: return float(x)
    except (TypeError, ValueError): return None
bad = []
print('== signoff checks (reference p63 -> reproduction)')
for k in ['klayout__drc_error__count', 'magic__drc_error__count', 'design__lvs_error__count', 'design__xor_difference__count', 'route__drc_errors',
          'antenna__violating__nets', 'design__max_cap_violation__count', 'design__max_fanout_violation__count']:
    if k not in r: print('  %s: not in the reference, skipped' % k); continue
    a, b = f(r.get(k)), f(n.get(k)); ok = b is not None and b == a
    print('  %s: %s -> %s %s' % (k, r.get(k), n.get(k), 'ok' if ok else 'FAIL'))
    if not ok: bad.append(k)
cs = sorted(set(k.split(':', 1)[1] for k in r if k.startswith('timing__setup__ws__corner:')))
print('== flow STA worst slack by corner, ns (reference -> reproduction; gate: reproduction >= 0)')
if len(cs) == 0: bad.append('no corner timing keys in the reference')
for c in cs:
    for kind in ('setup', 'hold'):
        k = 'timing__%s__ws__corner:%s' % (kind, c); a, b = f(r.get(k)), f(n.get(k)); ok = b is not None and b >= 0
        print('  %s %s: %s -> %s (delta %s) %s' % (kind, c, a, b, '%+.4f' % (b - a) if a is not None and b is not None else '-', 'ok' if ok else 'FAIL'))
        if not ok: bad.append(k)
s = open(summ, errors='replace').read()
m = re.search(r'SRAM address pins above 0\.077 ns[^:]*: (\d+) of (\d+) listed; worst (\S+)', s)
ok = bool(m) and m.group(1) == '0' and int(m.group(2)) > 0
print('== SRAM address pins above 0.077 ns: %s %s' % ('%s of %s, worst %s' % m.groups() if m else 'line not found in summary.txt', 'ok' if ok else 'FAIL'))
if not ok: bad.append('address pins')
logs = sorted(glob.glob(nlog + '/*.log')); res = lambda q: [l.strip() for l in open(q, errors='replace') if l.startswith('RESULT ')]
with_res = [p for p in logs if res(p)]; dl = []
for p in logs:
    rp = os.path.join(rlog, os.path.basename(p))
    if os.path.exists(rp):
        a, b = res(rp), res(p)
        dl += ['  %s: %s -> %s' % (os.path.basename(p), x, y) for x, y in zip(a, b) if not x == y]
        if not len(a) == len(b): dl.append('  %s: %d RESULT lines in p63, %d here' % (os.path.basename(p), len(a), len(b)))
    else: dl.append('  %s: no p63 log to compare' % os.path.basename(p))
print('== estimate-library STA: %d logs, %d with RESULT lines; RESULT lines differing from p63: %d' % (len(logs), len(with_res), len(dl)))
for x in dl[:15]: print(x)
if not (len(logs) == 11 and len(with_res) == 11): bad.append('STA logs')
dif, miss = [], []
for k in sorted(r):
    a, b = f(r.get(k)), f(n.get(k))
    if a is None: continue
    if b is None: miss.append(k); continue
    if a == b: continue
    dif.append((abs(b - a) / abs(a) if a else float('inf'), k, a, b))
nn = sum(1 for k in r if f(r.get(k)) is not None)
print('== numeric metrics: %d in the reference, %d differ, %d missing here' % (nn, len(dif), len(miss)))
for rel, k, a, b in sorted(dif, reverse=True)[:20]: print('  %s: %s -> %s (%s)' % (k, a, b, '%.3f %%' % (100 * rel) if rel < float('inf') else 'from 0'))
over = [k for rel, k, a, b in dif if rel > 0.01 and not k.startswith('timing__')]
print('== gates failing: %s' % (bad or 'none'))
print('== metrics over 1 %% (timing keys excluded): %s; missing: %s' % (over or 'none', miss[:10] or 'none'))
print('REPRO RESULT %s' % ('FAIL' if bad else 'REVIEW' if over or miss else 'PASS'))
PY
