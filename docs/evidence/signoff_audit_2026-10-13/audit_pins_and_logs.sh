set -u -o pipefail
# Signoff audit, part 3 (read-only). p63_19ns_eco.
# V: DEF + SRAM LEF itemization of the 88 disconnected pins; drivers of the 12 non-constant unconstrained endpoints
# (11 SRAM wmask0[0] + _28526_/D); async set/reset cells; raw audit_sta_checks blocks for recovery, removal, clock gating, min
# period and max skew (worst lines were not MET rows); SDC lines on reset, false paths and case analysis.
# A5: every unique WARNING/ERROR across p51_19ns (flow to detailed routing), the ECO folder ~/scratch/p63_19 and the
# p63_19ns_eco signoff resume, classified against scripts/known_benign.txt, docs/WAIVERS.md and the warnings evidence.
cd $HOME/mnist_cnn_asic
O=$HOME/scratch/s1578; RUNS=$HOME/scratch/p51/tree/pnr/openlane/runs; RD=$RUNS/p63_19ns_eco; DEF=$RD/final/def/mnist_cnn_top.def
[ -e $O ] && { echo "STOP: $O exists"; exit 1; }
[ "$(sha256sum $HOME/scratch/s1577.sh | cut -c1-16)" = 3bf3ff3e6380ec01 ] || { echo "STOP: s1577.sh changed"; exit 1; }
[ "$(sha256sum $DEF | cut -c1-16)" = 417bf6d73f46efb8 ] || { echo "STOP: DEF is not the signoff DEF"; exit 1; }
LEF=$(ls $HOME/OpenLane/pdks/volare/sky130/versions/0fe599b2*/sky130A/libs.ref/sky130_sram_macros/lef/sky130_sram_1kbyte_1rw1r_8x1024_8.lef 2>/dev/null | head -n 1)
[ -s "$LEF" ] || { echo "FAIL: SRAM LEF not found under the 0fe599b2 PDK"; exit 1; }
for d in $RUNS/p51_19ns $HOME/scratch/p63_19 $RD docs/evidence/warnings_19ns_2026-10-09; do [ -d $d ] || { echo "FAIL: missing $d"; exit 1; }; done
for f in scripts/known_benign.txt docs/WAIVERS.md $HOME/scratch/s1577/log/nom_tt_025C_1v80.log; do [ -s $f ] || { echo "FAIL: missing $f"; exit 1; }; done
mkdir -p $O; cp $HOME/scratch/s1578.sh $O/
echo "== SRAM LEF $LEF sha16 $(sha256sum $LEF | cut -c1-16)"
cat > $O/v.py <<'EOF_PY'
# audit_pins_and_logs.sh part 1 (read-only): DEF + SRAM LEF itemization of the disconnected pins, drivers of the 12 non-constant
# unconstrained endpoints, async-pin cells.   python3 v.py <def> <sram lef> <outdir>
import sys, re, collections, os
DEF, LEF, O = sys.argv[1:4]
out = open(os.path.join(O, 'V.txt'), 'w')
def P(s=''):
    print(s); out.write(s + '\n')
t = open(DEF, errors='replace').read()
un = lambda s: s.replace('\\', '')
comp = t[t.index('\nCOMPONENTS'):t.index('END COMPONENTS')]
cell = {un(m.group(1)): m.group(2) for m in re.finditer(r'^\s*-\s+(\S+)\s+(\S+)', comp, re.M)}
srams = sorted(i for i, c in cell.items() if 'sram' in c)
nets = t[t.index('\nNETS'):t.index('END NETS')]
conn = collections.defaultdict(set); members = {}
for blk in re.split(r';\s*\n', nets):
    m = re.search(r'^\s*-\s+(\S+)', blk, re.M)
    if not m: continue
    mem = [(un(a), un(b)) for a, b in re.findall(r'\(\s*(\S+)\s+(\S+)\s*\)', blk.split('+ ROUTED')[0])]
    members[un(m.group(1))] = mem
    for a, b in mem: conn[a].add(b)
