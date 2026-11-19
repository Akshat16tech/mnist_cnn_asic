import sys
src, dst, f = sys.argv[1], sys.argv[2], float(sys.argv[3])
sec = None; n = 0
with open(src) as a, open(dst, 'w') as b:
    for line in a:
        if line.startswith('*CAP'): sec = 'cap'
        elif line.startswith('*RES') or line.startswith('*CONN') or line.startswith('*END') or line.startswith('*D_NET'): sec = None
        elif sec == 'cap':
            t = line.split()
            if len(t) == 4:
                line = '%s %s %s %.6g\n' % (t[0], t[1], t[2], float(t[3]) * f); n += 1
        b.write(line)
print('coupling entries scaled', n, 'factor', f)
