# p4trial_r2 closing chain (written by Step 1189). Runs unattended under run_guarded; branches by itself.
set -u
R=~/mnist_cnn_asic; W=~/scratch/p4_trial_4p2; CH=$W/chain; G=$W/guard
T=pnr/openlane/runs/p4trial_r2; B=pnr/openlane/runs/so_ef854d9; S=pnr/openlane/runs/so_ef854d9_eco2
M489=~/tools/magic-8.3.489; SRC=~/tools/src/magic-8.3.489; MURL=${MAGIC_URL:-https://github.com/RTimothyEdwards/magic}
D=docs/evidence/clock_period_eco2_2026-09-30; E=docs/evidence/macro_baseline_2026-10-06; EV=docs/evidence/prboundary_rootcause_2026-10-02
ST=$T/56-openroad-stapostpnr/state_out.json; C=$CH/cmp
T0=$(date +%s); DL=$(( T0 + 10800 ))
cd $R || exit 1
log() { echo "$(date +%T) $*" | tee -a $CH/chain.log; }
rec() { echo "$1|$2|$3" >> $CH/status.txt; log "STATUS $1 $2 $3"; }
left() { echo $(( DL - $(date +%s) )); }
cap() { local c=$1 l; l=$(left); [ $l -lt $c ] && c=$l; echo $c; }
MKV="CHAIN_NOOP=1"
runstep() { # name id config state out cap_s
  local n=$1 id=$2 cfg=$3 st=$4 out=$5 c s rc; c=$(cap $6); s=$(date +%s)
  [ $c -le 60 ] && { rec $n skipped "budget left $(left) s"; return 1; }
  log "$n: $id start (cap $c s)"
  (cd $R && env "$MKV" nice -n 10 timeout $c python3 -m openlane.steps run --id $id -c $cfg -i $st -o $out > $out.out 2>&1 < /dev/null); rc=$?
  log "$n: $id rc $rc, $(( $(date +%s) - s )) s"
  [ $rc = 0 ] && [ -f $out/state_out.json ] && return 0
  rec $n fail "rc $rc: $(grep -iE 'error' $out.out | tail -2 | tr '|' '/' | paste -sd' ' | cut -c1-160)"; return 1
}
mkstate() { # src dst donor key...   key = view copied from donor, or key=value
  python3 - "$@" <<'PYEOF'
import sys, json
src, dst, donor = sys.argv[1:4]; keys = sys.argv[4:]
s = json.load(open(src)); d = json.load(open(donor)) if donor != '-' else {}
for k in keys:
    if '=' in k: a, b = k.split('=', 1); s[a] = b
    else: s[k] = d.get(k)
json.dump(s, open(dst, 'w'), indent=1)
print('  state %s: %s' % (dst.split('/')[-1], '; '.join('%s=%s' % (k.split('=')[0], str(s.get(k.split('=')[0]))[-70:]) for k in keys)))
PYEOF
}
mkcfg() { # base_cfg trial_cfg_with_MACROS dst
  python3 - "$@" <<'PYEOF'
import sys, json
b, t, dst = sys.argv[1:4]
c = json.load(open(b)); tm = json.load(open(t)).get('MACROS')
if 'MACROS' in c and tm is not None: c['MACROS'] = tm
runs = [k for k, v in c.items() if 'runs/so_ef854d9/' in json.dumps(v)]
s = json.dumps(c).replace('runs/so_ef854d9/', 'runs/p4trial_r2/')
open(dst, 'w').write(s)
print('  config %s from %s: MACROS from trial %s; keys that named the baseline run (now trial): %s' % (dst.split('/')[-1], b.split('/')[-2], 'yes' if tm is not None else 'no', ','.join(runs) or 'none'))
PYEOF
}
metric() { python3 -c "import json,sys; m=json.load(open(sys.argv[1])).get('metrics',{}); print(' '.join('%s=%s' % (k, m[k]) for k in sorted(m) if any(k.startswith(p) for p in sys.argv[2:])) or 'none')" "$@" 2>/dev/null || echo none; }
xorlayers() { python3 - "$1" <<'PYEOF'
import sys, re, glob
cur, d, tot = None, {}, None
for f in glob.glob(sys.argv[1] + '/*.log'):
    for l in open(f, errors='replace'):
        m = re.search(r'Running XOR for layer (\S+) ---', l)
        if m: cur = m.group(1); continue
        m = re.search(r'Total XOR differences: (\d+)', l)
        if m: tot = int(m.group(1)); continue
        m = re.search(r'^XOR differences: (\d+)', l.strip())
        if m and cur: d[cur] = int(m.group(1))
print('%s|%s' % (tot if tot is not None else 'na', ','.join('%s:%d' % kv for kv in sorted(d.items()) if kv[1]) or 'none'))
PYEOF
}
bnd() { # gds... -> prints 235/4 bbox per file via klayout
  local py=$CH/bnd.py
  printf '%s\n' 'import sys' 'for f in files.split(","):' '    ly = pya.Layout(); o = pya.LoadLayoutOptions(); lm = pya.LayerMap(); lm.map(pya.LayerInfo(235, 4), 0); o.layer_map = lm; o.create_other_layers = False; ly.read(f, o)' '    li = ly.find_layer(pya.LayerInfo(235, 4)); t = ly.top_cells()' '    print("MBND %s %s" % (f.split("/")[-1], t[0].dbbox_per_layer(li) if (li is not None and t) else "none"))' > $py
  (cd $R && timeout 600 nice -n 10 klayout -b -r $py -rd files=$(echo "$@" | tr ' ' ',') 2>&1 < /dev/null) | grep '^MBND' | sed 's/^MBND /  235\/4 /'
}
: > $CH/status.txt
log "chain start; budget ends $(date -d @$DL +%T)"
echo "################ STAGE 0: stop p4trial_r2, score din and WNS"
PG=$(cat $G/pgid_p4trial_r2)
P=$(ps -eo sid=,pid= | awk -v s=$PG '$1 == s {print $2}' | paste -sd' ')
if [ -n "$P" ]; then
  log "TERM to $(echo $P | wc -w) processes in session $PG: $(ps -o comm= -p $(echo $P | tr ' ' ',') | sort | uniq -c | awk '{print $2 "x" $1}' | paste -sd' ')"
  kill -TERM $P 2>/dev/null; i=0
  while [ $i -lt 30 ] && [ -n "$(ps -eo sid=,pid= | awk -v s=$PG '$1 == s {print $2}')" ]; do sleep 2; i=$(( i + 1 )); done
  P=$(ps -eo sid=,pid= | awk -v s=$PG '$1 == s {print $2}' | paste -sd' '); [ -n "$P" ] && { log "KILL $P"; kill -KILL $P 2>/dev/null; sleep 2; }
else log "session $PG already empty"; fi
NLEFT=$(ps -eo sid=,pid= | awk -v s=$PG '$1 == s' | wc -l); NTOOL=$(ps -eo comm= | grep -cE '^(openroad|klayout|magic|magicexec|netgen)$')
log "left in session $PG: $NLEFT; openroad/klayout/magic/netgen anywhere: $NTOOL; memory available $(free -m | awk '/Mem:/ {print $7}') MB"
[ $NLEFT = 0 ] && [ $NTOOL = 0 ] && rec 0.stop ok "session $PG empty, no tool processes" || rec 0.stop fail "left $NLEFT, tools $NTOOL"
if [ -f $ST ]; then
  python3 - $ST > $CH/trial_views.txt <<'PYEOF'
import sys, json
s = json.load(open(sys.argv[1])); sp = s.get('spef') or {}
pick = lambda p: next((v for k, v in sorted(sp.items()) if k.startswith(p)), '')
print(s.get('odb') or '', pick('max'), pick('min'), sep='\n')
PYEOF
  TODB=$(sed -n 1p $CH/trial_views.txt); TSMAX=$(sed -n 2p $CH/trial_views.txt); TSMIN=$(sed -n 3p $CH/trial_views.txt)
  if [ -f "$TODB" ] && [ -f "$TSMAX" ] && [ -f "$TSMIN" ]; then
    mkdir -p $C; SCORE_OK=1
cat > $C/io.tcl <<'TCLEOF'
set block [ord::get_db_block]
puts "MDBU [$block getDefUnits]"
foreach bt [$block getBTerms] {
  set n [$bt getNet]; if {$n eq "NULL" || $n eq ""} { continue }
  set st [$n getSigType]; if {$st eq "POWER" || $st eq "GROUND"} { continue }
  set len -1; set w [$n getWire]
  if {$w ne "NULL" && $w ne ""} { if {[catch {set len [$w getLength]}]} { set len -2 } }
  set x na; set y na
  if {[catch {set b [$bt getBBox]; set x [expr {([$b xMin] + [$b xMax]) / 2}]; set y [expr {([$b yMin] + [$b yMax]) / 2}]}]} { set x na }
  puts "MIO [$bt getName] [$n getName] $x $y $len [llength [$n getITerms]]"
}
TCLEOF
cat > $C/slew.tcl <<'TCLEOF'
foreach i [get_cells *] { if {[string match sky130_sram* [get_property $i ref_name]]} { puts "MSRAM [get_full_name $i]" } }
puts "MSLEWCOUNT [sta::max_slew_violation_count]"
report_check_types -max_slew -violators
TCLEOF
mk() { # name source-corner-tcl run-dir parts
  n=$1; src=$2; rd=$3; shift 3
  if [ "$rd" = trial ]; then
    case $n in *max*) SP=$TSMAX;; *) SP=$TSMIN;; esac
    { grep -E '^read_liberty' $src; echo "read_db {$TODB}"; echo "read_spef {$SP}"; grep -E '^read_sdc' $src; } > $C/$n.tcl; rd=trial
  else grep -E '^read_' $src > $C/$n.tcl; fi
  for p in $(grep -E '^read_(db|spef)' $C/$n.tcl | grep -oE '\{[^}]*\}' | tr -d '{}'); do [ -f $p ] || { echo "ABORT: $n reads missing $p"; return 1; }; done
  echo "  $n: read lines $(grep -c '^read_' $C/$n.tcl) (db $(grep -c "^read_db " $C/$n.tcl), spef $(grep -c "^read_spef " $C/$n.tcl), lib $(grep -c '^read_liberty' $C/$n.tcl), sdc $(grep -c '^read_sdc' $C/$n.tcl)); parts: $*"
  echo 'set_propagated_clock [all_clocks]' >> $C/$n.tcl
  for p in "$@"; do echo "source $p" >> $C/$n.tcl; done
  echo 'exit' >> $C/$n.tcl
}
echo "  -- STA/odb scripts (same read lines and the same body.tcl as the 4.1 baseline; only the run folder differs)"
mk trial_max_ss $D/max_ss_100C_1v60.tcl trial $C/io.tcl $C/slew.tcl $E/body.tcl || SCORE_OK=0
mk trial_min_ff $D/min_ff_n40C_1v95.tcl trial $E/body.tcl || SCORE_OK=0
mk base_max_ss $D/max_ss_100C_1v60.tcl base $C/io.tcl $C/slew.tcl || SCORE_OK=0
for n in trial_max_ss trial_min_ff base_max_ss; do
  [ $(grep -c "^read_db " $C/$n.tcl) = 1 ] || { echo "  $n has no single read_db"; SCORE_OK=0; continue; }
  s=$(date +%s); timeout 900 openroad -no_init -no_splash $C/$n.tcl > $C/$n.log 2>&1 < /dev/null; rc=$?; [ $rc = 0 ] || SCORE_OK=0
  echo "  $n rc $rc $(( $(date +%s) - s )) s: MINST $(grep -c '^MINST' $C/$n.log), MNET $(grep -c '^MNET' $C/$n.log), MSLK $(grep -c '^MSLK' $C/$n.log), MIO $(grep -c '^MIO' $C/$n.log), VIOLATED $(grep -c 'VIOLATED' $C/$n.log), errors $(grep -cE '^\[ERROR|^Error' $C/$n.log)"
  grep -E '^\[ERROR|^Error' $C/$n.log | head -3 | cut -c1-200
