# Apply a name map to the final netlist and SDFs and compare with the renamed copies used in simulation.
# usage: python3 ren_check.py MAP.tsv FINAL_NL REN_NL [FINAL_SDF REN_SDF ...]
import re, sys, hashlib
mp = [l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if l.strip()]
mp = [(a.strip(), b.strip()) for a, b in (x if len(x) == 2 else re.split(r'\s+', '\t'.join(x).strip(), 1) for x in mp)]
mp.sort(key=lambda p: -len(p[0]))
def sha(b): return hashlib.sha256(b).hexdigest()[:16]
def first_diff(a, b):
    la, lb = a.split(b'\n'), b.split(b'\n')
    for i, (x, y) in enumerate(zip(la, lb)):
        if x != y: return i + 1, x[:150], y[:150]
    return min(len(la), len(lb)), b'(length)', b'(length)'
def nl(t):
    for old, new in mp:
        t = re.sub(re.escape('\\' + old) + r'(?=\s)', new, t)
    return t
def sdf(t):
    for old, new in mp:
        esc = re.sub(r'([.\[\]])', r'\\\1', old)
        t = re.sub(re.escape(esc) + r'(?![\w\\])', new, t)
    return t
pairs = [(sys.argv[2], sys.argv[3], nl)] + [(sys.argv[i], sys.argv[i + 1], sdf) for i in range(4, len(sys.argv), 2)]
for src, ren, fn in pairs:
    out = fn(open(src, encoding='latin-1').read()).encode('latin-1'); ref = open(ren, 'rb').read()
    ok = out == ref
    print('%s final %s -> applied %s, sim copy %s, identical %s' % (src.split('/')[-1], sha(open(src, 'rb').read()), sha(out), sha(ref), ok))
    if not ok: print('  first difference at line %d:\n   applied %s\n   copy    %s' % first_diff(out, ref))
