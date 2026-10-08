set -u
# Step 1379: 5.1 fmax sweep, points 19 18 20 22 ns, full flow to signoff on master b06ffac, one after another.
# Per point: flow 9-corner STA (metrics) + standalone 9-corner STA with the SS/FF SRAM estimate libraries (Step 1151 method)
# + 2 TT-SRAM controls; hybrid Magic DRC; disk (home and D:) and AC checked before each launch. Pass = both STA sets >= 0
# at setup and hold; MARGINAL = pass with a worst setup slack under 0.411 ns (needs the 3-density repeat).
S=$HOME/scratch/p51; T=$S/tree; ORIG=$HOME/mnist_cnn_asic; MC=b06ffac; FIH=c34136d58d1429f2; POINTS="19 18 20 22"
PF=$HOME/scratch/p4_trial_4p2/pyfix; LIBD=$HOME/scratch/sram_corner_sta/lib; B=sky130_sram_1kbyte_1rw1r_8x1024_8
CPD=docs/evidence/clock_period_eco2_2026-09-30; PS=/mnt/c/Windows/System32/WindowsPowerShell/v1.0/powershell.exe
TIMEBIN=${TIMEBIN:-/usr/bin/time}
CORNERS="min_ss_100C_1v60 nom_ss_100C_1v60 max_ss_100C_1v60 min_tt_025C_1v80 nom_tt_025C_1v80 max_tt_025C_1v80 min_ff_n40C_1v95 nom_ff_n40C_1v95 max_ff_n40C_1v95"
[ -e "$S" ] && { echo "STOP: $S exists"; exit 1; }
for f in $LIBD/${B}_SS_1p6V_100C_EST.lib $LIBD/${B}_FF_1p95V_n40C_EST.lib; do [ -s $f ] || { echo "STOP: missing $f"; exit 1; }; done
[ -d "$PF" ] || { echo "STOP: no $PF"; exit 1; }; command -v openroad > /dev/null || { echo "STOP: openroad not on PATH"; exit 1; }
mkdir -p $S; echo $$ > $S/sid
log() { echo "$(date '+%F %T') $*" | tee -a $S/p51.log; }
fail() { log "STOP: $*"; exit 1; }
git clone -q $ORIG $T && git -C $T checkout -q $MC || fail "clone/checkout"
H=$(cd $T && git ls-files -s rtl pnr scripts syn | sha256sum | cut -c1-16); [ "$H" = $FIH ] || fail "flow-inputs hash $H, expected $FIH"
log "tree $T at $MC, flow-inputs hash $H (= 2.6 tree)"
for c in $CORNERS; do
  src=$T/$CPD/$c.tcl; [ -s $src ] || fail "missing $src"
  [ "$(grep -E '^read_(db|spef)( |$)' $src | grep -c 'so_ef854d9_eco2/final/')" = 2 ] || fail "$src: db/spef lines do not both read so_ef854d9_eco2/final/"
  [ "$(grep -c -E '^read_sdc( |$)' $src)" = 1 ] && [ "$(grep -c "${B}_TT_1p8V_25C.lib" $src)" = 1 ] || fail "$src: not exactly one read_sdc and one TT SRAM lib"
done
log "corner templates ok (9)"
for P in $POINTS; do mkdir -p $S/sdc$P
  for n in constraints.sdc constraints_pnr.sdc; do
    sed -E "s/^(create_clock -name clk -period )30(\.0)? /\1$P /" $T/syn/$n > $S/sdc$P/$n
    d=$(diff $T/syn/$n $S/sdc$P/$n | grep -c '^>'); g=$(grep -c "^create_clock -name clk -period $P " $S/sdc$P/$n)
    [ "$d" = 1 ] && [ "$g" = 1 ] || fail "sdc$P/$n: $d lines changed, $g period lines"
  done
