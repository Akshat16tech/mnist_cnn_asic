import sys, re
txt = open(sys.argv[1], errors='replace').read()
want = set(sys.argv[3:])
drvnet = sys.argv[2]
OUTP = {'X', 'Y', 'Q', 'Q_N', 'HI', 'LO'}
blocks = {}
drv = {}
for m in re.finditer(r'^\s*(sky130\S+)\s+(\\\S+|\S+)\s*\((.*?)\);', txt, re.S | re.M):
    master, inst, body = m.group(1), m.group(2).lstrip('\\'), m.group(3)
    pins = re.findall(r'\.(\w+)\s*\(\s*(\{[^}]*\}|\\\S+|[^\s(){}]+)\s*\)', body)
    pins = [(p, n.lstrip('\\')) for p, n in pins if p not in ('VPWR', 'VGND', 'VPB', 'VNB')]
    blocks[inst] = (master.replace('sky130_fd_sc_hd__', ''), pins)
    for p, n in pins:
        if p in OUTP:
            drv[n] = inst
for i in sorted(want):
    if i in blocks:
        print('%s %s %s' % (i, blocks[i][0], ' '.join('%s=%s' % pn for pn in blocks[i][1])))
    else:
        print(i, 'not found')
if drvnet != '-':
    inst, pin = drvnet.split('/')
    net = dict(blocks[inst][1]).get(pin)
    print('chain into %s (net %s):' % (drvnet, net))
    for _ in range(12):
        d = drv.get(net)
        if not d:
            print('  driven by a port or nothing'); break
        m, pins = blocks[d]
        print('  %s %s %s' % (d, m, ' '.join('%s=%s' % pn for pn in pins)))
        ins = [n for p, n in pins if p not in OUTP]
        if not ins:
            break
        net = ins[0]
