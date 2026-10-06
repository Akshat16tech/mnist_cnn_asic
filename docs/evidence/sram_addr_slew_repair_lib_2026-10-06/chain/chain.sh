# SRAM address-slew repair run on the adopted floorplan (written by Step 1195). Runs unattended under run_guarded.
set -u
R=~/mnist_cnn_asic; W=~/scratch/slew_repair_p4; CH=$W/chain_r1; TAG=p4slew_r1; RD=pnr/openlane/runs/$TAG; A=pnr/openlane/runs/p4trial_r2
PF=~/scratch/p4_trial_4p2/pyfix; D=docs/evidence/clock_period_eco2_2026-09-30; RL=pnr/openlane/lib/sram_repair
T0=$(date +%s); DL=$(( T0 + 16200 ))
cd $R || exit 1
log() { echo "$(date +%T) $*" | tee -a $CH/chain.log; }
rec() { echo "$1|$2|$3" >> $CH/status.txt; log "STATUS $1 $2 $3"; }
: > $CH/status.txt; log "chain start; budget ends $(date -d @$DL +%T) (4.5 h)"
echo "################ STAGE 1: repair-only SRAM Liberty (addr0/addr1 max_transition 0.077), exactly 2 changed lines"
VL=$(python3 -c "import json; c = json.load(open('$A/58-magic-streamout/config.json')); l = list(c['MACROS'].values())[0]['lib']; print(sorted(set(p for v in l.values() for p in v))[0])")
NL=$RL/$(basename ${VL%.lib})_repair_addr_0p077.lib
mkdir -p $RL
python3 - "$VL" "$NL" <<'PYEOF'
import sys, re
src, dst = sys.argv[1:3]; L = open(src).read().split('\n'); out = []; depth = 0; blk = None; bdepth = 0; done = {}
for l in L:
    m = re.match(r'\s*bus\s*\(\s*"?(\w+)"?\s*\)', l)
    if m and blk is None and m.group(1) in ('addr0', 'addr1'): blk = m.group(1); bdepth = depth
    if blk and re.match(r'\s*max_transition\s*:\s*[\d.]+\s*;', l) and blk not in done:
        out.append(re.sub(r'max_transition\s*:\s*[\d.]+', 'max_transition : 0.077', l)); done[blk] = l.strip()
    else: out.append(l)
    depth += l.count('{') - l.count('}')
    if blk and depth <= bdepth and '}' in l: blk = None
open(dst, 'w').write('\n'.join(out))
print('  replaced in %s' % done)
PYEOF
ND=$(diff "$VL" "$NL" | grep -c '^[<>]'); NC=$(diff "$VL" "$NL" | grep '^>' | grep -c 'max_transition : 0.077')
log "repair lib $NL; vendor $VL; changed lines $ND (expect 4 diff lines = 2 changed), new max_transition 0.077 lines $NC"
diff "$VL" "$NL" | sed 's/^/    /' | tee -a $CH/chain.log
if [ "$ND" = 4 ] && [ "$NC" = 2 ]; then rec 1.lib ok "2 lines changed (addr0, addr1 max_transition 0.04 -> 0.077)"; else rec 1.lib fail "diff has $ND lines, $NC new; chain stops"; fi
CFG=pnr/openlane/config_slewfix.json
if grep -q '^1.lib|ok' $CH/status.txt; then
python3 - pnr/openlane/config.json $CFG "$(basename $NL)" <<'PYEOF'
import sys, json
c, dst, nl = sys.argv[1:4]; a = json.load(open(c))
for nm, m in a['MACROS'].items():
    lib = m.get('lib') or {'*': []}
    m['lib'] = {k: ['dir::lib/sram_repair/' + nl] for k in lib}
