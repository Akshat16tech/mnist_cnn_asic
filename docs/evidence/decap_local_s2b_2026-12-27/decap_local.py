import collections, hashlib, os, re, sys
F = 'pnr/openlane/runs/p119_final_t1550_s2b/final/def/mnist_cnn_top.def'; O = os.path.expanduser('~/review_tmp/decap_local/'); W, H, M = 455300, 446460, 50000
if os.path.exists(O): print('REFUSE,', O, 'exists'); sys.exit(1)
t = open(F, errors='replace').read(); h = hashlib.sha256(open(F, 'rb').read()).hexdigest()[:16]
S, C, bad = [], [], []
if h != 'be593eb9765b4790': bad.append('not the DEF of record')
if not re.search(r'(?m)^UNITS DISTANCE MICRONS 1000 ;', t): bad.append('units are not 1000 per um')
for s in re.split(r'\n\s*- ', t[t.index('\nCOMPONENTS '):t.index('\nEND COMPONENTS')])[1:]:
    n, m = s.split()[:2]; p = re.search(r'\(\s*(-?\d+)\s+(-?\d+)\s*\)\s+(\w+)', s)
    if not p: bad.append(n + ' has no place'); continue
    x, y, r = int(p[1]), int(p[2]), p[3]; d = re.search(r'decap_(\d+)$', m)
    if 'sram_1kbyte' in m: S.append((n, x, y, r))
    elif d: C.append((x, y, int(d[1])))
total = sum(c[2] for c in C); k = 4.4273 / 1001636; q = 114.756 / 11
if len(S) != 11 or any(s[3] not in ('N', 'S', 'FN', 'FS') for s in S): bad.append('SRAMs %d, orientations %s' % (len(S), sorted({s[3] for s in S})))
if (len(C), total) != (103457, 1001636): bad.append('decap cells %d, sites %d' % (len(C), total))
if bad: print('REFUSE: ' + '; '.join(bad[:6])); sys.exit(1)
out = ['DEF %s, 11 SRAMs, %d decap cells, %d sites, 4.4273 nF in all; capacitance by site count; charge per SRAM and clock edge %.4f pC' % (h, len(C), total, q), '%-34s %8s %9s %10s' % ('sram, box plus 50 um', 'sites', 'nF', 'droop, mV')]; v = []
for n, x, y, r in sorted(S):
    u = sum(c for a, b, c in C if x - M <= a <= x + W + M and y - M <= b <= y + H + M); f = u * k; v.append(f); out.append('%-34s %8d %9.4f %10.2f' % (n, u, f, q / f if f else 0))
out.append('least %.4f nF, most %.4f nF, sum %.4f nF; one decap can count for two SRAMs' % (min(v), max(v), sum(v))); out.append('hand estimate: the local decap alone supplies the charge, no grid and no package')
os.makedirs(O); open(O + 'decap_per_sram.txt', 'w').write('\n'.join(out) + '\n'); print('\n'.join(out))
