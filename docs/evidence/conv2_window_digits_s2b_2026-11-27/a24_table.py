import sys, hashlib, re
B, R, T, out = sys.argv[1:5]
runs = [(3, 0), (2, 1), (1, 2), (4, 4), (8, 5), (11, 6), (61, 8)]
vsha = {}
for l in open(B + '/vcd_sha.txt'):
    m = re.match(r'img (\d+) vcd sha16 (\w+) bytes (\d+)', l)
    if m:
        vsha[int(m.group(1))] = (m.group(2), m.group(3))
tl = [l.rstrip() for l in open(T) if re.search(r'read_lib|corner|liberty|\.lib|set_power|read_spef|read_vcd', l)]
rows = []
for n, g in runs:
    p = '%s/%s_img%d_conv2/pw.log' % (B, R, n)
    t = open(p).read()
    s = t[t.index('BEGIN_VCD'):]
    grp = {}
    for l in s.splitlines():
        f = l.split()
        if f and f[0] in ('Sequential', 'Combinational', 'Clock', 'Macro', 'Pad', 'Total') and len(f) >= 5:
            if f[0] not in grp:
                grp[f[0]] = [float(x) for x in f[1:5]]
    assert 'Total' in grp and 'Macro' in grp, p
    rows.append((n, g, grp, hashlib.sha256(t.encode()).hexdigest()[:16], 'TCL DONE' in t))
mw = lambda w: w * 1e3
tot = [mw(r[2]['Total'][3]) for r in rows]
mac = [mw(r[2]['Macro'][3]) for r in rows]
rest = [a - b for a, b in zip(tot, mac)]
sp = lambda v: (max(v) - min(v)) / min(v) * 100
L = []
L.append('# A24: conv2-window power per digit, s2b')
L.append('')
L.append('Each row is OpenSTA report_power on one 2,000-clock VCD window inside conv2 (dump on at clock 206,285), from an SDF max_ss gate-level run of one MNIST image. Power corner and inputs, as pw_template.tcl loads them:')
L.append('')
for x in tl:
    L.append('    ' + x.strip())
L.append('')
L.append('These are conv2-window powers, not energy per inference. The per-inference figure is the phase-weighted 221.77 uJ of activity_power_s2b.')
L.append('')
L.append('| image | digit | sequential mW | combinational mW | clock mW | macro (SRAM) mW | total mW | total minus macro mW | pw.log sha16 | VCD sha16 |')
L.append('|---|---|---|---|---|---|---|---|---|---|')
for (n, g, grp, h, ok), a, b, c in zip(rows, tot, mac, rest):
    L.append('| %d | %d | %.4f | %.4f | %.4f | %.4f | %.4f | %.4f | %s | %s |' % (n, g, mw(grp['Sequential'][3]), mw(grp['Combinational'][3]), mw(grp['Clock'][3]), b, a, c, h, vsha.get(n, ('missing',))[0]))
L.append('')
L.append('Total: %.4f to %.4f mW, spread %.2f%% over the 7 digits.' % (min(tot), max(tot), sp(tot)))
L.append('Macro (SRAM): %.4f to %.4f mW, spread %.3f%%. The SRAM liberty charges internal power on every clock edge, so this term is set by the clock, not by the digit.' % (min(mac), max(mac), sp(mac)))
L.append('Total minus macro: %.4f to %.4f mW, spread %.2f%%. This is the part that depends on the image.' % (min(rest), max(rest), sp(rest)))
L.append('All 7 pw.log have TCL DONE: %s. VCD sha16 lines found: %d of 7.' % (all(r[4] for r in rows), sum(1 for r in rows if r[0] in vsha)))
open(out, 'w').write('\n'.join(L) + '\n')
print('\n'.join(L))
