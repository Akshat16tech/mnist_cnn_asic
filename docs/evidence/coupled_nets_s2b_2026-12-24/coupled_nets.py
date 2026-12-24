# Largest coupling neighbours of the named nets in a SPEF file. Use: python3 coupled_nets.py SPEF NET...
import collections, sys
want = set(sys.argv[2:]); name, total, near, sec, me = {}, {}, collections.defaultdict(float), '', None
for line in open(sys.argv[1]):
    w = line.split()
    if line.startswith('*NAME_MAP'): sec = 'map'
    elif line.startswith('*D_NET'):
        me = w[1] if name.get(w[1]) in want else None; sec = ''
        if me: total[me] = float(w[2])
    elif line.startswith('*CAP'): sec = 'cap'
    elif line.startswith(('*PORTS', '*CONN', '*RES', '*END')): sec = ''
    elif sec == 'map' and len(w) == 2: name[w[0]] = w[1].replace(chr(92), '')
    elif sec == 'cap' and me and len(w) == 4:
        a, b = w[1].split(':')[0], w[2].split(':')[0]; o = b if a == me else a
        if o != me: near[me, o] += float(w[3])
print('net\ttotal_pF\tcoupling_pF\tneighbours_pF')
for n in sorted(total, key=lambda n: -sum(v for (m, o), v in near.items() if m == n) / total[n]):
    r = sorted(((v, name.get(o, o)) for (m, o), v in near.items() if m == n), reverse=True)
    print('%s\t%.4f\t%.4f\t%s' % (name[n], total[n], sum(v for v, o in r), ', '.join('%s %.4f' % (o, v) for v, o in r[:5])))
