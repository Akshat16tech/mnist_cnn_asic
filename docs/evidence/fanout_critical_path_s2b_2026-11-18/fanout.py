import sys, re, collections
txt = open(sys.argv[1], errors='replace').read()
OUTP = {'X', 'Y', 'Q', 'Q_N', 'HI', 'LO', 'dout0', 'dout1'}
SKIP = re.compile(r'^(VPWR|VGND|VPB|VNB|clk$|clknet_)')
fan = collections.Counter()
drv = {}
for m in re.finditer(r'^\s*(sky130\S+)\s+(\\\S+|\S+)\s*\((.*?)\);', txt, re.S | re.M):
    master, inst, body = m.group(1), m.group(2).lstrip('\\'), m.group(3)
    for pin, nets in re.findall(r'\.(\w+)\s*\(\s*(\{[^}]*\}|\\\S+|[^\s(){}]+)\s*\)', body):
        for net in re.split(r'\s*,\s*', nets.strip('{} ')):
            net = net.strip().lstrip('\\')
            if not net or SKIP.match(net):
                continue
            if pin in OUTP:
                drv[net] = master.replace('sky130_fd_sc_hd__', '') + ' ' + inst
            else:
                fan[net] += 1
print('nets with sinks', len(fan))
for n, c in fan.most_common(int(sys.argv[2]) if len(sys.argv) > 2 else 10):
    print('%5d  %-50s  %s' % (c, n[:50], drv.get(n, 'port or undriven')))