json.dump(a, open(dst, 'w'), indent=4); open(dst, 'a').write('\n')
b = json.load(open(c)); d = sorted(k for k in a if a[k] != b.get(k)); f = sorted(x for nm in a['MACROS'] for x in a['MACROS'][nm] if a['MACROS'][nm][x] != b['MACROS'][nm].get(x))
print('  %s: differs from config.json in %s, MACROS fields %s' % (dst, d, f)); assert d == ['MACROS'] and f == ['lib']
PYEOF
[ $? = 0 ] && rec 1.cfg ok "$CFG = config.json with MACROS lib -> repair copy" || rec 1.cfg fail "config check"
fi
echo "################ STAGE 2: flow run $TAG (Magic pin via run_flow.sh, antlr4 runtime via PYTHONPATH)"
if grep -q '^1.cfg|ok' $CH/status.txt; then
  s=$(date +%s); log "flow start (cap 14400 s)"
  (set -a; . pnr/openlane/rc_calibration.env; set +a; export PYTHONPATH=$PF${PYTHONPATH:+:$PYTHONPATH}; RUN_FLOW_CONFIG=$R/$CFG nice -n 10 timeout 14400 /usr/bin/time -v -o $CH/time_$TAG.txt bash scripts/run_flow.sh $TAG > $CH/flow.out 2>&1 < /dev/null); rc=$?
  log "flow rc $rc, $(( ($(date +%s) - s) / 60 )) min, steps $(ls -d $RD/[0-9]*-* 2>/dev/null | wc -l), final/metrics.json $( [ -f $RD/final/metrics.json ] && echo present || echo absent)"
  grep -h 'magic pin' $CH/flow.out | head -1 | sed 's/^/  /' | tee -a $CH/chain.log
  [ -d $RD ] && rec 2.flow "$([ $rc = 0 ] && echo ok || echo fail)" "rc $rc; $(grep -iE 'deferred|error' $CH/flow.out | grep -viE 'lint|yosys check|combinational' | tail -2 | tr '|' '/' | paste -sd' ' | cut -c1-160)" || rec 2.flow fail "no run folder; rc $rc"
else rec 2.flow skipped "no repair config"; fi
echo "################ STAGE 3: standalone 9-corner STA with the vendor SRAM Liberty (Step 1151 read lines)"
SPOST=$(ls -d $RD/[0-9]*-openroad-stapostpnr 2>/dev/null | LC_ALL=C sort -t- -k1,1n | tail -1)
mkdir -p $CH/sta
if [ -n "$SPOST" ] && [ -f $SPOST/state_out.json ]; then
  python3 - $SPOST/state_out.json > $CH/sta/views.txt <<'PYEOF'
import sys, json
s = json.load(open(sys.argv[1])); sp = s.get('spef') or {}
print(s.get('odb') or '')
for p in ('min', 'nom', 'max'): print(p, next((v for k, v in sorted(sp.items()) if k.startswith(p)), ''))
PYEOF
  ODB=$(sed -n 1p $CH/sta/views.txt)
  cat > $CH/sta/body.tcl <<'TCLEOF'
set_propagated_clock [all_clocks]
proc worst {minmax} {
  set pe [find_timing_paths -path_delay $minmax -group_path_count 1]
  if {[llength $pe] == 0} { return none }
  set w [get_property [lindex $pe 0] slack]
  foreach q $pe { if {[get_property $q slack] < $w} { set w [get_property $q slack] } }
  return $w
}
puts "VSTA setup [worst max]"
puts "VSTA hold [worst min]"
if {[info exists ::env(VSTA_SLEW)]} {
  foreach i [get_cells *] { if {[string match sky130_sram* [get_property $i ref_name]]} { puts "MSRAM [get_full_name $i]" } }
  puts "MSLEWCOUNT [sta::max_slew_violation_count]"
  report_check_types -max_slew -violators
}
exit
TCLEOF
  for k in min nom max; do for p in ss_100C_1v60 tt_025C_1v80 ff_n40C_1v95; do c=${k}_$p; SP=$(awk -v k=$k '$1 == k {print $2}' $CH/sta/views.txt)
    { grep -E '^read_liberty' $D/$c.tcl; echo "read_db {$ODB}"; echo "read_spef {$SP}"; grep -E '^read_sdc' $D/$c.tcl; echo "source $CH/sta/body.tcl"; } > $CH/sta/$c.tcl
    NV=$(grep -c 'sky130_sram_macros/lib/.*_TT_1p8V_25C.lib' $CH/sta/$c.tcl)
    if [ $c = max_ss_100C_1v60 ]; then E="VSTA_SLEW=1"; else E="VSTA_NOSLEW=1"; fi
    env $E timeout 900 openroad -no_init -no_splash $CH/sta/$c.tcl > $CH/sta/$c.log 2>&1 < /dev/null
    log "vendor STA $c rc $? (vendor SRAM lib lines $NV): $(grep -h '^VSTA' $CH/sta/$c.log | paste -sd' ')"
  done; done
  python3 - $CH/sta > $CH/sta/addr_slew.txt <<'PYEOF'
