set -u
R=$HOME/mnist_cnn_asic; S=$HOME/scratch/repro_b455bb5; CL=$S/mnist_cnn_asic; CH=$S/chain; G=$HOME/scratch/p4_trial_4p2/guard; TAG=repro1; TIMEBIN=${TIMEBIN:-/usr/bin/time}
echo "################ guards"
[ "$(git -C $R rev-parse --short HEAD)" = b455bb5 ] && [ "$(git -C $R rev-parse --short origin/master)" = b455bb5 ] && [ -z "$(git -C $R status --porcelain)" ] || { echo "ABORT: working repo not at clean b455bb5 = origin"; exit 1; }
[ -e $S ] && { echo "ABORT: $S exists"; exit 1; }
[ -e $G/pgid_$TAG ] && { echo "ABORT: $G/pgid_$TAG exists"; exit 1; }
for f in $G/run_guarded.sh $G/watch_flow.sh $G/watch.sh $HOME/tools/magic-8.3.489/bin/magic $HOME/scratch/p4_trial_4p2/pyfix/antlr4/__init__.py $TIMEBIN $R/pnr/openlane/runs/p4trial_r2/resolved.json; do [ -e $f ] || { echo "ABORT: missing $f"; exit 1; }; done
FD=$(df -BG /mnt/d | awk 'NR==2{gsub("G","",$4); print $4}'); FH=$(df -BG $HOME | awk 'NR==2{gsub("G","",$4); print $4}')
[ "$FD" -ge 20 ] && [ "$FH" -ge 30 ] || { echo "ABORT: free space D: ${FD} GB, home ${FH} GB"; exit 1; }
NP=$(ps -eo comm= | grep -cE '^(openlane|openroad|klayout|magic|netgen|yosys)$'); [ "$NP" = 0 ] || { echo "ABORT: $NP tool processes running"; exit 1; }
echo "  guards ok: b455bb5 clean, D: ${FD} GB, home ${FH} GB, no tool processes"
echo "################ fresh clone"
mkdir -p $S $CH
git clone -q $R $CL && git -C $CL checkout -q b455bb5 || { echo "ABORT: clone failed"; exit 1; }
echo "  clone HEAD $(git -C $CL rev-parse --short HEAD), tracked files $(git -C $CL ls-files | wc -l), status lines $(git -C $CL status --porcelain | wc -l)"
echo "  ignored files the working repo holds under rtl/ syn/ weights/ pnr/openlane/ (runs excluded): $(git -C $R status --porcelain --ignored rtl syn weights pnr/openlane 2>/dev/null | grep '^!!' | grep -v 'pnr/openlane/runs' | wc -l)"
git -C $R status --porcelain --ignored rtl syn weights pnr/openlane 2>/dev/null | grep '^!!' | grep -v 'pnr/openlane/runs' | head -10 | sed 's/^/    /'
: > $CH/outside_inputs.txt
if git -C $CL ls-files --error-unmatch weights/hex/weights_all.hex > /dev/null 2>&1; then echo "  weights/hex tracked in git"
else mkdir -p $CL/weights; cp -r $R/weights/hex $CL/weights/ || { echo "ABORT: weights copy failed"; exit 1; }
  echo "weights/hex copied from the working repo (not tracked): $(find $CL/weights/hex -type f | wc -l) files, tree sha256 $(cd $CL/weights/hex && find . -type f | LC_ALL=C sort | xargs -r sha256sum | sha256sum | cut -c1-16)" | tee -a $CH/outside_inputs.txt | sed 's/^/  /'; fi