done
python3 - $C $E $ST $S/final/metrics.json $W/time_p4trial_r2.txt <<'PYEOF'
import sys, csv, re, json, collections
c, e, mt, mb, tf = sys.argv[1:6]
grp = lambda p: re.sub(r'[\[\d\]]+$', '', p)
def cls(gs):
    for k in ('din', 'dout', 'addr', 'clk', 'wmask'):
        if any(g.startswith(k) for g in gs): return k
    return 'csb/web' if any(g.startswith(('csb', 'web')) for g in gs) else 'other'
def nets_from(rows):
    net = {}
    for m, pin, n, hp, ln, t in rows:
        d = net.setdefault(n, {'len': ln if ln is not None else hp, 'hp': hp, 'terms': t, 'macros': set(), 'groups': set()})
        d['macros'].add(m); d['groups'].add(grp(pin))
    return net
base_rows = [(r['macro'], r['pin'], r['net'], float(r['hpwl_um']), float(r['routed_um']) if r['routed_um'] != 'na' else None, int(r['terms'])) for r in csv.DictReader(open(e + '/macro_nets.csv'))]
def parse(log):
    o = {'dbu': 1000.0, 'inst': {}, 'rows': [], 'slk': {}, 'all': {}, 'io': [], 'viol': [], 'srams': set(), 'cnt': None}
    for l in open(log, errors='replace'):
        p = l.split()
        if not p: continue
        if p[0] == 'MDBU': o['dbu'] = float(p[1])
        elif p[0] == 'MINST': o['inst'][p[1].replace('\\', '')] = p[2:7]
        elif p[0] == 'MNET': o['rows'].append((p[1].replace('\\', ''), p[2], p[3], float(p[4]) / o['dbu'], float(p[5]) / o['dbu'] if float(p[5]) >= 0 else None, int(p[6])))
        elif p[0] == 'MSLK': o['slk'][(p[1].replace('\\', ''), p[2])] = p[3]
        elif p[0] == 'MALL': o['all'][p[1]] = p[2:5]
        elif p[0] == 'MIO': o['io'].append((p[1], p[2], p[3], p[4], float(p[5]) / o['dbu'] if float(p[5]) >= 0 else None, int(p[6])))
        elif p[0] == 'MSRAM': o['srams'].add(p[1].replace('\\', ''))
        elif p[0] == 'MSLEWCOUNT': o['cnt'] = p[1]
        else:
            m = re.match(r'\s*(\S+)\s+(-?[\d.]+)\s+(-?[\d.]+)\s+(-?[\d.]+)\s+\(VIOLATED\)', l)
            if m: o['viol'].append((m.group(1).replace('\\', ''), float(m.group(3))))
    return o
