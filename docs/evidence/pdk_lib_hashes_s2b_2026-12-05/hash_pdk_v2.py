# Hashes and compares the PDK files the s2b signoff read. usage: python3 hash_pdk_v2.py OUT_FOLDER PDKS_DIR RUN_DIR
import collections, hashlib, json, os, re, subprocess, sys
F, PDKS, R = sys.argv[1], sys.argv[2], sys.argv[3]
VA, VB = '0fe599b2afb6708d281543108caf8310912f54af', '78b7bc32ddb4b6f14f76883c2e2dc5b5de9d1cbc'
REL = ['sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ss_100C_1v60.lib',
       'sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__tt_025C_1v80.lib',
       'sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ff_n40C_1v95.lib',
       'sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib',
       'sky130A/libs.ref/sky130_sram_macros/lef/sky130_sram_1kbyte_1rw1r_8x1024_8.lef']
TABLES = {'cell_rise', 'cell_fall', 'rise_transition', 'fall_transition', 'rise_constraint', 'fall_constraint'}
TOK = re.compile(r'(\w+)\s*\([^(){}]*\)\s*(\{)?|\{|\}')
def p(v, r): return os.path.join(PDKS, 'volare/sky130/versions', v, r)
def h(f, a): return hashlib.new(a, open(f, 'rb').read()).hexdigest()
def groups(f):
    # per line: set of group names enclosing the line or opened on it; comments removed first
    t = re.sub(r'/\*.*?\*/', lambda m: '\n' * m.group(0).count('\n'), open(f, errors='replace').read(), flags=re.S)
    st, out, pend = [], [None], None
    for line in t.split('\n'):
        names = set(st)
        for m in TOK.finditer(line):
            if m.group(0) == '}':
                if not st: sys.exit('STOP: unbalanced braces in ' + f)
                st.pop()
            elif m.group(1) and not m.group(2):
                pend = m.group(1)
            else:
                n = m.group(1) or pend
                if not n: sys.exit('STOP: unnamed group in ' + f)
                st.append(n); names.add(n); pend = None
        out.append(names)
    if st: sys.exit('STOP: unbalanced braces in ' + f)
    return out
def compare(a, b):
    nums = subprocess.run(['diff', '--unchanged-line-format=', '--old-line-format=<%dn\n', '--new-line-format=>%dn\n', a, b], capture_output=True, text=True).stdout.split()
    hunks = sum(1 for l in subprocess.run(['diff', a, b], capture_output=True, text=True).stdout.split('\n') if l[:1].isdigit())
    ga, gb = groups(a), groups(b)
    la, lb = open(a, errors='replace').read().split('\n'), open(b, errors='replace').read().split('\n')
    ia = [int(x[1:]) for x in nums if x[0] == '<']; ib = [int(x[1:]) for x in nums if x[0] == '>']
    def ccsn(g): return any(n.startswith('ccsn_') for n in g)
    def table(g): return bool(g & TABLES)
    def words(idx, lines, g):
        c = collections.Counter()
        for i in idx:
            if not ccsn(g[i]):
                m = re.match(r'\s*([\w\]\[.]+|[{}])', lines[i - 1]); c[m.group(1) if m else '(blank)'] += 1
        return ', '.join('%s %d' % kv for kv in sorted(c.items(), key=lambda kv: (-kv[1], kv[0]))[:6]) or 'none'
    return dict(hunks=hunks, na=len(ia), nb=len(ib), ca=sum(ccsn(ga[i]) for i in ia), cb=sum(ccsn(gb[i]) for i in ib),
                ta=sum(table(ga[i]) for i in ia), tb=sum(table(gb[i]) for i in ib), wa=words(ia, la, ga), wb=words(ib, lb, gb))
d = json.load(open(os.path.join(R, 'resolved.json')))
libs = [x for v in d['LIB'].values() for x in v]
if VA not in d['PDK_ROOT'] or not libs or any(VA not in x for x in libs): sys.exit('STOP: resolved.json does not point at ' + VA)
link = os.path.realpath(os.path.join(PDKS, 'sky130A'))
rows = ['file\tversion\tmd5\tsha256\tmd5_in_%s\tsame_bytes' % VB[:8]]
for r in REL:
    a, b = p(VA, r), p(VB, r)
    rows.append('\t'.join([r, VA[:8], h(a, 'md5'), h(a, 'sha256'), h(b, 'md5'), 'yes' if h(a, 'sha256') == h(b, 'sha256') else 'no']))
open(os.path.join(F, 'hashes.tsv'), 'w').write('\n'.join(rows) + '\n')
A8, B8 = VA[:8], VB[:8]
facts = ['The signoff run p119_final_t1550_s2b resolves PDK_ROOT to volare version %s, and all %d LIB paths sit under it | source: %s/resolved.json, keys PDK_ROOT and LIB (run folder, not committed)' % (VA, len(libs), R),
         'The sky130A symlink in the OpenLane pdks folder points to volare version %s | source: readlink of that symlink when this folder was made' % (VB if VB in link else os.path.basename(os.path.dirname(link))),
         'hashes.tsv rows 2 to 6 hold md5 and sha256 of the 3 standard-cell liberties, the SRAM TT liberty and the SRAM LEF in version %s, with the md5 of the same file in %s | source: hash_pdk_v2.py' % (A8, B8)]
for r in REL[:3]:
    n = os.path.basename(r); c = compare(p(VA, r), p(VB, r))
    facts.append('%s: %d diff hunks; %d lines only in %s, %d lines only in %s | source: diff of the two files, counted by hash_pdk_v2.py' % (n, c['hunks'], c['na'], A8, c['nb'], B8))
    facts.append('%s: lines inside a ccsn_* group, counted by group nesting: %d of the %d lines only in %s, %d of the %d lines only in %s | source: hash_pdk_v2.py' % (n, c['ca'], c['na'], A8, c['cb'], c['nb'], B8))
    facts.append('%s: lines outside ccsn_* groups, by first word: only in %s: %s; only in %s: %s | source: hash_pdk_v2.py' % (n, A8, c['wa'], B8, c['wb']))
    facts.append('%s: differing lines inside cell_rise, cell_fall, rise_transition, fall_transition, rise_constraint or fall_constraint groups, index and values lines included: %d only in %s, %d only in %s | source: hash_pdk_v2.py' % (n, c['ta'], A8, c['tb'], B8))
    if c['ta'] == 0 and c['tb'] == 0:
        facts.append('%s: no delay, transition or constraint table differs between %s and %s | source: the line above' % (n, A8, B8))
facts.append('The SRAM TT liberty and the SRAM LEF have the same bytes in both versions: %s and %s | source: hashes.tsv rows 5 and 6' % (rows[4].split('\t')[-1], rows[5].split('\t')[-1]))
facts.append('docs/figures/checks/check_slack_s2b.txt lines 221 to 224, check_floorplan_s2b.txt line 189 and check_ir_s2b.txt line 51 hash files read through the sky130A symlink (%s) | source: those lines' % B8)
open(os.path.join(F, 'facts.txt'), 'w').write('\n'.join(facts) + '\n')
print('\n'.join(rows)); print('\n'.join(facts))
