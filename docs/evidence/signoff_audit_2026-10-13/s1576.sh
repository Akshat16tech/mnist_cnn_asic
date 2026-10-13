set -u -o pipefail
# Step 1576 (audit A part 1; read-only on the run and the repo; writes only ~/scratch/s1576). p63_19ns_eco signed-off
# database. A1: every metrics.json key matching error/violat/count/drc/lvs/xor/antenna/disconnect/overlap/unannotated/
# slew/cap/fanout/wns/tns/ws, per corner, flags on nonzero violation counts and negative slack, required keys missing =
# FAIL. A2: KLayout DRC, flow Magic DRC, hybrid Magic DRC, LVS, XOR, antenna, disconnected pins, density from the step
# folders. A3-flow: the flow STA checks.rpt per corner (TT SRAM lib). A5 inventory: logs, ECO folder, WAIVERS IDs,
# known_benign. Smoke: help text of the STA and PDN commands not run before (no design loaded).
cd $HOME/mnist_cnn_asic
O=$HOME/scratch/s1576; RD=$HOME/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco
[ -e $O ] && { echo "STOP: $O exists"; exit 1; }
[ "$(sha256sum $RD/final/def/mnist_cnn_top.def | cut -c1-16)" = 417bf6d73f46efb8 ] || { echo "STOP: DEF is not the signoff DEF"; exit 1; }
[ -s $RD/final/metrics.json ] || { echo "FAIL: missing $RD/final/metrics.json"; exit 1; }
command -v openroad > /dev/null || { echo "FAIL: openroad not on PATH"; exit 1; }
mkdir -p $O; cp $HOME/scratch/s1576.sh $O/
echo "== repo HEAD $(git rev-parse --short HEAD), porcelain lines $(git status --porcelain | wc -l); metrics.json sha16 $(sha256sum $RD/final/metrics.json | cut -c1-16)"
echo "== run folder: $(ls $RD | wc -l) entries"; ls $RD | tr '\n' ' ' | fold -w 200; echo
cat > $O/a12.py <<'EOF_PY'
# Step 1576 parser: A1 metrics.json keys, A2 signoff reports, A3 flow STA checks.rpt per corner, for one run folder.
#   python3 a12.py <run dir> <outdir>
import sys, os, re, json, glob
RD, O = sys.argv[1], sys.argv[2]
def num(v):
    try: return float(v)
    except (TypeError, ValueError): return None
def fmt(v):
    f = num(v)
    if f is None: return str(v)
    return '%d' % f if f == int(f) and abs(f) < 1e15 else '%.6g' % f
def steps(pat):
    L = [p for p in glob.glob(os.path.join(RD, pat)) if re.match(r'^\d+-', os.path.relpath(p, RD))]
    return sorted(L, key=lambda p: int(os.path.relpath(p, RD).split('-', 1)[0]))
out = open(os.path.join(O, 'A12.txt'), 'w')
def P(s=''):
    print(s); out.write(s + '\n')
# ---------------- A1
M = json.load(open(os.path.join(RD, 'final', 'metrics.json')))
PATS = ['error', 'violat', 'count', 'drc', 'lvs', 'xor', 'antenna', 'disconnect', 'overlap', 'unannotated', 'slew', 'cap', 'fanout', 'wns', 'tns', 'ws']
CHK = ['drc', 'lvs', 'xor', 'antenna', 'disconnect', 'overlap', 'unannotated']
keys = [k for k in M if any(p in k.lower() for p in PATS)]
grp = {}
for k in keys:
    b, c = (k.split('__corner:', 1) if '__corner:' in k else (k, 'all'))
    grp.setdefault(b, []).append((c, M[k]))
def kind(b):
    bl = b.lower()
    if re.search(r'(^|__)(ws|wns|tns)($|__)', bl): return 'slack'
    if ('error' in bl or 'violat' in bl) and 'diode' not in bl: return 'viol'
    if any(c in bl for c in CHK) and 'diode' not in bl and ('count' in bl or bl.endswith('__nets') or bl.endswith('__pins') or 'errors' in bl): return 'viol'
    return 'info'
flags = []
P('== A1 metrics.json: %d keys in the file, %d match the patterns, %d base names (per-corner keys collapsed)' % (len(M), len(keys), len(grp)))
for b in sorted(grp):
    k = kind(b); vals = sorted(grp[b])
    for c, v in vals:
        f = num(v)
        if f is None: continue
        if k == 'slack' and f < 0: flags.append((b, c, fmt(v), 'negative slack'))
        if k == 'viol' and not f == 0: flags.append((b, c, fmt(v), 'nonzero count'))
    P('   [%s] %s: %s' % (k, b, ' | '.join('%s=%s' % (c, fmt(v)) for c, v in vals)))