L = open(LEF, errors='replace').read()
mac = re.search(r'(?:^|\n)\s*MACRO\s+sky130_sram_1kbyte_1rw1r_8x1024_8\b(.*?)\nEND\s+sky130_sram_1kbyte_1rw1r_8x1024_8', L, re.S)
if mac is None: sys.exit('FAIL: SRAM macro not found in the LEF')
pins = []
for m in re.finditer(r'\n\s*PIN\s+(\S+)(.*?)\n\s*END\s+\1(?=\s)', mac.group(1), re.S):
    use = re.search(r'USE\s+(\w+)', m.group(2)); pins.append((m.group(1), use.group(1) if use else 'SIGNAL'))
sig = [p for p, u in pins if u.upper() not in ('POWER', 'GROUND')]
P('== SRAM LEF: %d pins, %d signal; %d SRAM instances in the DEF' % (len(pins), len(sig), len(srams)))
tot = collections.Counter(); per = {}
for s in srams:
    miss = [p for p in sig if p not in conn.get(s, set())]
    per[s] = miss
    for p in miss: tot[re.sub(r'\[\d+\]', '', p)] += 1
P('== disconnected SRAM signal pins: %d total; by bus: %s' % (sum(tot.values()), dict(tot)))
P('   per instance: %s' % ' | '.join('%s %d' % (s, len(per[s])) for s in srams))
P('== drivers of the 12 non-constant unconstrained endpoints')
targets = [(s, 'wmask0[0]') for s in srams] + [('_28526_', 'D')]
for inst, pin in targets:
    nn = [n for n, mem in members.items() if (inst, pin) in mem]
    if not nn: P('   %s/%s: NO NET (FAIL)' % (inst, pin)); continue
    oth = [(a, b, cell.get(a, 'PORT' if a == 'PIN' else '?')) for a, b in members[nn[0]] if not (a, b) == (inst, pin)]
    P('   %s/%s: net %s; other members: %s' % (inst, pin, nn[0], ', '.join('%s/%s (%s)' % x for x in oth[:4]) or 'none'))
ac = collections.Counter(c for c in cell.values() if re.search(r'__(df[sbr]|dfrtp|dfstp|dfbbp|dfsbp|dfrbp|dlrtp|sdf)', c))
P('== cells with async set/reset (DEF COMPONENTS): %s' % (dict(ac) or 'none'))
out.close()
EOF_PY
cat > $O/logs.py <<'EOF_PY'
# audit_pins_and_logs.sh part 2 (read-only): every unique WARNING / ERROR message across the p51_19ns run (flow up to detailed routing,
# the ECO input), the ECO folder ~/scratch/p63_19 and the p63_19ns_eco signoff resume, classified against
# scripts/known_benign.txt (regex per line), docs/WAIVERS.md (message ID or text named there) and the warnings evidence
# (docs/evidence/warnings_19ns_2026-10-09: ID or normalized text present).   python3 logs.py <outdir> <benign> <waivers> <warnings dir> <src>...
import sys, os, re, collections
O, KB, WV, EV = sys.argv[1:5]; SRC = sys.argv[5:]
out = open(os.path.join(O, 'A5.txt'), 'w')
def P(s=''):
    print(s); out.write(s + '\n')
ben = []
for l in open(KB, errors='replace'):
    l = l.rstrip('\n')
    if l.strip() and not l.lstrip().startswith('#'):
        try: ben.append(re.compile(l))
        except re.error: ben.append(re.compile(re.escape(l)))
wv = open(WV, errors='replace').read()
ev = ''
for r, _, fs in os.walk(EV):
    for f in fs: ev += open(os.path.join(r, f), errors='replace').read() + '\n'
ID = re.compile(r'\[(WARNING|ERROR|CRITICAL)\s+([A-Z]+-\d+)\]\s*(.*)')
GEN = re.compile(r'^\s*(?:\[[^\]]*\]\s*)?(?:\d\d:\d\d:\d\d\s+)?(WARNING|Warning|ERROR|Error|CRITICAL)\b[:\s]+(.*)')
def norm(s):
    s = re.sub(r'/\S+', '<path>', s); s = re.sub(r'\d+(\.\d+)?', 'N', s); return re.sub(r'\s+', ' ', s).strip()[:110]
