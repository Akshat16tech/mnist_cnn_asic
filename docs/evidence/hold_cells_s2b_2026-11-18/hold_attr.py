import sys, re, collections
final, step36 = sys.argv[1], sys.argv[2]
INS = re.compile(r'^(hold|wire|fanout|max_cap|max_length|rebuffer|split|eco_|input|output)\d*')
OUTP = {'X', 'Y', 'Q', 'Q_N', 'HI', 'LO', 'dout0', 'dout1'}
def parse(p):
    txt = open(p, errors='replace').read()
    ports = {}
    for d, rng, names in re.findall(r'^\s*(input|output)\s+(\[[^\]]+\])?\s*([^;]+);', txt, re.M):
        for n in names.split(','):
            ports[n.strip().lstrip('\\')] = d
    insts = {}
    for m in re.finditer(r'^\s*(sky130\S+)\s+(\\\S+|\S+)\s*\((.*?)\);', txt, re.S | re.M):
        pins = []
        for pin, nets in re.findall(r'\.(\w+)\s*\(\s*(\{[^}]*\}|\\\S+|[^\s(){}]+)\s*\)', m.group(3)):
            for k, n in enumerate(reversed([x.strip().lstrip('\\') for x in nets.strip('{} ').split(',') if x.strip()])):
                pins.append((pin if '{' not in nets else '%s[%d]' % (pin, k), n))
        insts[m.group(2).lstrip('\\')] = (m.group(1).replace('sky130_fd_sc_hd__', ''), pins)
    return ports, insts
ports, insts = parse(final)
hold36 = set(n for n in parse(step36)[1] if n.startswith('hold'))
drv = {}
sinks = collections.defaultdict(list)
for i, (m, pins) in insts.items():
    for p, n in pins:
        if p in OUTP or re.match(r'dout\d', p):
            drv[n] = (i, p)
        elif not re.match(r'VPWR|VGND|VPB|VNB', p):
            sinks[n].append((i, p))
def is_ins(i):
    return bool(INS.match(i))
def out_net(i):
    for p, n in insts[i][1]:
        if p in OUTP:
            return n
def endpoints(n, seen):
    res = set()
    if ports.get(n) == 'output':
        res.add('output port')
    for i, p in sinks.get(n, []):
        if i in seen:
            continue
        seen.add(i)
        m = insts[i][0]
        if is_ins(i) and not m.startswith('sky130_sram'):
            res |= endpoints(out_net(i), seen)
        elif 'sram' in m:
            res.add('sram ' + re.sub(r'\[\d+\]$', '', p))
        elif m.startswith('df'):
            res.add('flop ' + p)
        else:
            res.add('logic')
    return res
def start(n):
    for _ in range(50):
        if n in ports and ports[n] == 'input':
            return 'input port'
        d = drv.get(n)
        if not d:
            return 'undriven'
        i, p = d
        m = insts[i][0]
        if is_ins(i) and 'sram' not in m:
            n = [x for q, x in insts[i][1] if q not in OUTP and not re.match(r'VPWR|VGND|VPB|VNB', q)][0]
            continue
        if 'sram' in m:
            return 'sram dout'
        if m.startswith('df'):
            return 'flop Q'
        return 'logic'
    return 'deep'
tab = collections.Counter()
for i in insts:
    if not i.startswith('hold'):
        continue
    stp = 'post-CTS' if i in hold36 else 'post-GRT'
    e = endpoints(out_net(i), set([i]))
    a = [x for q, x in insts[i][1] if q not in OUTP and not re.match(r'VPWR|VGND|VPB|VNB', q)][0]
    tab[(stp, start(a), ', '.join(sorted(e)) or 'none')] += 1
print('hold cells', sum(tab.values()), 'post-CTS', sum(v for k, v in tab.items() if k[0] == 'post-CTS'), 'post-GRT', sum(v for k, v in tab.items() if k[0] == 'post-GRT'))
for k, v in sorted(tab.items(), key=lambda x: (x[0][0], -x[1])):
    print('%6d  %-9s  from %-11s  to %s' % (v, k[0], k[1], k[2]))
