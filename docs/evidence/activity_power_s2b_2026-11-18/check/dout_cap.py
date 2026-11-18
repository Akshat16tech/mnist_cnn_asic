import sys, re
nl, spef = sys.argv[1], sys.argv[2]
txt = open(nl, errors='replace').read()
nets = []
for m in re.finditer(r'sky130_sram_1kbyte\S*\s+(\S+)\s*\((.*?)\);', txt, re.S):
    body = m.group(2)
    for port in ('dout0', 'dout1'):
        p = re.search(r'\.' + port + r'\s*\((.*?)\)\s*[,)]?\s*(?=\.|$)', body, re.S)
        if not p:
            continue
        s = p.group(1).strip().strip('{}')
        for t in s.split(','):
            t = t.strip()
            if t:
                nets.append(t)
def norm(s):
    return s.replace('\\', '').strip()
want = set(norm(n) for n in nets)
print('dout nets in netlist', len(nets), 'unique', len(want))
unit = 1.0
names = {}
cap = {}
for l in open(spef, errors='replace'):
    if l.startswith('*C_UNIT'):
        w = l.split()
        unit = float(w[1]) * {'PF': 1e-12, 'FF': 1e-15}[w[2].upper()]
    elif l.startswith('*') and len(l) > 1 and l[1].isdigit():
        w = l.split()
        if len(w) == 2:
            names[w[0]] = norm(w[1])
    elif l.startswith('*D_NET'):
        w = l.split()
        n = names.get(w[1], norm(w[1]))
        if n in want:
            cap[n] = float(w[2]) * unit
print('matched in SPEF', len(cap))
if cap:
    tot = sum(cap.values())
    f = 1 / 15.5e-9
    v = 1.8
    print('total cap %.3f pF, max net %.1f fF' % (tot * 1e12, max(cap.values()) * 1e15))
    for a in (1.0, 0.5, 0.25):
        p = 0.5 * tot * v * v * f * a
        print('switching at %.2f transitions per clock: %.4f mW, %.3f uJ over 347627 clocks' % (a, p * 1e3, p * 347627 * 15.5e-9 * 1e6))