EVN = re.sub(r'\s+', ' ', re.sub(r'\d+(\.\d+)?', 'N', re.sub(r'/\S+', '<path>', ev)))
msgs = collections.OrderedDict(); nfiles = collections.Counter()
def add(sev, key, txt, src):
    k = (sev, key)
    if k not in msgs: msgs[k] = [0, txt.strip()[:160], set()]
    msgs[k][0] += 1; msgs[k][2].add(src)
for root in SRC:
    tag = os.path.basename(root.rstrip('/'))
    if not os.path.isdir(root): P('== source %s: MISSING (FAIL)' % root); continue
    for r, ds, fs in os.walk(root):
        for f in fs:
            if not (f.endswith('.log') or f.endswith('.out') or f in ('warning.log', 'error.log')): continue
            p = os.path.join(r, f); nfiles[tag] += 1
            with open(p, errors='replace') as fh:
                for line in fh:
                    if 'WARN' not in line.upper() and 'ERROR' not in line.upper() and 'CRITICAL' not in line.upper(): continue
                    m = ID.search(line)
                    if m: add(m.group(1).upper(), m.group(2), line, tag); continue
                    m = GEN.match(line)
                    if m: add(m.group(1).upper(), norm(m.group(2)), line, tag)
P('== log files read: %s' % dict(nfiles))
def status(sev, key, txt):
    if any(b.search(txt) for b in ben): return 'benign'
    if re.match(r'^[A-Z]+-\d+$', key) and key in wv: return 'waiver'
    if re.match(r'^[A-Z]+-\d+$', key) and key in ev: return '6.6'
    if key in EVN: return '6.6'
    return 'UNCLASSIFIED'
rows = [(status(s, k, v[1]), s, k, v[0], v[1], sorted(v[2])) for (s, k), v in msgs.items()]
c = collections.Counter((r[0], r[1]) for r in rows)
P('== unique messages: %d; by status and severity: %s' % (len(rows), dict(sorted(c.items()))))
for st in ('benign', 'waiver', '6.6'):
    g = sorted([r for r in rows if r[0] == st], key=lambda r: (r[1], -r[3]))
    P('== %s (%d): %s' % (st, len(g), '; '.join('%s %s x%d' % (r[1][0], r[2][:40], r[3]) for r in g)))
u = sorted([r for r in rows if r[0] == 'UNCLASSIFIED'], key=lambda r: (r[1], -r[3]))
P('== UNCLASSIFIED (%d):' % len(u))
for r in u: P('   %s %s x%d [%s]: %s' % (r[1], r[2][:60], r[3], ','.join(r[5]), r[4][:140]))
out.close()
EOF_PY
python3 $O/v.py $DEF $LEF $O || { echo "FAIL: v.py"; exit 1; }
echo "== raw s1577 blocks, nom_tt_025C_1v80 (worst, not violators)"
for t in recovery removal clock_gating_setup min_period max_skew; do
  echo "   -- $t:"; awk -v t="$t" '$0 == "MARK worst " t {f=1; next} f && /^MARK end/ {exit} f' $HOME/scratch/s1577/log/nom_tt_025C_1v80.log | head -n 8 | cut -c1-160 | sed 's/^/      /'
done
echo "== SDC lines (syn/constraints.sdc) on reset, false path, case analysis, disable timing, max skew"
grep -n -i -E 'rst|reset|false_path|case_analysis|disable_timing|max_skew|set_input_delay' syn/constraints.sdc | cut -c1-200
python3 $O/logs.py $O scripts/known_benign.txt docs/WAIVERS.md docs/evidence/warnings_19ns_2026-10-09 $RUNS/p51_19ns $HOME/scratch/p63_19 $RD || { echo "FAIL: logs.py"; exit 1; }
echo "== outputs in $O"