import sys, re, glob, os
d = sys.argv[1]; srams = set(); viol = []; cnt = None
for l in open(d + '/max_ss_100C_1v60.log', errors='replace'):
    if l.startswith('MSRAM'): srams.add(l.split()[1].replace('\\', '')); continue
    if l.startswith('MSLEWCOUNT'): cnt = l.split()[1]; continue
    m = re.match(r'\s*(\S+)\s+(-?[\d.]+)\s+(-?[\d.]+)\s+(-?[\d.]+)\s+\(VIOLATED\)', l)
    if m: viol.append((m.group(1).replace('\\', ''), float(m.group(3))))
a = [(p, s) for p, s in viol if p.rsplit('/', 1)[0] in srams and re.match(r'addr[01]\[', p.rsplit('/', 1)[-1])]
over = sorted([x for x in a if x[1] > 0.077], key=lambda x: -x[1])
open(d + '/leftover_pins.csv', 'w').write('pin,slew_ns\n' + ''.join('%s,%.4f\n' % x for x in over))
print('ADDR srams %d listed_violators %d (count %s) addr_above_0.04 %d addr_above_0.077 %d worst %.4f' % (len(srams), len(viol), cnt, len(a), len(over), max([s for p, s in a] or [0])))
cs = {}
for f in glob.glob(d + '/*_*_*.log'):
    c = os.path.basename(f)[:-4]; v = dict(re.findall(r'^VSTA (\w+) (\S+)', open(f, errors='replace').read(), re.M)); cs[c] = v
def bad(v):
    try: return float(v) < 0
    except (TypeError, ValueError): return True
print('CORNERS %d negative %s' % (len(cs), ','.join(sorted(set(c for c, v in cs.items() for k in ('setup', 'hold') if bad(v.get(k))))) or 'none'))
for c in sorted(cs): print('WNS %s setup %s hold %s' % (c, cs[c].get('setup'), cs[c].get('hold')))
PYEOF
  cat $CH/sta/addr_slew.txt | tee -a $CH/chain.log
  rec 3.sta ok "$(head -2 $CH/sta/addr_slew.txt | paste -sd' ' | cut -c1-200)"
else rec 3.sta fail "no stapostpnr state in $RD"; fi
echo "################ STAGE 4: summary"
python3 - $CH $RD $A "$(ls -d $RD/[0-9]*-openroad-stapostpnr 2>/dev/null | tail -1)" > $CH/summary.txt <<'PYEOF'
import sys, json, os, re, glob
ch, rd, ad, sp = sys.argv[1:5]
def mt(p):
    try: return json.load(open(p)).get('metrics', json.load(open(p)))
    except Exception: return {}
def st(d): f = glob.glob(d + '/[0-9]*-openroad-stapostpnr/state_out.json'); return mt(sorted(f)[-1]) if f else {}
nf = mt(rd + '/final/metrics.json') if os.path.exists(rd + '/final/metrics.json') else {}
n56, a56 = st(rd), st(ad)
def rsz(d, step):
    f = glob.glob('%s/[0-9]*-openroad-%s/*.log' % (d, step))
    if not f: return 'na'
    m = re.findall(r'RSZ-0034\] Found (\d+) slew', open(sorted(f)[0], errors='replace').read()); b = re.findall(r'RSZ-0038\] Inserted (\d+) buffers', open(sorted(f)[0], errors='replace').read())
    return '%s found / %s buffers inserted' % (m[0] if m else '0', b[0] if b else '0')
