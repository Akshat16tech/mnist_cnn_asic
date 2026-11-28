import json, os, re, sys, hashlib
a, b = sys.argv[1:3]
ext = ('.odb', '.def', '.nl.v', '.pnl.v', '.spef', '.sdf')
def h(p):
    m = hashlib.sha256()
    with open(p, 'rb') as f:
        for c in iter(lambda: f.read(1 << 20), b''):
            m.update(c)
    return m.hexdigest()[:16]
def files(r):
    out = {}
    for root, _, fs in os.walk(r):
        for f in fs:
            if f.endswith(ext):
                p = os.path.join(root, f); out[os.path.relpath(p, r)] = p
    return out
last = None
for d in sorted(x for x in os.listdir(b) if x[:2].isdigit()):
    pa, pb = os.path.join(a, d), os.path.join(b, d)
    sa, sb = os.path.join(pa, 'state_out.json'), os.path.join(pb, 'state_out.json')
    if not os.path.isfile(sb):
        print(d, 'no state_out (not finished)'); continue
    if not os.path.isfile(sa):
        print(d, 'record has no state_out'); continue
    ma = json.load(open(sa)).get('metrics', {}); mb = json.load(open(sb)).get('metrics', {})
    dk = sorted(k for k in set(ma) | set(mb) if ma.get(k) != mb.get(k))
    fa, fb = files(pa), files(pb)
    df = sorted(k for k in fa if k in fb and h(fa[k]) != h(fb[k])); sm = sum(1 for k in fa if k in fb) - len(df)
    print('%s metrics %d of %d differ; files same %d differ %d unpaired %d %s' % (d, len(dk), len(set(ma) | set(mb)), sm, len(df), len(set(fa) ^ set(fb)), ' '.join(df[:3])))
    for k in dk[:4]:
        print('   ', k, 'rec', ma.get(k), 'new', mb.get(k))
    last = (ma, mb, d)
if last:
    ma, mb, d = last; k = re.compile(r'lvs|drc_error|antenna__violating|timing__(setup|hold)__(ws|tns)')
    print('== key metrics at', d)
    for x in sorted(set(ma) | set(mb)):
        if k.search(x):
            print('%-5s %s rec=%s new=%s' % ('same' if ma.get(x) == mb.get(x) else 'DIFF', x, ma.get(x), mb.get(x)))
