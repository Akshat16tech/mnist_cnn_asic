import sys, re, collections
log, final, step36 = sys.argv[1], sys.argv[2], sys.argv[3]
def qmap(p):
    txt = open(p, errors='replace').read()
    q = {}
    for m in re.finditer(r'^\s*(sky130\S+)\s+(\\\S+|\S+)\s*\((.*?)\);', txt, re.S | re.M):
        mm = re.search(r'\.Q\s*\(\s*(\\\S+|[^\s()]+)\s*\)', m.group(3))
        if mm:
            q[m.group(2).lstrip('\\')] = mm.group(1).lstrip('\\')
    return q, set(re.findall(r'^\s*sky130\S+\s+(hold\d+)\s', txt, re.M))
q, _ = qmap(final)
_, h36 = qmap(step36)
def blk(n):
    if '.' in n and not n.startswith('_'):
        return n.split('.')[0]
    return 'unnamed'
def ecls(ep):
    if '/' not in ep:
        return 'output port', ''
    inst, pin = ep.rsplit('/', 1)
    if 'u_sram' in inst:
        return 'sram ' + re.sub(r'\[\d+\]$', '', pin), inst.split('.')[0]
    return 'flop ' + pin, blk(q.get(inst, ''))
def scls(sp):
    if '/' not in sp:
        return 'input port'
    inst = sp.rsplit('/', 1)[0]
    return 'sram dout' if 'u_sram' in inst else 'flop'
def band(s):
    for b in (0.25, 0.5, 1.0, 2.0):
        if s < b:
            return '< %.2f' % b
    return '>= 2.00'
rows = []
for l in open(log, errors='replace'):
    w = l.split()
    if w[:1] == ['H'] and len(w) == 5:
        rows.append((w[1], float(w[2]), w[3], w[4]))
print('hold cells with a path', len(rows), '| unique endpoints', len(set(r[3] for r in rows)), '| min slack %.4f' % min(r[1] for r in rows))
for title, key in (('by step and slack band', lambda r: ('post-CTS' if r[0] in h36 else 'post-GRT', band(r[1]))),
                   ('by start and endpoint class', lambda r: (scls(r[2]), ecls(r[3])[0])),
                   ('by capturing block', lambda r: (ecls(r[3])[1] or '-',))):
    c = collections.Counter(key(r) for r in rows)
    print('== ' + title)
    for k, v in sorted(c.items(), key=lambda x: (-x[1], x[0])):
        print('%6d  %s' % (v, ' | '.join(k)))
