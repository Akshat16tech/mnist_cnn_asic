import sys
src, dst, k = sys.argv[1], sys.argv[2], float(sys.argv[3])
sec = None
n = 0
fo = open(dst, 'w')
for l in open(src, errors='replace'):
    w = l.split()
    if w[:1] == ['*D_NET'] and len(w) >= 3:
        w[2] = '%.6g' % (float(w[2]) * k)
        l = ' '.join(w) + '\n'
        sec = None
    elif w[:1] == ['*CAP']:
        sec = 'cap'
    elif w[:1] and w[0].startswith('*') and w[0] not in ('*CAP',) and not w[0][1:].isdigit():
        sec = None
    elif sec == 'cap' and len(w) in (3, 4) and w[0].isdigit():
        w[-1] = '%.6g' % (float(w[-1]) * k)
        l = ' '.join(w) + '\n'
        n += 1
    fo.write(l)
fo.close()
print('cap entries scaled', n, 'factor', k)
