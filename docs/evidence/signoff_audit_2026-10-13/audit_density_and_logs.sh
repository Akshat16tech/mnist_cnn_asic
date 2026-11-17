set -u -o pipefail
# Read-only. 1. Density: prints the head of met_min_ca_density.lydrc and the density lines of sky130A.lydrc
# (gf180mcu_density.lydrc is another PDK), then runs met_min_ca_density.lydrc on the signoff GDS if it reads $input
# (smoke run). 2. Dry run of the known_benign additions with the audit_pins_and_logs.sh classifier fixed to use the
# full message line (prepare_audit_fixes.sh matched on the first 160 characters only).
cd $HOME/mnist_cnn_asic
O=$HOME/scratch/s1580; RUNS=$HOME/scratch/p51/tree/pnr/openlane/runs; RD=$RUNS/p63_19ns_eco; GDS=$RD/final/gds/mnist_cnn_top.gds
[ -e $O ] && { echo "STOP: $O exists"; exit 1; }
[ "$(sha256sum $HOME/scratch/s1579.sh | cut -c1-16)" = c60631590de11c7d ] || { echo "STOP: s1579.sh changed"; exit 1; }
[ "$(sha256sum $GDS | cut -c1-16)" = eb52d9123cbb14a0 ] || { echo "STOP: GDS is not the signoff GDS"; exit 1; }
KD=$(ls -d $HOME/OpenLane/pdks/volare/sky130/versions/0fe599b2*/sky130A/libs.tech/klayout/drc 2>/dev/null | head -n 1)
DK=$KD/met_min_ca_density.lydrc
[ -s "$DK" ] || { echo "FAIL: missing $DK"; exit 1; }
mkdir -p $O; cp $HOME/scratch/s1580.sh $O/
cat > $O/logs2.py <<'EOF_PY'
# audit_density_and_logs.sh (logs.py of audit_pins_and_logs with one fix: classify on the full first line, not the first 160 characters): every unique WARNING / ERROR message across the p51_19ns run (flow up to detailed routing,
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
    if k not in msgs: msgs[k] = [0, txt.strip(), set()]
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
cat > $O/kb_add2.txt <<'EOF_KB'
# Added 2026-10-13 (signoff audit of p63_19ns_eco: audit_metrics_reports-audit_density_and_logs).
# Magic reading the OpenRAM SRAM GDS subcells (same class as "Unknown layer/datatype in boundary"; KLayout DRC, LVS, XOR 0).
Error while reading cell "sky130_sram_1kbyte_1rw1r_8x1024_8_
ERROR\s+Error while reading cell\s+magic\.py
Error limit set:\s+Remaining errors will not be reported
Calma reading is not undoable
# Netgen and Magic read the filled netlist; fill, tap and decap cells are physical-only and have no SPICE model.
module sky130_(fd|ef)_sc_hd__(fill|tapvpwrvgnd|decap)_[0-9]+ not found
A case-insensitive file has been read and so the\s+verilog
netgen command '\w+' use fully-qualified name
# KLayout XOR skips layer 235/4 (the SRAM boundary layer) that is not in the XOR layer list; XOR count 0.
--- Skipping 235/4
# OpenLane config comment keys (_COMMENT_*), not variables.
An unknown key
# STA-1140 classed in docs/evidence/warnings_19ns_2026-10-09; OpenLane repeats it in its summary.
\[STA-1140\]
The following warnings were generated by the
# OpenLane checker summary lines for documented waivers: W-SLEW, W-LONGWIRE, W-TIEANT, LIM-11 to 18 (hybrid Magic DRC), LIM-14.
Max Slew violations
Threshold-surpassing long wires|\[Checker\.WireLength\]
has \(\d+\) output pin|\[Odb\.CheckDesignAntennaProperties\]
magic__drc_error__count not reported|\[Misc\.ReportManufacturability\]
There are \d+ unconstrained endpoints
EOF_KB
echo "== $DK (sha16 $(sha256sum $DK | cut -c1-16), $(wc -l < $DK) lines); variables: $(grep -o -E '\$[a-z_]+' $DK | sort -u | tr '\n' ' ')"
grep -v -E '^\s*$' $DK | head -n 45 | cut -c1-180
echo "== density lines in sky130A.lydrc:"; grep -n -i -E 'density' $KD/sky130A.lydrc | head -n 15 | cut -c1-180
if grep -q -F '$input' $DK; then
  t0=$(date +%s); ( timeout 1800 klayout -b -r $DK -rd input=$GDS -rd report=$O/density.xml -rd topcell=mnist_cnn_top > $O/density_stdout.txt 2>&1 < /dev/null ); rc=$?
  echo "== density deck: rc $rc, $(( $(date +%s) - t0 )) s; report items: $( [ -s $O/density.xml ] && grep -o '<item>' $O/density.xml | wc -l || echo 'no report (FAIL)')"
  grep -v -E '^\s*$' $O/density_stdout.txt | tail -n 30 | cut -c1-200
  [ -s $O/density.xml ] && grep -o -E '<category>[^<]*</category>' $O/density.xml | sort | uniq -c | head -n 20
else echo "== density deck does not read \$input; not run (see the head above)"; fi
grep -v -E '^\s*(#|$)' scripts/known_benign.txt > $O/kb_combined.txt; grep -v -E '^\s*(#|$)' $O/kb_add2.txt >> $O/kb_combined.txt
echo "== dry run: classification on full lines with known_benign + $(grep -c -v -E '^\s*(#|$)' $O/kb_add2.txt) proposed lines"
python3 $O/logs2.py $O $O/kb_combined.txt docs/WAIVERS.md docs/evidence/warnings_19ns_2026-10-09 $RUNS/p51_19ns $HOME/scratch/p63_19 $RD | grep -v -E '^== (benign|waiver|6\.6) '
echo "== outputs in $O"