T = parse(c + '/trial_max_ss.log'); Tf = parse(c + '/trial_min_ff.log'); B = parse(c + '/base_max_ss.log')
nb, nt = nets_from(base_rows), nets_from(T['rows'])
out = []; P = lambda s='': (out.append(s), print('  ' + s))
P('1. macro signal nets, distinct nets, routed um (HPWL where a net has no wire): baseline so_ef854d9_eco2 (docs/evidence/macro_baseline_2026-10-06) vs p4trial_r2')
P('   %-8s %6s %10s %6s %10s %8s' % ('class', 'b_nets', 'b_um', 't_nets', 't_um', 'delta'))
agg = lambda net: {k: [sum(1 for d in net.values() if cls(d['groups']) == k), sum(d['len'] for d in net.values() if cls(d['groups']) == k)] for k in ('din', 'dout', 'addr', 'clk', 'csb/web', 'wmask', 'other')}
ab, at = agg(nb), agg(nt); rows = []
for k in ab:
    b, t = ab[k], at[k]
    if b[0] == 0 and t[0] == 0: continue
    dl = '%+.1f %%' % (100 * (t[1] - b[1]) / b[1]) if b[1] else 'na'
    P('   %-8s %6d %10.0f %6d %10.0f %8s' % (k, b[0], b[1], t[0], t[1], dl)); rows.append([k, b[0], round(b[1]), t[0], round(t[1]), dl])
