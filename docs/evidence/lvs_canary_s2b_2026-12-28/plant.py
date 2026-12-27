import re, sys
src, kind, out = sys.argv[1:4]
L = open(src, errors='surrogateescape').read().split('\n')
c = [i for i, l in enumerate(L) if re.match(r'Xhold\d+ .*\S*dlygate4sd3_1\s*$', l)]
c = [i for i in c if L[i].startswith('Xhold340 ')] or c
if not c: print('no hold cell on one line'); sys.exit(1)
i = c[0]; f = L[i].split(); vdd = [k for k in range(1, len(f) - 1) if f[k] == 'VDD']; sig = [k for k in range(1, len(f) - 1) if f[k] not in ('VDD', 'VSS')]
if not vdd or len(sig) < 2: print('unexpected pins: ' + L[i]); sys.exit(1)
if kind == 'short':
    a, b = f[sig[0]], f[sig[-1]]; M = [''.join(b if t == a else t for t in re.split(r'(\s+)', l)) if a in l else l for l in L]; say = 'net %s joined to %s' % (a, b)
else:
    k, v = {'open': (sig[0], 'canary_open'), 'wrong_rail': (vdd[-1], 'VSS'), 'supply_open': (vdd[-1], 'canary_vdd_open')}[kind]
    say = '%s pin %d: %s is now %s' % (f[0], k, f[k], v); f[k] = v; M = list(L); M[i] = ' '.join(f)
n = sum(x != y for x, y in zip(L, M))
open(out, 'w', errors='surrogateescape').write('\n'.join(M)); print('%s, %d lines changed' % (say, n)); sys.exit(0 if n else 1)