cat > $CH/chain.sh <<'CHAINEOF'
# Reproduction run of p4trial_r2 from a fresh clone of b455bb5 (written by Step 1218). Runs unattended under run_guarded.
set -u
S=$HOME/scratch/repro_b455bb5; CL=$S/mnist_cnn_asic; CH=$S/chain; TAG=repro1; RD=$CL/pnr/openlane/runs/$TAG
ORIG=$HOME/mnist_cnn_asic; A=$ORIG/pnr/openlane/runs/p4trial_r2; E=docs/evidence/floorplan_trial_flipped_srams_2026-10-06
PF=$HOME/scratch/p4_trial_4p2/pyfix; MP=$HOME/tools/magic-8.3.489; PDK=$HOME/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A
TIMEBIN=${TIMEBIN:-/usr/bin/time}
log() { echo "$(date +%T) $*" | tee -a $CH/chain.log; }
rec() { echo "$1|$2|$3" >> $CH/status.txt; log "STATUS $1 $2 $3"; }
h16() { sha256sum "$1" 2>/dev/null | cut -c1-16; }
: > $CH/status.txt; log "chain start"
echo "################ STAGE 0: dependencies outside the repo"
{
echo "repo clone $CL HEAD $(git -C $CL rev-parse HEAD)"
echo "magic pin wrapper $MP/bin/magic $(h16 $MP/bin/magic) version $($MP/bin/magic --version 2>&1 | head -1)"
find $MP -type f \( -name magicexec -o -name magicdnull -o -name 'tclmagic*' \) | LC_ALL=C sort | while read f; do echo "  magic file $f $(h16 $f)"; done
for t in openroad yosys klayout netgen python3; do p=$(command -v $t); echo "$t $p $(h16 "$p")"; done
echo "openroad version: $(openroad -version 2>&1 | head -1)"
echo "yosys version: $(yosys -V 2>&1 | head -1)"
echo "klayout version: $(klayout -v 2>&1 | head -1)"
python3 -c "import openlane, importlib.metadata as m; print('openlane', m.version('openlane'), openlane.__file__)" 2>&1 | tail -1
PYTHONPATH=$PF python3 -c "import antlr4, importlib.metadata as m; print('pyfix antlr4', m.version('antlr4-python3-runtime'), antlr4.__file__)" 2>&1 | tail -1
echo "rc_calibration.env clone $(h16 $CL/pnr/openlane/rc_calibration.env) original $(h16 $ORIG/pnr/openlane/rc_calibration.env)"
echo "PDK_ROOT ${PDK_ROOT:-unset}; PDK $PDK"
for d in libs.ref/sky130_fd_sc_hd/lib libs.ref/sky130_fd_sc_hd/lef libs.ref/sky130_fd_sc_hd/techlef libs.ref/sky130_sram_macros libs.tech/openlane; do
  echo "  PDK tree $d: $(cd $PDK/$d 2>/dev/null && find . -type f | wc -l) files, tree sha256 $(cd $PDK/$d 2>/dev/null && find . -type f | LC_ALL=C sort | xargs -r sha256sum | sha256sum | cut -c1-16)"; done
[ -s $CH/outside_inputs.txt ] && sed 's/^/outside input: /' $CH/outside_inputs.txt
} > $CH/deps.txt 2>&1
cat $CH/deps.txt | tee -a $CH/chain.log
grep -q 'version 8.3.489' $CH/deps.txt && rec 0.deps ok "$(wc -l < $CH/deps.txt) lines" || rec 0.deps fail "magic pin version not 8.3.489"
echo "################ STAGE 1: flow run $TAG (same environment as p4trial_r2: rc_calibration.env, pyfix PYTHONPATH, nice 10)"
cd $CL || exit 1
s=$(date +%s)
( set -a; . pnr/openlane/rc_calibration.env; set +a; export PYTHONPATH=$PF${PYTHONPATH:+:$PYTHONPATH}; exec setsid nice -n 10 timeout 14400 $TIMEBIN -v -o $CH/time_$TAG.txt bash scripts/run_flow.sh $TAG ) > $CH/flow.out 2>&1 < /dev/null &
FPID=$!; log "flow pid/pgid $FPID"
n=0; until [ -s $RD/resolved.json ] || [ $n -ge 600 ]; do kill -0 $FPID 2>/dev/null || break; sleep 2; n=$((n + 2)); done
python3 - $RD/resolved.json $A/resolved.json "$CL" "$ORIG" > $CH/resolved_diff.txt 2>&1 <<'PYEOF'
import sys, json
nf, of, cl, orig = sys.argv[1:5]
a = json.load(open(nf)); b = json.load(open(of))
na = lambda v: json.dumps(v, sort_keys=True).replace(cl, orig).replace('repro1', 'RUNTAG')
nb = lambda v: json.dumps(v, sort_keys=True).replace('p4trial_r2', 'RUNTAG').replace('config_p4trial.json', 'config.json')
keys = sorted(set(a) | set(b)); diff = [k for k in keys if not na(a.get(k)) == nb(b.get(k))]
print('resolved keys examined %d, differing %d' % (len(keys), len(diff)))
for k in diff[:20]: print('  %s: new %s | trial %s' % (k, na(a.get(k))[:120], nb(b.get(k))[:120]))
sys.exit(1 if diff else 0)
PYEOF
RRC=$?; cat $CH/resolved_diff.txt | tee -a $CH/chain.log
if [ $RRC = 0 ]; then rec 1.resolved ok "$(head -1 $CH/resolved_diff.txt)"; wait $FPID; FRC=$?
else rec 1.resolved fail "$(head -1 $CH/resolved_diff.txt); flow stopped"; kill -TERM -- -$FPID 2>/dev/null; sleep 10; kill -KILL -- -$FPID 2>/dev/null; wait $FPID 2>/dev/null; FRC=99; fi
log "flow rc $FRC, $(( ($(date +%s) - s) / 60 )) min, steps $(ls -d $RD/[0-9]*-* 2>/dev/null | wc -l), final/metrics.json $( [ -f $RD/final/metrics.json ] && echo present || echo absent)"
grep -h 'magic pin' $CH/flow.out | head -1 | sed 's/^/  /' | tee -a $CH/chain.log
[ $FRC = 0 ] && rec 1.flow ok "rc 0" || rec 1.flow fail "rc $FRC; $(grep -iE 'error' $CH/flow.out | tail -2 | tr '|' '/' | paste -sd' ' | cut -c1-150)"
echo "################ STAGE 2: step-56 metrics against p4trial_r2"
NS=$(ls -d $RD/[0-9]*-openroad-stapostpnr 2>/dev/null | LC_ALL=C sort -t- -k1,1n | tail -1); TS=$(ls -d $A/[0-9]*-openroad-stapostpnr | LC_ALL=C sort -t- -k1,1n | tail -1)
python3 - "$NS/state_out.json" "$TS/state_out.json" > $CH/step56.txt 2>&1 <<'PYEOF'
import sys, json, os
def m(p):
    s = json.load(open(p)); return s.get('metrics', s)
