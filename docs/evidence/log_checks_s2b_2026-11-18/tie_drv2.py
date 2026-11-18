import sys, re, collections
nl, eps = sys.argv[1], sys.argv[2]
txt = open(nl, errors='replace').read()
alias = {}
for a, b in re.findall(r'assign\s+(\S+)\s*=\s*(\S+?)\s*;', txt):
    alias[a.lstrip('\\')] = b.lstrip('\\')
OUTP = {'X', 'Y', 'Q', 'Q_N', 'HI', 'LO'}
drv = {}
conn = {}
for m in re.finditer(r'^\s*(sky130\S+)\s+(\\\S+|\S+)\s*\((.*?)\);', txt, re.S | re.M):
    master, inst, body = m.group(1), m.group(2).lstrip('\\'), m.group(3)
    for pin, net in re.findall(r'\.(\w+)\s*\(\s*\{?\s*(\\\S+|[^\s(){}]+)\s*\}?\s*\)', body):
        net = net.lstrip('\\')
        conn[(inst, pin)] = net
        if pin in OUTP:
            drv[net] = (master, inst, pin)
def find(net):
    for _ in range(5):
        if net in drv:
            return drv[net]
        if net in alias:
            net = alias[net]
        else:
            break
    return ('none', '', '')
c = collections.Counter()
for l in open(eps):
    e = l.strip()
    if not e:
        continue
    if '/' in e:
        inst, pin = e.rsplit('/', 1)
        net = conn.get((inst, pin)) or conn.get((inst, re.sub(r'\[[0-9]+\]$', '', pin)), '?')
    else:
        net = e
    d = find(net)
    c[d[0]] += 1
    if not d[0].endswith('conb_1'):
        print('NOT TIE', e, net, d)
print('endpoints', sum(c.values()), dict(c))