tb, tt = sum(d['len'] for d in nb.values()), sum(d['len'] for d in nt.values())
P('   %-8s %6d %10.0f %6d %10.0f %+7.1f %%' % ('total', len(nb), tb, len(nt), tt, 100 * (tt - tb) / tb))
P('   trial nets without a routed wire: %d (baseline %d)' % (sum(1 for r in T['rows'] if r[4] is None), sum(1 for r in base_rows if r[4] is None)))
iob = [x for x in B['io']]; iot = [x for x in T['io']]
f = lambda xs: (len(xs), sum(x[4] or 0 for x in xs), sum(1 for x in xs if x[4] is None))
def sides(xs, die):
    s = collections.Counter()
    for x in xs:
        try: X, Y = float(x[2]), float(x[3])
        except ValueError: s['?'] += 1; continue
        d = {'W': X, 'E': die - X, 'S': Y, 'N': die - Y}; s[min(d, key=d.get)] += 1
    return dict(s)
P('2. IO nets (nets on top-level ports): baseline %d nets %.0f um routed (%d unrouted), sides %s; trial %d nets %.0f um (%d unrouted), sides %s; delta %+.0f um' % (f(iob) + (sides(iob, B['dbu'] * 2200),) + f(iot) + (sides(iot, T['dbu'] * 2200),) + (f(iot)[1] - f(iob)[1],)))
mtj, mbj = json.load(open(mt)).get('metrics', {}), json.load(open(mb))
P('3. worst slack per corner (ns), base signoff final/metrics.json vs trial 56-openroad-stapostpnr metrics: corner, setup base/trial, hold base/trial')
neg = []
for k in sorted(x for x in mtj if x.startswith('timing__setup__ws__corner:')):
    cn = k.split(':', 1)[1]; hk = 'timing__hold__ws__corner:' + cn
    P('   %-22s setup %9s / %9s   hold %9s / %9s' % (cn, mbj.get(k, 'na'), mtj[k], mbj.get(hk, 'na'), mtj.get(hk, 'na')))
    for v in (mtj[k], mtj.get(hk)):
        try:
            if float(v) < 0: neg.append(cn)
        except (TypeError, ValueError): pass
ncorner = sum(1 for x in mtj if x.startswith('timing__setup__ws__corner:'))
P('   corners %d; negative in trial: %s' % (ncorner, ','.join(sorted(set(neg))) or 'none'))
P('4. whole-design worst setup at max_ss (standalone STA, trial): %s ns, %s -> %s (baseline signoff +1.446459; trial - baseline %+.4f ns)' % (T['all'].get('setup', ['na', '-', '-'])[0], T['all'].get('setup', ['na', '-', '-'])[1], T['all'].get('setup', ['na', '-', '-'])[2], float(T['all']['setup'][0]) - 1.446459 if 'setup' in T['all'] and T['all']['setup'][0] != 'none' else float('nan')))
P('   trial worst hold at min_ff (standalone): %s ns (baseline Pack B min_ff 0.120390); SRAM paths: setup from SRAM min %s, setup into SRAM min %s, hold from SRAM min %s, hold into SRAM min %s' % (Tf['all'].get('hold', ['na'])[0],
  min((v for (m, k), v in T['slk'].items() if k == 'setup_from'), key=lambda s: float(s) if s not in ('none', '-') else 1e9, default='na'), min((v for (m, k), v in T['slk'].items() if k == 'setup_to'), key=lambda s: float(s) if s not in ('none', '-') else 1e9, default='na'),
  min((v for (m, k), v in Tf['slk'].items() if k == 'hold_from'), key=lambda s: float(s) if s not in ('none', '-') else 1e9, default='na'), min((v for (m, k), v in Tf['slk'].items() if k == 'hold_to'), key=lambda s: float(s) if s not in ('none', '-') else 1e9, default='na')))
def addr(o):
    v = [s for p, s in o['viol'] if p.rsplit('/', 1)[0] in o['srams'] and re.match(r'addr[01]', p.rsplit('/', 1)[-1])]
    return len(o['viol']), o['cnt'], len(v), sum(1 for s in v if s > 0.077), (max(v) if v else 0.0), len(o['srams'])
P('5. max-slew at max_ss (same read lines, vendor TT SRAM lib, limit 0.04 ns): baseline listed %d (count %s), SRAM addr pins %d, above 0.077 ns %d, worst %.4f ns, srams %d' % addr(B))
P('   trial: listed %d (count %s), SRAM addr pins %d, above 0.077 ns %d, worst %.4f ns, srams %d' % addr(T))
pk = ('route__drc_errors', 'magic__drc_error__count', 'klayout__drc_error__count', 'antenna__violating__nets', 'antenna__violating__pins', 'design__lvs_error__count', 'route__wirelength', 'global_route__wirelength', 'design__instance__count', 'power__total', 'timing__setup__tns', 'timing__hold__tns', 'design__max_slew_violation__count', 'design__max_cap_violation__count')
P('6. metrics (base = signoff final / trial = 56-openroad-stapostpnr state; trial DRC and LVS PENDING, Magic GDS invalid until the 8.3.489 re-stream):')
for k in sorted(x for x in mtj if x in pk or ('overflow' in x and 'corner' not in x)):
    P('   %s = %s / %s' % (k, mbj.get(k, 'na'), mtj[k]))