a = m(sys.argv[1]); b = m(sys.argv[2])
print('new %s | trial %s' % (os.path.basename(os.path.dirname(sys.argv[1])), os.path.basename(os.path.dirname(sys.argv[2]))))
keys = sorted(set(a) | set(b)); diff = []
for k in keys:
    x, y = a.get(k), b.get(k)
    if isinstance(x, (int, float)) and isinstance(y, (int, float)):
        if abs(x - y) > 1e-9 * max(1.0, abs(y)): diff.append(k)
    elif not x == y: diff.append(k)
print('STEP56 metrics examined %d, differing %d' % (len(keys), len(diff)))
for k in diff[:15]: print('  %s: new %s | trial %s' % (k, a.get(k), b.get(k)))
k = 'timing__setup__ws__corner:max_ss_100C_1v60'
print('SETUP56 new %s trial %s' % (a.get(k), b.get(k)))
PYEOF
cat $CH/step56.txt | tee -a $CH/chain.log
grep -q '^STEP56' $CH/step56.txt && rec 2.step56 ok "$(grep '^STEP56' $CH/step56.txt)" || rec 2.step56 fail "no step-56 state in the new run"
echo "################ STAGE 3: the trial's own measurement script on the new database"
mkdir -p $CH/m
for f in io.tcl slew.tcl; do log "  $f: evidence $(h16 $CL/$E/compare/$f) scratch $(h16 $HOME/scratch/p4_trial_4p2/chain/cmp/$f)"; done
sed -e "s#$ORIG/pnr/openlane/runs/p4trial_r2#$RD#g" -e "s#$HOME/scratch/p4_trial_4p2/chain/cmp/#$E/compare/#g" $CL/$E/compare/trial_max_ss.tcl > $CH/m/new_max_ss.tcl
MISS=0; for f in $(grep -oE '(read_db|read_spef|source) \{?[^ }]+' $CH/m/new_max_ss.tcl | awk '{print $2}' | tr -d '{'); do [ -f "$f" ] || { log "  missing input $f"; MISS=1; }; done
if [ $MISS = 0 ]; then
  timeout 1800 openroad -no_init -no_splash $CH/m/new_max_ss.tcl > $CH/m/new_max_ss.log 2>&1 < /dev/null; log "  openroad rc $? errors $(grep -c ERROR $CH/m/new_max_ss.log)"
  python3 - $CH/m/new_max_ss.log $CL/$E/compare/trial_max_ss.log $CL/$E/compare/score.json > $CH/m/compare.txt 2>&1 <<'PYEOF'
