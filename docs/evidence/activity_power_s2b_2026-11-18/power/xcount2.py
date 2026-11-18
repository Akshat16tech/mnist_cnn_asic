import sys, collections
ids = {}; scope = []; hdr = True; xv = collections.Counter()
for l in open(sys.argv[1], errors='replace'):
    if hdr:
        w = l.split()
        if w[:1] == ['$scope']: scope.append(w[2])
        elif w[:1] == ['$upscope']: scope.pop()
        elif w[:1] == ['$var']: ids.setdefault(w[3], '.'.join(scope[1:]) + '.' + w[4])
        elif w[:1] == ['$enddefinitions']: hdr = False
        continue
    if l[:1] in ('x', 'z') and len(l) > 2: xv[l[1:].strip()] += 1
    elif l[:1] == 'b' and len(l.split()) > 1 and ('x' in l.split()[0] or 'z' in l.split()[0]): xv[l.split()[1]] += 1
print('signals %d, with x/z inside the window %d' % (len(ids), len(xv)))
for k, n in xv.most_common(8): print('   %6d %s' % (n, ids.get(k, k)))
