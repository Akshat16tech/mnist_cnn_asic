import sys
src, dst, f = sys.argv[1], sys.argv[2], float(sys.argv[3])
nm, sec, scale, n, skip = {}, None, True, 0, 0
with open(src) as a, open(dst, 'w') as b:
    for line in a:
        if line.startswith('*NAME_MAP'): sec = 'map'
        elif line.startswith('*PORTS') or line.startswith('*D_NET'):
            sec = None
            if line.startswith('*D_NET'):
                k = line.split()[1]; name = nm.get(k, k)
                scale = not (name.startswith('clknet') or name == 'clk')
        elif sec == 'map':
            t = line.split()
            if len(t) == 2: nm[t[0]] = t[1]
        if line.startswith('*CAP'): sec = 'cap'
        elif line.startswith('*RES') or line.startswith('*CONN') or line.startswith('*END'): sec = None
        elif sec == 'cap':
            t = line.split()
            if len(t) == 4:
                if scale:
                    line = '%s %s %s %.6g\n' % (t[0], t[1], t[2], float(t[3]) * f); n += 1
                else: skip += 1
        b.write(line)
print('coupling entries scaled', n, 'kept on clock nets', skip, 'factor', f)