import sys, re, json, statistics
nl, tl, sj = sys.argv[1:4]
TAGS = ('MDBU', 'MINST', 'MNET', 'MSLK', 'MALL', 'MSRAM', 'MSLEWCOUNT')
def rows(f):
    out = []
    for l in open(f, errors='replace'):
        l = l.rstrip()
        if l.split(' ', 1)[0] in TAGS or re.search(r'\(VIOLATED\)\s*$', l): out.append(re.sub(r'\s+', ' ', l.strip()))
    return out
a, b = rows(nl), rows(tl)
sa, sb = sorted(a), sorted(b)
print('MEAS lines new %d trial %d, identical as sorted lists: %s' % (len(a), len(b), 'yes' if sa == sb else 'no'))
if not sa == sb:
    only_n = sorted(set(sa) - set(sb)); only_t = sorted(set(sb) - set(sa))
    print('  only in new %d, only in trial %d' % (len(only_n), len(only_t)))
    for x in only_n[:5]: print('  new:   ' + x[:150])
    for x in only_t[:5]: print('  trial: ' + x[:150])
def cls(t):
    for p, c in (('din', 'din'), ('dout', 'dout'), ('addr', 'addr'), ('clk', 'clk'), ('csb', 'csb/web'), ('web', 'csb/web'), ('wmask', 'wmask')):
        if t.startswith(p): return c
    return 'other'
def din(rs, div):
    nets = {}
    for r in rs:
        f = r.split(' ')
        if f[0] == 'MNET' and len(f) >= 7:
            n = nets.setdefault(f[3], {'g': set(), 'len': None}); n['g'].add(cls(f[2]))
            try: v = float(f[5])
            except ValueError: v = float(f[4])
            n['len'] = v / div
    return round(sum(n['len'] for n in nets.values() if n['g'] == {'din'})), sum(1 for n in nets.values() if n['g'] == {'din'})
dbu = [float(r.split()[1]) for r in b if r.startswith('MDBU')]
ref = json.load(open(sj)).get('din_trial')
method = None
for div in ([1.0] + dbu):
    if din(b, div)[0] == ref: method = div; break
