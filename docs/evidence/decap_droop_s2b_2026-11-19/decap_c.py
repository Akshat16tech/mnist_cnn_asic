import re, sys
masters, fdsp, efsp, ncard, pcard, droop = sys.argv[1:7]
cnt = {}
for line in open(masters):
    f = line.split()
    if len(f) == 2 and 'decap' in f[1]:
        cnt[f[1]] = int(f[0])
def num(s):
    m = re.match(r'([\d.eE+-]+)(u?)$', s)
    return float(m.group(1)) * (1e-6 if m.group(2) == 'u' else 1.0)
def devs(path, cell):
    t = open(path).read()
    m = re.search(r'\.subckt ' + re.escape(cell) + r' .*?\n(.*?)\.ends', t, re.S | re.I)
    out = []
    for l in m.group(1).splitlines():
        if l.startswith('X'):
            dv = l.split()[5]
            w = num(re.search(r'\bw=(\S+)', l).group(1))
            ln = num(re.search(r'\bl=(\S+)', l).group(1))
            out.append((dv, w, ln))
    return out
def card(path):
    t = open(path).read()
    tox = set(re.findall(r'toxe\s*=\s*\{?\s*([\d.]+e-0?9)', t))
    eps = set(re.findall(r'epsrox\s*=\s*([\d.]+)', t))
    assert len(tox) == 1 and len(eps) == 1
    return float(tox.pop()), float(eps.pop())
tn, en = card(ncard)
tp, ep = card(pcard)
e0 = 8.8541878128e-12
cn = e0 * en / tn * 1e-12
cp = e0 * ep / tp * 1e-12
print('toxe_n %.4g epsrox_n %g toxe_p %.4g epsrox_p %g' % (tn, en, tp, ep))
print('cox_n_fF_per_um2 %.4f cox_p_fF_per_um2 %.4f' % (cn * 1e15, cp * 1e15))
an = ap = 0.0
tot = 0
for c in sorted(cnt):
    path = efsp if c.startswith('sky130_ef_') else fdsp
    a_n = a_p = 0.0
    for dv, w, ln in devs(path, c):
        if 'nfet' in dv:
            a_n += w * ln
        else:
            a_p += w * ln
    n = cnt[c]
    tot += n
    an += n * a_n
    ap += n * a_p
    print('%-28s %6d n_um2 %.4f p_um2 %.4f' % (c, n, a_n, a_p))
C = an * cn + ap * cp
print('decaps %d area_n_um2 %.1f area_p_um2 %.1f area_mm2 %.4f' % (tot, an, ap, (an + ap) / 1e6))
print('C_n_nF %.4f C_p_nF %.4f C_nF %.4f' % (an * cn * 1e9, ap * cp * 1e9, C * 1e9))
q = float(re.search(r'charge_pC ([\d.]+)', open(droop).read()).group(1))
print('charge_pC %.3f droop_mV_decap_only %.2f' % (q, q * 1e-12 / C * 1e3))