done
log "SDCs derived: only the create_clock period changed, for $POINTS"
cat > $S/body.tcl <<'TCLEOF'
set srams {}
foreach i [get_cells *] { if {[string match sky130_sram* [get_property $i ref_name]]} { lappend srams $i } }
puts "RESULT sram_count [llength $srams]"
if {[catch {foreach l [get_libs *] { puts "RESULT lib [get_name $l]" }} e]} { puts "RESULT lib na $e" }
proc worst {minmax args} {
  set pe [find_timing_paths -path_delay $minmax {*}$args]
  if {[llength $pe] == 0} { return [list none - -] }
  set p [lindex $pe 0]
  foreach q $pe { if {[get_property $q slack] < [get_property $p slack]} { set p $q } }
  return [list [get_property $p slack] [get_full_name [get_property $p startpoint]] [get_full_name [get_property $p endpoint]]]
}
puts "RESULT setup_all [worst max]"
puts "RESULT hold_all [worst min]"
puts "RESULT setup_from_sram [worst max -from $srams]"
puts "RESULT hold_to_sram [worst min -to $srams]"
puts "RPT half"
report_checks -path_delay max -fall_from [lindex [all_clocks] 0] -rise_to [lindex [all_clocks] 0] -format full -digits 3
puts "RPT end"
TCLEOF
echo "P,verdict,flow_setup,flow_hold,est_setup,est_hold,limiter,half_ss_est,area_um2,instances,hold_buf,klayout_drc,magic_hybrid,lvs,route_drc,antenna_nets,max_slew,runtime" > $S/points.csv
for P in $POINTS; do
  TAG=p51_${P}ns; PT=$S/pt$P; RD=$T/pnr/openlane/runs/$TAG; mkdir -p $PT/tcl $PT/log
  FH=$(df --output=avail -BG $HOME | tail -n 1 | tr -dc '0-9'); FD=$($PS -NoProfile -Command "[math]::Floor((Get-PSDrive D).Free/1GB)" | tr -dc '0-9')
  [ "${FH:-0}" -ge 20 ] && [ "${FD:-0}" -ge 20 ] || { log "STOP before $TAG: free home ${FH:-?} GB, D: ${FD:-?} GB (need 20 each)"; echo "$P,NOT_RUN_DISK" >> $S/points.csv; break; }
  [ "$($PS -NoProfile -Command "(Get-CimInstance -Namespace root/wmi -ClassName BatteryStatus).PowerOnline" | tr -d '\r')" = True ] || { log "STOP before $TAG: on battery"; echo "$P,NOT_RUN_BATTERY" >> $S/points.csv; break; }
  log "START $TAG (free home $FH GB, D: $FD GB, AC)"
  ( cd $T && set -a && . pnr/openlane/rc_calibration.env && set +a && export PYTHONPATH=$PF${PYTHONPATH:+:$PYTHONPATH} && \
    nice -n 10 timeout 21600 $TIMEBIN -v -o $PT/time_flow.txt bash scripts/run_flow.sh $TAG -c CLOCK_PERIOD=$P \
      -c PNR_SDC_FILE=$S/sdc$P/constraints_pnr.sdc -c SIGNOFF_SDC_FILE=$S/sdc$P/constraints.sdc ) > $PT/flow.out 2>&1 < /dev/null; FRC=$?
  log "FLOW END $TAG rc=$FRC (124 = 6 h timeout)"
  [ -s $RD/final/metrics.json ] || { log "no final/metrics.json for $TAG"; echo "$P,FLOW_FAIL_rc$FRC" >> $S/points.csv; continue; }
  ( cd $T && bash scripts/magic_drc_hybrid.sh $RD $PT/mdrc ) > $PT/mdrc.out 2>&1
  log "hybrid Magic DRC: $(grep -E '^(control|result|INVALID)' $PT/mdrc.out | tr '\n' ' ')"
  RUNS=""; for c in $CORNERS; do case $c in *ss_*) RUNS="$RUNS $c:$c:SS";; *ff_*) RUNS="$RUNS $c:$c:FF";; *) RUNS="$RUNS $c:$c:TT";; esac; done
  RUNS="$RUNS ctl_max_ss_TT:max_ss_100C_1v60:TT ctl_max_ff_TT:max_ff_n40C_1v95:TT"
  for r in $RUNS; do n=${r%%:*}; x=${r#*:}; c=${x%%:*}; t=${x#*:}
    case $t in SS) L=$LIBD/${B}_SS_1p6V_100C_EST.lib;; FF) L=$LIBD/${B}_FF_1p95V_n40C_EST.lib;; *) L="";; esac
    grep -E '^(read_liberty|read_db|read_spef)( |$)' $T/$CPD/$c.tcl | awk -v L="$L" -v B="$B" '{ if (length(L) > 0 && index($0, "sky130_sram_macros/lib/" B "_TT_1p8V_25C.lib")) print "read_liberty {" L "}"; else print }' \
      | sed -E "s#[^ {]*so_ef854d9_eco2/final/#$RD/final/#" > $PT/tcl/$n.tcl
    printf 'read_sdc {%s}\nset_propagated_clock [all_clocks]\nsource %s\nexit\n' $S/sdc$P/constraints.sdc $S/body.tcl >> $PT/tcl/$n.tcl
    [ "$(grep -c "$RD/final/" $PT/tcl/$n.tcl)" = 2 ] || log "  WARNING $n: db/spef not both from $TAG"
    ( cd $T && timeout 1800 openroad -no_init -no_splash $PT/tcl/$n.tcl > $PT/log/$n.log 2>&1 < /dev/null )
  done
  log "STA done: $(grep -l '^RESULT setup_all' $PT/log/*.log | wc -l) of 11 logs have results"
  python3 - $P $PT $RD/final/metrics.json "$RUNS" <<'PY' >> $S/points.csv
