import sys, re, collections
def load(p):
    comps = {}
    nets = {}
    sec = None
    cur = None
    buf = []
    for l in open(p, errors='replace'):
        w = l.split()
        if not w:
            continue
        if w[0] in ('COMPONENTS', 'NETS', 'SPECIALNETS') and len(w) > 1 and w[-1] == ';':
            sec = w[0]
            continue
        if w[0] == 'END' and len(w) > 1 and w[1] in ('COMPONENTS', 'NETS', 'SPECIALNETS'):
            sec = None
            continue
        if sec in ('COMPONENTS', 'NETS'):
            if w[0] == '-':
                cur = w[1]
                buf = []
            buf.extend(w)
            if buf and buf[-1].endswith(';'):
                s = ' '.join(buf)
                if sec == 'COMPONENTS':
                    comps[cur] = s
                else:
                    nets[cur] = s
                cur = None
                buf = []
    return comps, nets
ca, na = load(sys.argv[1])
cb, nb = load(sys.argv[2])
def show(title, items, n=1000000):
    items = sorted(items)
    print('%s: %d' % (title, len(items)))
    for x in items[:n]:
        print('   ' + x)
show('components only in A', set(ca) - set(cb))
show('components only in B', set(cb) - set(ca))
show('components changed', [k for k in set(ca) & set(cb) if ca[k] != cb[k]])
show('nets only in A', set(na) - set(nb))
show('nets only in B', set(nb) - set(na))
ch = [k for k in set(na) & set(nb) if na[k] != nb[k]]
show('nets changed', ch)
print('components A %d B %d, nets A %d B %d' % (len(ca), len(cb), len(na), len(nb)))
