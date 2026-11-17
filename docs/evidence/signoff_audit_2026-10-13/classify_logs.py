# logs.py of audit_pins_and_logs.sh with one fix (classify on the full first line, not the first 160 characters): every unique WARNING / ERROR message across the p51_19ns run (flow up to detailed routing,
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