import json, re, sys
P, pt, mj, runs = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4].split()
m = json.load(open(mj)); bad = []
def fl(x):
    try: return float(x)
    except (TypeError, ValueError): return None
fs = {c: fl(m.get('timing__setup__ws__corner:' + c)) for c in [r.split(':')[1] for r in runs[:9]]}
fh = {c: fl(m.get('timing__hold__ws__corner:' + c)) for c in fs}
res = {}
for r in runs:
    n = r.split(':')[0]; d = {}
    try: t = open('%s/log/%s.log' % (pt, n), errors='replace').read()
    except OSError: t = ''
    for l in t.splitlines():
        mm = re.match(r'RESULT (\S+) (.*)', l.strip())
        if mm and not mm.group(1) == 'lib': d.setdefault(mm.group(1), mm.group(2).split())
    h = re.search(r'RPT half\n(.*?)\nRPT end', t, re.S)
    s = re.findall(r'^\s*(-?[\d.]+)\s+slack', h.group(1), re.M) if h else []
    d['half'] = [s[0]] if s else ['MISSING']
    res[n] = d
g = lambda n, k: fl((res.get(n, {}).get(k) or ['MISSING'])[0])
es = {r.split(':')[0]: g(r.split(':')[0], 'setup_all') for r in runs[:9]}
eh = {r.split(':')[0]: g(r.split(':')[0], 'hold_all') for r in runs[:9]}
def wst(d):
    v = [(x, k) for k, x in d.items() if x is not None]
    return (min(v), len(v)) if v else ((None, '-'), 0)
(fsw, fsc), nfs = wst(fs); (fhw, fhc), nfh = wst(fh); (esw, esc), nes = wst(es); (ehw, ehc), neh = wst(eh)
c1 = g('ctl_max_ss_TT', 'setup_all'); c2 = g('ctl_max_ff_TT', 'hold_all')
ctl = c1 is not None and c2 is not None and fs.get('max_ss_100C_1v60') is not None and fh.get('max_ff_n40C_1v95') is not None \
      and abs(c1 - fs['max_ss_100C_1v60']) < 0.002 and abs(c2 - fh['max_ff_n40C_1v95']) < 0.002
if not (nfs == 9 and nfh == 9 and nes == 9 and neh == 9): v = 'FAIL_MISSING_DATA'
elif not ctl: v = 'CONTROL_MISMATCH'
elif min(fsw, fhw, esw, ehw) < 0: v = 'FAIL'
elif min(fsw, esw) < 0.411: v = 'MARGINAL'
else: v = 'PASS'
lim = res.get('max_ss_100C_1v60', {}).get('setup_all', ['', '-', '-'])
rt = '-'
try:
    for l in open(pt + '/time_flow.txt'):
        if 'Elapsed (wall clock)' in l: rt = l.split()[-1]
except OSError: pass
mg = '-'
try: mg = (re.findall(r'result: COUNT: (\d+)', open(pt + '/mdrc.out').read()) or ['MISSING'])[0]
except OSError: pass
f = lambda x: 'MISSING' if x is None else '%.3f' % x
k = lambda key: str(m.get(key, 'MISSING'))
print(','.join([P, v, '%s@%s' % (f(fsw), fsc), '%s@%s' % (f(fhw), fhc), '%s@%s' % (f(esw), esc), '%s@%s' % (f(ehw), ehc),
  '%s->%s' % (lim[1] if len(lim) > 1 else '-', lim[2] if len(lim) > 2 else '-'), res.get('max_ss_100C_1v60', {}).get('half', ['MISSING'])[0],
  k('design__instance__area__stdcell'), k('design__instance__count'), k('design__instance__count__hold_buffer'), k('klayout__drc_error__count'), mg,
  k('design__lvs_error__count'), k('route__drc_errors'), k('antenna__violating__nets'), k('design__max_slew_violation__count'), rt]))
PY
  log "POINT $P: $(tail -n 1 $S/points.csv)"
done
log "SWEEP TABLE"; tee -a $S/p51.log < $S/points.csv
log "S1379 DONE"