tm = {}
for l in open(tf, errors='replace'):
    for key in ('Exit status', 'Elapsed (wall clock) time', 'Maximum resident set size'):
        if key in l: tm[key] = l.split(':', 1)[1].strip() if key != 'Elapsed (wall clock) time' else l.rsplit(': ', 1)[1].strip()
P('7. runtime and peak RSS: run stopped at step 64 by decision; time file: %s' % (tm or 'not written'))
dinb, dint = ab['din'][1], at['din'][1]; red = 100 * (dinb - dint) / dinb if dinb else 0
P('8. KILL RULE (din and WNS parts): din reduction %.1f %% (needs >= 20 %%; model predicted 49.2 %%), negative WNS corners: %s, corners checked %d -> %s' % (red, ','.join(sorted(set(neg))) or 'none', ncorner,
  ('NEGATIVE RESULT' if red < 20 or neg or ncorner != 9 else 'din/WNS PASS') + '; verdict PARTIAL: DRC and LVS pending (Magic 8.3.489 re-stream)'))
open(c + '/compare.txt', 'w').write('\n'.join(out) + '\n')
json.dump({'din_base': round(dinb), 'din_trial': round(dint), 'din_red_pct': round(red, 2), 'neg': sorted(set(neg)), 'ncorner': ncorner, 'wns': {k.split(':', 1)[1]: [mtj[k], mtj.get('timing__hold__ws__corner:' + k.split(':', 1)[1])] for k in sorted(mtj) if k.startswith('timing__setup__ws__corner:')}, 'route_drc': mtj.get('route__drc_errors'), 'addr_slew': addr(T)[2:5], 'io_delta_um': round(f(iot)[1] - f(iob)[1]), 'antenna_nets': mtj.get('antenna__violating__nets'), 'antenna_pins': mtj.get('antenna__violating__pins'), 'max_slew_count': mtj.get('design__max_slew_violation__count'), 'total_macro_delta_pct': round(100 * (tt - tb) / tb, 2)}, open(c + '/score.json', 'w'))
open(c + '/compare_classes.csv', 'w').write('class,base_nets,base_um,trial_nets,trial_um,delta\n' + ''.join(','.join(map(str, r)) + '\n' for r in rows))
open(c + '/trial_macro_nets.csv', 'w').write('macro,pin,net,hpwl_um,routed_um,terms\n' + ''.join('%s,%s,%s,%.1f,%s,%d\n' % (r[0], r[1], r[2], r[3], '%.1f' % r[4] if r[4] is not None else 'na', r[5]) for r in T['rows']))
PYEOF
    [ $SCORE_OK = 1 ] && [ -f $C/score.json ] && rec 0.score ok "$(python3 -c "import json; s=json.load(open('$C/score.json')); print('din %s -> %s um (%.1f %% reduction), neg corners %s, corners %d' % (s['din_base'], s['din_trial'], s['din_red_pct'], s['neg'] or 'none', s['ncorner']))")" || rec 0.score fail "openroad or scoring failed"
  else rec 0.score fail "trial views missing: odb '$TODB' spef '$TSMAX' '$TSMIN'"; fi
else rec 0.score fail "missing $ST"; fi
echo "################ STAGE 1: Magic path"
MPATH=none
if [ "$($M489/bin/magic --version 2>/dev/null)" = 8.3.489 ]; then MPATH=magic-8.3.489; rec 1.magic ok "already built at $M489 (Step 1184)"
else
  bs=$(date +%s); bl() { echo $(( 1800 - ($(date +%s) - bs) )); }
  [ -e $SRC ] && { mv $SRC $SRC.moved_$(date +%H%M%S); log "moved old source tree aside"; }
  [ -e $M489 ] && { mv $M489 $M489.moved_$(date +%H%M%S); log "moved old prefix aside"; }
  mkdir -p $(dirname $SRC)
  if timeout $(bl) git clone -q $MURL $SRC > $CH/build_clone.out 2>&1 && (cd $SRC && git checkout -q 0c36365 && [ "$(cat VERSION)" = 8.3.489 ]) > $CH/build_checkout.out 2>&1 \
     && (cd $SRC && timeout $(bl) nice -n 10 ./configure --prefix=$M489 > configure.out 2>&1 && timeout $(bl) nice -n 10 make -j4 > make.out 2>&1 && timeout $(bl) make install > install.out 2>&1) \
     && [ "$($M489/bin/magic --version 2>/dev/null)" = 8.3.489 ]; then MPATH=magic-8.3.489; rec 1.magic ok "built in $(( $(date +%s) - bs )) s"
  else rec 1.build fail "build failed or over 30 min: $(tail -1 $CH/build_clone.out $SRC/make.out 2>/dev/null | tr '|' '/' | paste -sd' ' | cut -c1-120)"; fi
fi
if [ $MPATH = magic-8.3.489 ]; then MKV="PATH=$M489/bin:$PATH"; CONV=0
else
  OL=$(python3 -c 'import openlane, os; print(os.path.dirname(openlane.__file__))'); mkdir -p $CH/olpatch; cp -r $OL $CH/olpatch/
  python3 - $CH/olpatch/openlane/scripts/magic <<'PYEOF'
