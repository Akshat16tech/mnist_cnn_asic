"""Per-check status from an ABC 'print_status -s' list (i=0 SAT, 1 UNSAT, -1 UNDEC).
Usage: stat14.py abc.log checks.tsv TAG  -> prints a summary, writes sat_TAG.tsv and undec_TAG.tsv, last line VERDICT"""
import re, sys, collections
log, cks, tag = sys.argv[1:4]
ck = dict(l.rstrip('\n').split('\t', 1) for l in open(cks))
st = {}
for line in open(log, errors='replace'):
    pairs = re.findall(r'(?:^|\s)(\d+)=(-?1|0)(?=\s|$)', line)
    if len(pairs) > 3: st.update((int(i), int(s)) for i, s in pairs)
if len(st) != len(ck): print('status entries %d for %d checks: no per-check list' % (len(st), len(ck))); print('VERDICT NOLIST'); sys.exit(0)
sat = sorted(i for i, s in st.items() if s == 0); und = sorted(i for i, s in st.items() if s == -1)
print('checks %d: SAT %d, UNSAT %d, UNDEC %d' % (len(st), len(sat), len(st) - len(sat) - len(und), len(und)))
def reg(d):
    m = re.match(r'D of \S+ \((.*?)\) vs', d)
    return re.sub(r'\[\d+\]$', '', m.group(1)) if m else re.sub(r'\[\d+\]', '', d)
for name, lst in (('SAT', sat), ('UNDEC', und)):
    with open('%s_%s.tsv' % (name.lower(), tag), 'w') as f:
        for i in lst: f.write('%d\t%s\n' % (i, ck[str(i)]))
    if lst: print('%s by register: %s' % (name, ' | '.join('%d %s' % (n, r) for r, n in collections.Counter(reg(ck[str(i)]) for i in lst).most_common(25))))
print('VERDICT %s' % ('SAT' if sat else ('UNDEC' if und else 'UNSAT')))