REQ = ['klayout__drc_error__count', 'magic__drc_error__count', 'design__lvs_error__count', 'design__xor_difference__count', 'route__drc_errors',
       'antenna__violating__nets', 'antenna__violating__pins', 'design__max_slew_violation__count', 'design__max_cap_violation__count',
       'design__max_fanout_violation__count', 'timing__setup__ws', 'timing__hold__ws', 'timing__setup__tns', 'timing__hold__tns',
       'magic__illegal_overlap__count', 'design__disconnected_pin__count', 'timing__unannotated_net__count']
miss = [r for r in REQ if r not in grp]
P('== A1 required checks missing from metrics.json (missing = FAIL): %s' % (', '.join(miss) if miss else 'none'))
P('== A1 FLAGGED (nonzero violation/error count or negative slack): %d rows' % len(flags))
for b, c, v, why in flags: P('   FLAG %s @ %s = %s (%s)' % (b, c, v, why))
# ---------------- A2
P('== A2 signoff reports (step folders of %s)' % os.path.basename(RD.rstrip('/')))
def show(tag, pat, fn):
    L = steps(pat)
    if not L: P('   %s: FAIL (no file matches %s)' % (tag, pat)); return
    for p in L: fn(tag, p, p == L[-1])
def items(tag, p, last):
    t = open(p, errors='replace').read()
    P('   %s: %s%s: %d <item> entries' % (tag, os.path.relpath(p, RD), ' (last)' if last else '', t.count('<item>')))
show('KLayout DRC', '*-klayout-drc/reports/drc_violations.klayout.xml', items)
def kjson(tag, p, last):
    try: j = json.load(open(p)); P('   %s json %s: total=%s' % (tag, os.path.relpath(p, RD), j.get('total', 'no total key') if isinstance(j, dict) else type(j).__name__))
    except Exception as e: P('   %s json %s: unreadable (%s)' % (tag, os.path.relpath(p, RD), e))
show('KLayout DRC', '*-klayout-drc/reports/drc_violations.klayout.json', kjson)
def mdrc(tag, p, last):
    L = open(p, errors='replace').read().splitlines()
    c = [l for l in L if re.search(r'count|COUNT|error|Total', l)]
    P('   %s: %s%s: %d lines; count lines: %s' % (tag, os.path.relpath(p, RD), ' (last)' if last else '', len(L), ' / '.join(x.strip()[:100] for x in c[-3:]) or 'none'))
show('Magic DRC (flow)', '*-magic-drc/reports/drc_violations.magic.rpt', mdrc)
def lvs(tag, p, last):
    L = open(p, errors='replace').read().splitlines()
    pat = re.compile(r'Circuits match uniquely|Final result|Number of devices|Number of nets|Netlists do not match|Property errors|mismatch|Top level cell failed', re.I)
    hits = [l.strip() for l in L if pat.search(l)]
    P('   %s: %s%s: %d lines; "Circuits match uniquely" %d times; last matching lines:' % (tag, os.path.relpath(p, RD), ' (last)' if last else '', len(L), sum(1 for l in L if 'Circuits match uniquely' in l)))
    for h in hits[-8:]: P('      ' + h[:150])
show('LVS', '*-netgen-lvs/reports/lvs.netgen.rpt', lvs)
show('XOR', '*-klayout-xor/xor.xml', items)
def ant(tag, p, last):
    L = [l for l in open(p, errors='replace').read().splitlines() if l.strip()]
    rows = [l for l in L if re.search(r'\d', l) and '|' in l]
    P('   %s: %s%s: %d non-empty lines, %d table rows with numbers' % (tag, os.path.relpath(p, RD), ' (last)' if last else '', len(L), len(rows)))
    if last:
        for l in L[:30]: P('      ' + l[:150])
show('Antenna summary', '*-openroad-checkantennas/reports/antenna_summary.rpt', ant)
def disc(tag, p, last):
    L = open(p, errors='replace').read().splitlines()
    P('   %s: %s%s: %d lines; first lines:' % (tag, os.path.relpath(p, RD), ' (last)' if last else '', len(L)))
    if last:
        for l in L[:12]: P('      ' + l[:150])
