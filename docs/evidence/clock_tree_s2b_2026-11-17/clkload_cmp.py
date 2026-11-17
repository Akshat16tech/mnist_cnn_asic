import sys, re, glob, collections
CTS, FDEF, LIB = sys.argv[1:4]
d = sorted(glob.glob(CTS + '/*.def'))
if not d: print('no DEF in CTS step:', sorted(glob.glob(CTS + '/*'))[:8]); sys.exit()
def comps(f):
    t = open(f).read(); c = t[t.index('\nCOMPONENTS'):t.index('END COMPONENTS')]
    return {m.group(1): m.group(2) for m in re.finditer(r'-\s+(\S+)\s+(\S+)\s', c)}
a, b = comps(d[0]), comps(FDEF); lib = open(LIB).read()
def cap(m):
    k = lib.find('cell ("%s")' % m)
    if k < 0: return None
    j = lib.find('pin ("A")', k); return float(re.search(r'capacitance\s*:\s*([0-9.eE+-]+)', lib[j:j + 2000]).group(1))
L = sorted(k for k in b if k.startswith('clkload'))
ch = [(k, a.get(k, 'ABSENT'), b[k]) for k in L if not a.get(k) == b[k]]
ca = sum(cap(a[k]) or 0 for k in L if k in a); cb = sum(cap(b[k]) or 0 for k in L)
print('CTS DEF %s: clkload at CTS %d, final %d, master changed %d' % (d[0].split('/')[-1], sum(1 for k in a if k.startswith('clkload')), len(L), len(ch)))
print('Input cap of all clkload cells: at CTS %.5f pF, final %.5f pF, delta %+.5f pF' % (ca, cb, cb - ca))
print('Changes (first 30):', '; '.join('%s %s->%s' % (k, x.replace('sky130_fd_sc_hd__', ''), y.replace('sky130_fd_sc_hd__', '')) for k, x, y in ch[:30]))
