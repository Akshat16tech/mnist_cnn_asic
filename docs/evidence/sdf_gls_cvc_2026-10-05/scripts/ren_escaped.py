"""Rename every escaped instance name of a netlist to a plain identifier, in a netlist copy and in
SDF copies. OSS-CVC rejects SDF references like  u_a\.b\[0\]\.u_s.addr1[5]  (escaped instance plus
bit-selected port) and then drops every SDF entry after the error.
Usage: ren_escaped.py netlist.v out_netlist.v map.tsv in1.sdf:out1.sdf [in2.sdf:out2.sdf ...]"""
import re, sys
nl, nl_out, map_out = sys.argv[1:4]
t = open(nl).read()
names = sorted(set(re.findall(r'(?m)^\s*\w+\s+\\(\S+)\s+\(', t)))
words = set(re.findall(r'\b\w+\b', t))
m = {}
for n in names:
    p = re.sub(r'\W', '_', n)
    while p in words or p in m.values(): p += '_r'
    m[n] = p
for n, p in m.items():
    t, k = re.subn(r'\\' + re.escape(n) + r'(?=\s)', p, t)
    assert k >= 1, n
open(nl_out, 'w').write(t)
open(map_out, 'w').write(''.join('%s\t%s\n' % kv for kv in m.items()))
print('netlist: %d escaped instance names renamed' % len(m))
for pair in sys.argv[4:]:
    a, b = pair.split(':')
    s = open(a).read(); total = 0
    for n, p in m.items():
        esc = re.sub(r'([^A-Za-z0-9_])', r'\\\1', n)
        s, k = re.subn(re.escape(esc) + r'(?=[\s.)])', p, s); total += k
    open(b, 'w').write(s)
    print('%s: %d references renamed; backslashes left: %d' % (b.split('/')[-1], total, s.count('\\')))