show('Disconnected pins', '*-odb-reportdisconnectedpins/reports/disconnected_pins.rpt', disc)
dens = sorted(set(p for p in glob.glob(os.path.join(RD, '*', '**', '*'), recursive=True) if os.path.isfile(p) and re.search(r'densit', os.path.basename(p), re.I)))
P('   Metal density: %s' % ('; '.join(os.path.relpath(p, RD) for p in dens) if dens else 'FAIL (no density report in the run folder)'))
# ---------------- A3 (flow STA, TT SRAM library)
P('== A3-flow: checks.rpt of the last openroad-stapostpnr step (flow STA, TT SRAM lib)')
S = steps('*-openroad-stapostpnr')
if not S: P('   FAIL: no openroad-stapostpnr step folder')
else:
    st = S[-1]; P('   step folder %s (%d stapostpnr folders in the run)' % (os.path.relpath(st, RD), len(S)))
    C = sorted(d for d in os.listdir(st) if os.path.isfile(os.path.join(st, d, 'checks.rpt')))
    P('   corners with checks.rpt: %d' % len(C))
    for c in C:
        t = open(os.path.join(st, c, 'checks.rpt'), errors='replace').read()
        cnt = re.findall(r'^max (slew|fanout|cap) violation count (\d+)', t, re.M)
        ann = t.split('report_parasitic_annotation', 1)[1] if 'report_parasitic_annotation' in t else ''
        ann = ann.split('max slew violation count', 1)[0]
        al = [l.strip() for l in ann.splitlines() if l.strip() and not set(l.strip()) <= set('=')]
        cs = t.split('check_setup -verbose', 1)[1] if 'check_setup -verbose' in t else None
        cl = [l.strip() for l in (cs or '').splitlines()[1:] if l.strip() and not set(l.strip()) <= set('=')]
        fo = [l for l in al if l.startswith('Found')]
        P('   %s: %s; annotation: %s (%d lines); check_setup %s' % (c, ', '.join('%s %s' % x for x in cnt) or 'NO violation count lines (FAIL)',
          ' / '.join(fo) if fo else 'MISSING (FAIL)', len(al), 'MISSING (FAIL)' if cs is None else '%d lines' % len(cl)))
        for l in cl[:8]: P('      check_setup: ' + l[:150])
out.close()
EOF_PY
python3 $O/a12.py $RD $O || { echo "FAIL: a12.py"; exit 1; }
echo "== A2 hybrid Magic DRC (run outside the flow): tracked files"
git ls-files docs/evidence | grep -i -E 'mdrc|magic_drc|hybrid' | head -n 12
for f in $(git ls-files docs/evidence | grep -i -E 'mdrc|magic_drc|hybrid' | grep -E '19ns|p63' | head -n 12); do
  echo "   $f: $(grep -h -i -E '^(control|result|invalid|count)|verdict' $f | head -n 4 | tr '\n' ' ' | cut -c1-200)"; done
echo "   scratch folders: $(ls -d $HOME/scratch/*mdrc* $HOME/scratch/*/mdrc* 2>/dev/null | tr '\n' ' ')"
echo "== A4 IR evidence (correction folder, first lines of extract.txt)"
head -n 12 docs/evidence/ir_worst_node_correction_2026-10-13/extract.txt 2>&1 | cut -c1-200
echo "== A5 inventory"
echo "   log files in the run folder: $(find $RD -name '*.log' | wc -l) in $(find $RD -name '*.log' -printf '%h\n' | sort -u | wc -l) folders"
for f in warning.log error.log flow.log; do [ -e $RD/$f ] && echo "   $f: $(wc -l < $RD/$f) lines" || echo "   $f: absent"; done
echo "   ECO references in the ECO evidence:"; git grep -n -I -E 'state_eco|post_route_insert|scratch/' -- docs/evidence/eco_19ns_2026-10-08 | head -n 8 | cut -c1-200
echo "   scratch ECO folders: $(ls -d $HOME/scratch/*/eco $HOME/scratch/*eco* 2>/dev/null | head -n 12 | tr '\n' ' ')"
for f in docs/WAIVERS.md scripts/known_benign.txt; do [ -s $f ] && echo "   $f: $(wc -l < $f) lines, sha16 $(sha256sum $f | cut -c1-16)" || echo "   $f: MISSING (FAIL)"; done
echo "   WAIVERS IDs: $(grep -o -E '\bW-[A-Z0-9-]+' docs/WAIVERS.md | sort -u | tr '\n' ' ')"
echo "   known_benign first lines:"; grep -v -E '^\s*(#|$)' scripts/known_benign.txt | head -n 5 | cut -c1-160
echo "   6.6 warnings evidence: $(git ls-files docs/evidence/warnings_19ns_2026-10-09 | wc -l) files: $(git ls-files docs/evidence/warnings_19ns_2026-10-09 | xargs -n 1 basename | head -n 12 | tr '\n' ' ')"
echo "== A3 smoke: help text in this OpenROAD build (no design loaded)"
cat > $O/help.tcl <<'TCL'
foreach c {report_check_types check_setup report_parasitic_annotation check_power_grid} {
  puts "MARK help $c"
  if {[catch {help $c} e]} { puts "HELP_ERR $e" }
}
foreach v {sta_recovery_removal_checks_enabled sta_gated_clock_checks_enabled sta_crpr_enabled sta_preset_clear_arcs_enabled sta_cond_default_arcs_enabled} {
  if {[info exists ::$v]} { puts "VAR $v [set ::$v]" } else { puts "VAR $v not defined" }
}
exit
TCL
( timeout 120 openroad -no_init -no_splash -exit $O/help.tcl > $O/help.txt 2>&1 < /dev/null ); echo "   rc $?"
grep -v -E '^(OpenROAD|Features|This program|license|$)' $O/help.txt | cut -c1-200
echo "== outputs in $O"
