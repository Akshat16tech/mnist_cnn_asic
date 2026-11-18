import sys, re, collections
log, nl = sys.argv[1], sys.argv[2]
txt = open(nl, errors='replace').read()
OUTP = {'X', 'Y', 'Q', 'Q_N', 'HI', 'LO'}
onet = {}
master = {}
for m in re.finditer(r'^\s*(sky130\S+)\s+(\\\S+|\S+)\s*\((.*?)\);', txt, re.S | re.M):
    inst = m.group(2).lstrip('\\')
    master[inst] = m.group(1)
    for pin, net in re.findall(r'\.(\w+)\s*\(\s*(\\\S+|[^\s(){}]+)\s*\)', m.group(3)):
        if pin in OUTP:
            onet[inst] = net.lstrip('\\')
def group(inst):
    if 'u_sram' in inst:
        return 'sram' if 'sram' in master.get(inst, '') else 'tie cells'
    m = re.match(r'clkbuf_(\d+)_', inst)
    if m:
        return 'clock tree level %s' % m.group(1)
    if inst.startswith('clkbuf_leaf_'):
        return 'clock tree leaf'
    if inst.startswith('clkload'):
        return 'clock load cells'
    m = re.match(r'(fanout|wire|hold|input|output|max_cap|max_length|rebuffer|split|eco_)', inst)
    if m:
        return 'inserted ' + m.group(1)
    mm = master.get(inst, '')
    if re.search(r'__(decap|fill|tapvpwrvgnd|diode)', mm):
        return 'physical cells'
    n = onet.get(inst, '')
    if '.' in n and not n.startswith('_'):
        return 'block ' + n.split('.')[0] + ('.' + n.split('.')[1] if n.startswith('u_') and n.count('.') > 1 and n.split('.')[1].startswith('u_') else '')
    if 'dfxtp' in mm or 'dfstp' in mm:
        return 'flops, unnamed output'
    return 'logic, unnamed output'
agg = collections.defaultdict(lambda: [0, 0.0, 0.0, 0.0, 0.0])
f = False
for l in open(log, errors='replace'):
    if l.startswith('BEGIN_INST'):
        f = True
        continue
    if l.startswith('END_INST'):
        break
    w = l.split()
    if not f or len(w) != 5:
        continue
    try:
        v = [float(x) for x in w[:4]]
    except ValueError:
        continue
    g = group(w[4])
    a = agg[g]
    a[0] += 1
    for i in range(4):
        a[i + 1] += v[i]
tot = sum(a[4] for a in agg.values())
print('%-34s %7s %10s %10s %10s %10s %6s' % ('group', 'cells', 'int mW', 'sw mW', 'leak mW', 'total mW', 'share'))
for g, a in sorted(agg.items(), key=lambda x: -x[1][4]):
    print('%-34s %7d %10.4f %10.4f %10.4f %10.4f %5.1f%%' % (g[:34], a[0], a[1] * 1e3, a[2] * 1e3, a[3] * 1e3, a[4] * 1e3, a[4] / tot * 100 if tot else 0))
print('%-34s %7d %10s %10s %10s %10.4f' % ('total', sum(a[0] for a in agg.values()), '', '', '', tot * 1e3))
