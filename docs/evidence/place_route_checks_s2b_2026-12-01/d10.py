"""D10: share of met4 and met5 routing tracks covered by the PDN straps.
A track counts as blocked when its centre line lies within a strap plus the
layer's minimum spacing on each side (spacing from the technology LEF).
Only straps longer than 500 um are counted (full straps, not stubs).
usage: d10.py DEF TLEF"""
import sys, re
defp, tlef = sys.argv[1:3]
t = open(defp).read(); u = int(re.search(r'UNITS DISTANCE MICRONS (\d+)', t).group(1))
tl = '\n' + open(tlef).read()
sp = {}
for m in re.finditer(r'\nLAYER (\S+)(.*?)\nEND \1\b', tl, re.S):
    s = re.search(r'\n\s*SPACING\s+([\d.]+)\s*;', m.group(2))
    if s:
        sp[m.group(1)] = float(s.group(1))
sn = t[t.index('\nSPECIALNETS'):t.index('END SPECIALNETS')]
tr = {(d, lay): (d, int(st) / u, int(n), int(stp) / u) for d, st, n, stp, lay in re.findall(r'\nTRACKS (X|Y) (-?\d+) DO (\d+) STEP (\d+) LAYER (\S+)', t)}
for lay, vert in (('met4', True), ('met5', False)):
    iv = []
    for net in ('VDD', 'VSS'):
        b = re.search(r'-\s+%s\b(.*?);' % net, sn, re.S).group(1)
        for w, x0, y0, x1, y1 in re.findall(r'%s\s+(\d+)\s+(?:\+\s+SHAPE\s+\w+\s+)?\(\s*(-?\d+)\s+(-?\d+)\s*\)\s*\(\s*(\*|-?\d+)\s+(\*|-?\d+)\s*\)' % lay, b):
            x0, y0 = int(x0), int(y0); x1 = x0 if x1 == '*' else int(x1); y1 = y0 if y1 == '*' else int(y1)
            ln = abs(y1 - y0) if vert else abs(x1 - x0)
            if ln > 500 * u and ((vert and x0 == x1) or ((not vert) and y0 == y1)):
                c = (x0 if vert else y0) / u; hw = int(w) / u / 2
                iv.append((c - hw - sp.get(lay, 0), c + hw + sp.get(lay, 0), int(w) / u))
    d, st, n, stp = tr[('X' if vert else 'Y', lay)]
    tracks = [st + k * stp for k in range(n)]
    blocked = sum(1 for x in tracks if any(a <= x <= b for a, b, w in iv))
    ws = sorted(set(w for a, b, w in iv))
    print('%s: tracks %s from %.3f step %.3f count %d; full straps %d, widths %s um, spacing %.3f um; tracks blocked %d = %.2f %%' % (lay, d, st, stp, n, len(iv), ws, sp.get(lay, 0), blocked, 100 * blocked / n))