sta = open(ch + '/sta/addr_slew.txt').read() if os.path.exists(ch + '/sta/addr_slew.txt') else ''
g = lambda pat: re.search(pat, sta)
st_ = [l.rstrip('\n').split('|', 2) for l in open(ch + '/status.txt')]
L = ['SRAM address-slew repair run %s (adopted floorplan, repair-only SRAM Liberty addr max_transition 0.077)' % os.path.basename(rd), '',
 '%-44s %-26s %s' % ('item', 'adopted (p4trial_r2)', 'repair run')]
row = lambda name, a, b: L.append('%-44s %-26s %s' % (name, a, b))
for k in sorted(set(k for k in list(a56) + list(n56) if 'instance__count' in k and 'corner' not in k)): row(k, a56.get(k, 'na'), n56.get(k, 'na'))
row('power__total (W, step 56)', a56.get('power__total', 'na'), n56.get('power__total', 'na'))
row('slew violations after global placement', rsz(ad, 'repairdesignpostgpl'), rsz(rd, 'repairdesignpostgpl'))
row('slew violations after global routing', rsz(ad, 'repairdesignpostgrt'), rsz(rd, 'repairdesignpostgrt'))
row('antenna violating nets (step 56)', a56.get('antenna__violating__nets', 'na'), n56.get('antenna__violating__nets', 'na'))
m = g(r'addr_above_0.077 (\d+) worst ([\d.]+)'); m4 = g(r'addr_above_0.04 (\d+)')
row('addr pins > 0.077 ns, vendor STA max_ss', '219 (worst 0.43)', '%s (worst %s)' % (m.group(1), m.group(2)) if m else 'na')
row('addr pins > 0.04 ns, vendor STA max_ss', '220', m4.group(1) if m4 else 'na')
neg = g(r'CORNERS (\d+) negative (\S+)')
for l in re.findall(r'^WNS .*$', sta, re.M): L.append('  vendor ' + l)
for k in ('magic__drc_error__count', 'klayout__drc_error__count', 'design__lvs_error__count', 'design__xor_difference__count', 'antenna__violating__nets', 'design__max_slew_violation__count', 'route__drc_errors'): row(k + ' (final)', 'see closing chain' if k in ('magic__drc_error__count', 'klayout__drc_error__count', 'design__lvs_error__count', 'design__xor_difference__count') else 'na', nf.get(k, 'na'))
tm = open(ch + '/time_p4slew_r1.txt').read() if os.path.exists(ch + '/time_p4slew_r1.txt') else ''
row('flow runtime / peak RSS', '', '%s / %s kB' % ((re.findall(r'Elapsed.*?: (\S+)', tm) or ['na'])[0], (re.findall(r'Maximum resident set size \(kbytes\): (\d+)', tm) or ['na'])[0]))
def z(k): 
    try: return float(nf.get(k)) == 0
    except (TypeError, ValueError): return False
ok = {'addr pins <= 0.077 (vendor STA)': bool(m) and m.group(1) == '0', '9 corners positive (vendor STA)': bool(neg) and neg.group(1) == '9' and neg.group(2) == 'none',
      'Magic DRC 0': z('magic__drc_error__count'), 'KLayout DRC 0': z('klayout__drc_error__count'), 'LVS 0': z('design__lvs_error__count'), 'XOR 0': z('design__xor_difference__count')}
L += ['', 'checks:'] + ['  %-36s %s' % (k, 'yes' if v else 'NO') for k, v in ok.items()]
L.append('VERDICT %s' % ('PASS' if all(ok.values()) else 'NOT YET: %s' % ', '.join(k for k, v in ok.items() if not v)))
if m and m.group(1) != '0': L.append('leftover pins for the hand ECO: %s pins in %s/sta/leftover_pins.csv' % (m.group(1), ch))
L += ['', 'stage status:'] + ['  %-10s %-8s %s' % (a, b, c[:130]) for a, b, c in st_]
print('\n'.join(L))
PYEOF
cat $CH/summary.txt
log "chain end; $(( ($(date +%s) - T0) / 60 )) min"