import sys
d = sys.argv[1]; conv = 'set _tl [tech lambda]; set _b {}; foreach _v %s { lappend _b [expr {$_v * [lindex $_tl 0] / [lindex $_tl 1]}] }; property FIXED_BBOX $_b'
n1 = n2 = 0
p = d + '/common/read.tcl'; s = open(p).read(); n1 = s.count('property FIXED_BBOX "$bbox"'); s = s.replace('property FIXED_BBOX "$bbox"', conv % '$bbox'); open(p, 'w').write(s)
p = d + '/def/mag_gds.tcl'; s = open(p).read(); n2 = s.count('property FIXED_BBOX [box values]'); s = s.replace('property FIXED_BBOX [box values]', conv % '[box values]'); open(p, 'w').write(s)
print('PATCHED read.tcl %d mag_gds.tcl %d' % (n1, n2))
PYEOF
  PN=$(grep -c 'lindex $_tl 0' $CH/olpatch/openlane/scripts/magic/common/read.tcl $CH/olpatch/openlane/scripts/magic/def/mag_gds.tcl | awk -F: '{s += $2} END {print s}')
  if [ "$PN" = 3 ]; then MPATH=patched-scripts; MKV="PYTHONPATH=$CH/olpatch${PYTHONPATH:+:$PYTHONPATH}"; CONV=1; rec 1.fallback ok "read.tcl:79 and mag_gds.tcl:47/54 patched (3 sites), magic $(magic --version 2>/dev/null)"
  else rec 1.fallback fail "patch applied at $PN of 3 sites"; fi
fi
log "Magic path: $MPATH"
echo "################ STAGE 2: D-050 repro (die boundary must be 2,200 um)"
REPRO=fail
if [ $MPATH = none ]; then rec 2.repro fail "no Magic path"
else
  mkdir -p $CH/repro
  cat > $CH/repro/repro.tcl <<'TCLEOF'