if method is None: print('DIN method not confirmed on the trial log (score.json din_trial %s; got %s)' % (ref, [din(b, d)[0] for d in [1.0] + dbu]))
else: print('DIN new %d um (%d nets), trial %d um (%d nets), score.json %s; method checked on the trial log' % (din(a, method) + din(b, method) + (ref,)))
def slew(rs):
    s = []
    for r in rs:
        m = re.match(r'(\S*/addr[01]\[\d+\]) (-?[\d.]+) (-?[\d.]+) (-?[\d.]+) \(VIOLATED\)', r)
        if m: s.append(float(m.group(3)))
    s.sort(); return (len(s), sum(x > 0.077 for x in s), s[len(s)//2] if s else None, s[-1] if s else None)
for nm, rs in (('new', a), ('trial', b)):
    c, o, md, w = slew(rs); print('SLEW %s addr pins listed %d, above 0.077 %d, median %s, worst %s' % (nm, c, o, '%.4f' % md if md is not None else 'NA', '%.4f' % w if w is not None else 'NA'))
for nm, rs in (('new', a), ('trial', b)):
    for r in rs:
        if r.startswith('MALL setup'): print('MALL %s %s' % (nm, r))
PYEOF
  cat $CH/m/compare.txt | tee -a $CH/chain.log
  grep -q '^MEAS' $CH/m/compare.txt && rec 3.meas ok "$(grep '^MEAS' $CH/m/compare.txt | cut -c1-100)" || rec 3.meas fail "compare did not run"
else rec 3.meas fail "measurement inputs missing in the new run"; fi
echo "################ STAGE 4: signoff checks of the new run (final/metrics.json)"
python3 - $RD/final/metrics.json > $CH/final.txt 2>&1 <<'PYEOF'
import sys, json
try: m = json.load(open(sys.argv[1])); m = m.get('metrics', m)
except Exception as e: print('FINAL missing (%s)' % type(e).__name__); sys.exit()
for k in ('klayout__drc_error__count', 'design__lvs_error__count', 'design__xor_difference__count', 'route__drc_errors', 'magic__drc_error__count', 'antenna__violating__nets', 'design__max_slew_violation__count'):
    print('FINAL %s %s' % (k, m.get(k, 'absent')))
PYEOF
cat $CH/final.txt | tee -a $CH/chain.log
echo "################ STAGE 5: verdict against the user's targets"
python3 - $CH > $CH/summary.txt <<'PYEOF'
import sys, re, os
ch = sys.argv[1]
def rd(p):
    try: return open(os.path.join(ch, p)).read()
    except OSError: return ''
s56, cmp, fin, deps, st, res = rd('step56.txt'), rd('m/compare.txt'), rd('final.txt'), rd('deps.txt'), rd('status.txt'), rd('resolved_diff.txt')
g = lambda pat, t: re.search(pat, t, re.M)
rows = []
def row(name, target, got, ok): rows.append((name, target, got, 'PASS' if ok else 'FAIL'))
m = g(r'^DIN new (\d+) um', cmp); mi = g(r'MEAS lines .* identical as sorted lists: (\w+)', cmp)
row('din distinct-net length (um)', '33093', (m.group(1) if m else 'NA') + ('' if m else ' (method not confirmed)'), bool(m) and m.group(1) == '33093')
m = g(r'SETUP56 new (\S+) trial (\S+)', s56)
try: ok = abs(float(m.group(1)) - 2.2634694759158758) < 5e-4
except (AttributeError, ValueError, TypeError): ok = False
row('max_ss setup at step 56 (ns)', '+2.263', m.group(1) if m else 'NA', ok)
m = g(r'SLEW new addr pins listed (\d+), above 0.077 (\d+), median (\S+), worst (\S+)', cmp)
row('address slew max_ss median / worst / over 0.077', '0.1362 / 0.4297 / 219 of 220', '%s / %s / %s of %s' % (m.group(3), m.group(4), m.group(2), m.group(1)) if m else 'NA', bool(m) and m.group(3) == '0.1362' and m.group(4) == '0.4297' and m.group(2) == '219' and m.group(1) == '220')
for k, lab in (('klayout__drc_error__count', 'KLayout DRC'), ('design__lvs_error__count', 'LVS errors'), ('design__xor_difference__count', 'XOR differences'), ('route__drc_errors', 'routing DRC')):
    m = g(r'FINAL %s (\S+)' % k, fin)
    v = m.group(1) if m else 'NA'
    try: ok = float(v) == 0
    except ValueError: ok = False
    row(lab, '0', v, ok)
L = ['Reproduction of p4trial_r2 from a fresh clone of b455bb5 (run repro1)', '', '%-48s %-30s %-30s %s' % ('target', 'expected', 'got', 'result')]
L += ['%-48s %-30s %-30s %s' % r for r in rows]
L += ['', 'supporting checks:']
for pat in (r'resolved keys examined .*', r'STEP56 metrics examined .*', r'MEAS lines .*', r'DIN .*', r'SLEW trial .*'):
    for x in re.findall(pat, res + s56 + cmp): L.append('  ' + x)
v = all(r[3] == 'PASS' for r in rows)
L += ['', 'VERDICT %s' % ('PASS' if v else 'FAIL: ' + ', '.join(r[0] for r in rows if r[3] == 'FAIL')), 'record as: 6.3 partial: environment outside the repo (dependencies below, with sha256)', '', 'dependencies outside the repo:'] + ['  ' + l for l in deps.splitlines()]
L += ['', 'stage status:'] + ['  ' + l for l in st.splitlines()]
print('\n'.join(L))
PYEOF
cat $CH/summary.txt
log "chain end"
CHAINEOF
bash -n $CH/chain.sh || { echo "ABORT: chain.sh syntax"; exit 1; }
echo "== $(date +%T): chain.sh $(wc -l < $CH/chain.sh) lines, sha256 $(sha256sum $CH/chain.sh | cut -c1-12); launching under the guard"
setsid nohup bash $G/run_guarded.sh $TAG $G $G/watch_flow.sh -- env TIMEBIN=$TIMEBIN bash $CH/chain.sh > $G/launcher_$TAG.out 2>&1 < /dev/null &
n=0; until [ -s $G/pgid_$TAG ] || grep -q REFUSED $G/launcher_$TAG.out $G/guard_$TAG.log 2>/dev/null; do n=$((n+1)); [ $n -gt 60 ] && break; sleep 1; done
grep -h REFUSED $G/launcher_$TAG.out $G/guard_$TAG.log 2>/dev/null
[ -s $G/pgid_$TAG ] || { echo "NOT LAUNCHED"; tail -5 $G/launcher_$TAG.out; exit 1; }
PG=$(cat $G/pgid_$TAG); setsid nohup bash $G/watch.sh $PG $G/watch_res_$TAG.log > /dev/null 2>&1 < /dev/null &
echo "  launched pgid $PG; guard: $(grep -h -m2 -E 'keep-awake|ac=' $G/guard_$TAG.log 2>/dev/null | cut -c1-90 | paste -sd' | ')"
echo "  waiting; heartbeat every 10 min (Ctrl-C stops only this wait; the summary stays in $CH/summary.txt)"
i=0; while kill -0 -- -$PG 2>/dev/null; do [ $(( i % 20 )) = 0 ] && echo "  $(date +%T) $(tail -1 $CH/chain.log 2>/dev/null | cut -c1-100) | run step: $(ls -d $CL/pnr/openlane/runs/$TAG/[0-9]*-* 2>/dev/null | LC_ALL=C sort -t- -k1,1n | tail -1 | xargs -r basename)"; i=$(( i + 1 )); sleep 30; done
echo "== $(date +%T): chain ended"
grep -h 'STATUS' $CH/chain.log | cut -c1-170
echo "################ SUMMARY"; cat $CH/summary.txt 2>/dev/null || { echo "no summary; last lines:"; tail -15 $CH/chain.log; }
