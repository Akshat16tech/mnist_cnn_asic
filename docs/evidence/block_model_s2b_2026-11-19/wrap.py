import sys, re
lib = open(sys.argv[1]).read()
types = {}
for m in re.finditer(r'type\s*\(\s*"?(\w+)"?\s*\)\s*\{(.*?)\}', lib, re.S):
    b = m.group(2)
    f = int(re.search(r'bit_from\s*:\s*(\d+)', b).group(1)); t = int(re.search(r'bit_to\s*:\s*(\d+)', b).group(1))
    types[m.group(1)] = (f, t)
cell = lib[lib.index('cell ('):]
ports = []
depth, i, name, kind = 0, 0, None, None
for m in re.finditer(r'(bus|pin)\s*\(\s*"([^"]+)"\s*\)\s*\{|direction\s*:\s*(\w+)', cell):
    if m.group(1) == 'bus':
        name, kind = m.group(2), 'bus'
    elif m.group(1) == 'pin':
        if kind == 'bus' and m.group(2).startswith(name + '['): continue
        name, kind = m.group(2), 'pin'
    elif m.group(3) and name and not any(p[0] == name for p in ports):
        ports.append((name, m.group(3), kind))
out = ['module wrap (' + ', '.join(p[0] for p in ports) + ');']
for n, d, k in ports:
    rng = ''
    if k == 'bus':
        bt = re.search(r'bus\s*\(\s*"%s"\s*\)\s*\{\s*bus_type\s*:\s*"?(\w+)"?' % re.escape(n), cell).group(1)
        f, t = types[bt]; rng = '[%d:%d] ' % (f, t)
    out.append('  %s %s%s;' % (d, rng, n))
out.append('  mnist_cnn_top u0 (' + ', '.join('.%s(%s)' % (p[0], p[0]) for p in ports) + ');')
out.append('endmodule')
print('\n'.join(out))
sys.stderr.write('ports %d buses %d\n' % (len(ports), sum(1 for p in ports if p[2] == 'bus')))