load prbchain
box 0um 0um 1um 1um
paint metal1
box 0um 0um 2200um 2200um
set b [box values]
if {$::env(CHAIN_CONVERT) == 1} { set tl [tech lambda]; set c {}; foreach v $b { lappend c [expr {$v * [lindex $tl 0] / [lindex $tl 1]}] }; set b $c }
property FIXED_BBOX $b
puts "PRB set {$b} readback {[property FIXED_BBOX]}"
gds write $::env(CHAIN_GDS)
quit -noprompt
TCLEOF
  for v in control chosen; do
    if [ $v = control ]; then K="CHAIN_NOOP=1"; CV=0; else K="$MKV"; CV=$CONV; fi
    (cd $CH/repro && env "$K" CHAIN_CONVERT=$CV CHAIN_GDS=$CH/repro/$v.gds timeout 600 magic -dnull -noconsole -rcfile $R/pnr/openlane/sky130A.magicrc repro.tcl < /dev/null > $v.log 2>&1)
    log "repro $v: $(grep -m1 -o 'Magic [0-9.]* revision [0-9]*' $CH/repro/$v.log); $(grep -m1 PRB $CH/repro/$v.log)"
  done
  bnd $CH/repro/control.gds $CH/repro/chosen.gds | tee $CH/repro/bnd.txt
  RB=$(grep -m1 PRB $CH/repro/chosen.log | sed 's/.*readback {//; s/}.*//'); GB=$(grep chosen.gds $CH/repro/bnd.txt | awk '{print $3}')
  case "$GB" in "(0,0;2200,2200)") G2=ok;; none|"") G2=absent;; *) G2=bad;; esac
  if [ "$RB" = "0 0 440000 440000" ] && [ $G2 = ok ]; then REPRO=ok; rec 2.repro ok "readback $RB, GDS 235/4 $GB"
  elif [ "$RB" = "0 0 440000 440000" ] && [ $G2 = absent ]; then REPRO=ok; rec 2.repro ok "readback $RB; 235/4 not written by this Magic, readback used"
  else rec 2.repro fail "readback '$RB', GDS 235/4 '$GB': die boundary is not 2,200 um; chain stops here"; fi
  mkdir -p $CH/repro/d050 && cp $EV/* $CH/repro/d050/ 2>/dev/null && (cd $CH/repro/d050 && env "$MKV" timeout 600 magic -dnull -noconsole -rcfile $R/pnr/openlane/sky130A.magicrc fix.tcl < /dev/null > fix_chain.log 2>&1); log "D-050 fix.tcl on this path (information): $(grep PRB $CH/repro/d050/fix_chain.log | head -2 | cut -c1-100 | paste -sd'|')"
fi
TXOR=na; TLAY=na; TDRC=na; TLVS=na; SX1=na; SX1L=na; SX2=na; SX2L=na
if [ $REPRO = ok ]; then
echo "################ STAGE 3: p4trial_r2 re-stream, XOR, DRC, extraction, LVS"
if runstep 3.stream Magic.StreamOut $T/58-magic-streamout/config.json $T/58-magic-streamout/state_in.json $CH/t_stream 1800; then
  log "3.stream: $(grep -h -m1 -o 'Magic [0-9.]* revision [0-9]*' $CH/t_stream/*.log | head -1); $(grep -ho 'FIXED_BBOX [0-9 ]*' $CH/t_stream/*.log | sort -u | paste -sd';')"
  NG=$(python3 -c "import json; print(json.load(open('$CH/t_stream/state_out.json')).get('mag_gds') or '')"); rec 3.stream ok "$NG"
  cp ~/scratch/p4_trial_4p2/gdscheck/sram_trans.py $CH/sram_trans.py
  (cd $R && timeout 900 nice -n 10 klayout -b -r $CH/sram_trans.py -rd mg=$NG -rd kg=$T/59-klayout-streamout/mnist_cnn_top.klayout.gds -rd cfgfile=pnr/openlane/config_p4trial.json > $CH/sram_trans.log 2>&1 < /dev/null)
  python3 - $CH/sram_trans.log <<'PYEOF' | tee -a $CH/chain.log
import sys
raw, exp = {'magic': [], 'klayout': []}, []
for l in open(sys.argv[1]):
    p = l.split()
    if p and p[0] == 'MRAW': raw[p[1]].append((p[3], float(p[4]), float(p[5])))
    if p and p[0] == 'MEXP': exp.append((p[2], float(p[3]), float(p[4])))
for t in raw: print('  SRAM placement %s: %d of %d at the config placement' % (t, sum(1 for o, x, y in exp if any(r[0] == o and abs(r[1] - x) < 0.01 and abs(r[2] - y) < 0.01 for r in raw[t])), len(exp)))
PYEOF
  bnd $NG | tee -a $CH/chain.log
  mkstate $T/62-klayout-xor/state_in.json $CH/t_xor_in.json - mag_gds=$NG
  if runstep 3.xor KLayout.XOR $T/62-klayout-xor/config.json $CH/t_xor_in.json $CH/t_xor 2700; then X=$(xorlayers $CH/t_xor); TXOR=${X%%|*}; TLAY=${X#*|}; rec 3.xor ok "count $TXOR, layers $TLAY"; fi
  mkstate $T/64-klayout-drc/state_in.json $CH/t_sig_in.json $CH/t_stream/state_out.json gds mag_gds mag
  if runstep 3.drc KLayout.DRC $T/64-klayout-drc/config.json $CH/t_sig_in.json $CH/t_drc 4500; then TDRC=$(metric $CH/t_drc/state_out.json klayout__drc_error__count | sed 's/.*=//'); rec 3.drc ok "klayout DRC $TDRC (baseline so_ef854d9: $(metric $B/64-klayout-drc/state_out.json klayout__drc_error__count))"; fi
  mkcfg $B/66-magic-spiceextraction/config.json $T/58-magic-streamout/config.json $CH/cfg_spice.json
  mkcfg $B/68-netgen-lvs/config.json $T/58-magic-streamout/config.json $CH/cfg_lvs.json
  if runstep 3.spice Magic.SpiceExtraction $CH/cfg_spice.json $CH/t_sig_in.json $CH/t_spice 2700; then
    rec 3.spice ok "$(metric $CH/t_spice/state_out.json magic__ design__ | cut -c1-150)"
    if runstep 3.lvs Netgen.LVS $CH/cfg_lvs.json $CH/t_spice/state_out.json $CH/t_lvs 1800; then TLVS=$(metric $CH/t_lvs/state_out.json design__lvs); rec 3.lvs ok "$TLVS"; fi
  else rec 3.lvs skipped "no extraction"; fi
else rec 3.xor skipped "no re-stream"; rec 3.drc skipped "no re-stream"; rec 3.lvs skipped "no re-stream"; fi
echo "################ STAGE 4: signed-off database re-stream and XOR"
SG=$(ls $S/final/gds/*.gds 2>/dev/null | head -1); SK=$(ls $S/final/klayout_gds/*.gds 2>/dev/null | head -1); SSD=$(ls -d $S/[0-9]*-magic-streamout | head -1)
if [ -n "$SG" ] && [ -n "$SK" ] && [ -n "$SSD" ] && runstep 4.stream Magic.StreamOut $SSD/config.json $SSD/state_in.json $CH/s_stream 1800; then
  NS=$(python3 -c "import json; print(json.load(open('$CH/s_stream/state_out.json')).get('mag_gds') or '')"); rec 4.stream ok "$NS"
  bnd $NS $SG $SK | tee -a $CH/chain.log
  mkstate $T/62-klayout-xor/state_in.json $CH/s_xor1_in.json - mag_gds=$NS klayout_gds=$SG
  if runstep 4.xor_old KLayout.XOR $T/62-klayout-xor/config.json $CH/s_xor1_in.json $CH/s_xor1 2700; then X=$(xorlayers $CH/s_xor1); SX1=${X%%|*}; SX1L=${X#*|}; rec 4.xor_old ok "vs signed-off final/gds: count $SX1, layers $SX1L"; fi
  mkstate $T/62-klayout-xor/state_in.json $CH/s_xor2_in.json - mag_gds=$NS klayout_gds=$SK
  if runstep 4.xor_kl KLayout.XOR $T/62-klayout-xor/config.json $CH/s_xor2_in.json $CH/s_xor2 2700; then X=$(xorlayers $CH/s_xor2); SX2=${X%%|*}; SX2L=${X#*|}; rec 4.xor_kl ok "vs signed-off final/klayout_gds: count $SX2, layers $SX2L"; fi
  grep -h 'KLAYOUT_XOR_IGNORE_LAYERS' $T/62-klayout-xor/config.json | head -1 | cut -c1-100 | sed 's/^/  ignore list: /' | tee -a $CH/chain.log
else rec 4.stream fail "signed-off GDS ($SG / $SK) or step folder missing, or streamout failed"; fi
fi
echo "################ STAGE 5: summary"
python3 - $CH "$MPATH" "$TXOR" "$TLAY" "$TDRC" "$TLVS" "$SX1" "$SX1L" "$SX2" "$SX2L" "$REPRO" $B/56-openroad-stapostpnr/state_out.json > $CH/summary.txt <<'PYEOF'
import sys, json, os
ch, mpath, txor, tlay, tdrc, tlvs, sx1, sx1l, sx2, sx2l, repro, b56 = sys.argv[1:13]
bm = json.load(open(b56)).get('metrics', {}) if os.path.exists(b56) else {}
st = [l.rstrip('\n').split('|', 2) for l in open(ch + '/status.txt')]
sc = json.load(open(ch + '/cmp/score.json')) if os.path.exists(ch + '/cmp/score.json') else None
L = []; A = L.append
A('p4trial_r2 closing chain summary')
A('%-34s %s' % ('Magic path', mpath)); A('%-34s %s' % ('D-050 repro (2,200 um boundary)', repro))
if sc:
    A('%-34s %s -> %s um, %.1f %% reduction (needs >= 20 %%)' % ('din distinct-net length', sc['din_base'], sc['din_trial'], sc['din_red_pct']))
    A('%-34s %+.1f %%; IO nets %+d um; routing DRC %s' % ('all macro nets', sc['total_macro_delta_pct'], sc['io_delta_um'], sc['route_drc']))
    A('%-34s pins %s, above 0.077 ns %s, worst %.4f ns' % ('SRAM addr slew max_ss (trial)', sc['addr_slew'][0], sc['addr_slew'][1], sc['addr_slew'][2]))
    A('%-34s nets %s, pins %s; pre-ECO baseline so_ef854d9 step 56: nets %s, pins %s; max-slew count %s (baseline step 56: %s)' % ('trial antenna (step 56 metrics)', sc['antenna_nets'], sc['antenna_pins'], bm.get('antenna__violating__nets', 'na'), bm.get('antenna__violating__pins', 'na'), sc['max_slew_count'], bm.get('design__max_slew_violation__count', 'na')))
    A('%-34s %s' % ('baseline so_ef854d9 step 56 WNS', ' '.join('%s:%s/%s' % (k.split(':')[1][:6], str(bm[k])[:6], str(bm.get(k.replace('setup', 'hold')))[:6]) for k in sorted(bm) if k.startswith('timing__setup__ws__corner:')) or 'na'))
    for k, v in sc['wns'].items(): A('  WNS %-28s setup %s  hold %s' % (k, v[0], v[1]))
else: A('din / WNS: NOT SCORED')
A('%-34s %s (layers %s)' % ('trial XOR (Magic vs KLayout)', txor, tlay))
A('%-34s %s' % ('trial KLayout DRC', tdrc)); A('%-34s %s' % ('trial LVS', tlvs))
A('%-34s %s (layers %s)' % ('signoff re-stream XOR vs final/gds', sx1, sx1l)); A('%-34s %s (layers %s)' % ('signoff re-stream XOR vs klayout', sx2, sx2l))
kill = 'NOT SCORED'
if sc: kill = 'FAIL' if (sc['din_red_pct'] < 20 or sc['neg'] or sc['ncorner'] != 9) else 'PASS'
lvs_ok = tlvs != 'na' and all(p.split('=')[1] in ('0', '0.0') for p in tlvs.split() if p.startswith('design__lvs_error__count'))
lvs_ok = lvs_ok and 'design__lvs_error__count' in tlvs
sig1 = sx1 != 'na' and set(x.split(':')[0] for x in sx1l.split(',') if x and x != 'none') <= {'235/4'}
sig2 = sx2 != 'na' and set(x.split(':')[0] for x in sx2l.split(',') if x and x != 'none') <= {'235/4'}
def num(x):
    try: return float(x)
    except (TypeError, ValueError): return None
an, bn = num(sc.get('antenna_nets')) if sc else None, num(bm.get('antenna__violating__nets'))
checks = {'trial antenna <= pre-ECO baseline': an is None or (bn is not None and an <= bn), 'trial XOR 0': txor == '0', 'trial KLayout DRC 0': tdrc in ('0', '0.0'), 'trial LVS clean': lvs_ok, 'signoff re-stream only 235/4': sig1 and sig2}
if kill == 'PASS': verdict = 'PASS' if all(checks.values()) else 'LIMITATION (kill rule passed; open: %s)' % ', '.join(k for k, v in checks.items() if not v)
else: verdict = kill
A('%-34s %s' % ('kill rule (din >= 20 %, WNS >= 0 x9)', kill)); A('%-34s %s' % ('TRIAL VERDICT', verdict))
A('stage status:'); [A('  %-14s %-8s %s' % (a, b, c[:120])) for a, b, c in st]
print('\n'.join(L))
PYEOF
cat $CH/summary.txt
log "chain end; $(( ($(date +%s) - T0) / 60 )) min"
