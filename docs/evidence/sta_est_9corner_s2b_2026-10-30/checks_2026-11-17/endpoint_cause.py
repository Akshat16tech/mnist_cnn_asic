# Cause of each unconstrained endpoint from check_setup: follow assigns, buffers and bus pins to the source.
import re, sys
log, nl = sys.argv[1], sys.argv[2]
ends, take = [], False
for l in open(log).read().split('\n'):
    if 'unconstrained endpoints' in l: take = True; continue
    if take:
        if l.startswith('  ') and l.strip(): ends.append(l.strip())
        else: take = False
t = open(nl).read()
def nn(s): return s.strip().lstrip('\\').strip()
OUT = {'X', 'Y', 'Q', 'Q_N', 'HI', 'LO', 'dout0', 'dout1'}
conn, drv, cell, ins = {}, {}, {}, {}
for m in re.finditer(r'^\s*(sky130_\w+)\s+(\S+)\s*\((.*?)\);', t, re.S | re.M):
    c, i = m.group(1), nn(m.group(2)); cell[i] = c; ins[i] = []
    for pin, net in re.findall(r'\.(\w+)\(\s*((?:\{[^}]*\})|[^()]*?)\s*\)', m.group(3)):
        conn[(i, pin)] = net
        if pin in OUT: drv[nn(net)] = (i, pin)
        else: ins[i].append(net)
asg = {nn(a): b.strip() for a, b in re.findall(r'assign\s+([^=]+?)\s*=\s*([^;]+);', t)}
def busbit(net, k):
    net = net.strip()
    if net.startswith('{'):
        items = [x.strip() for x in net[1:-1].split(',')]
        return items[len(items) - 1 - k] if k < len(items) else None
    return net
def src(net, d=0):
    net = nn(net)
    if re.match(r"^\d+'[bhd]", net): return ('literal', net)
    if net in asg: return src(asg[net], d + 1)
    if net not in drv: return ('undriven', net)
    i, p = drv[net]; c = cell[i].replace('sky130_fd_sc_hd__', '')
    if c.startswith('conb'): return ('tie ' + p, '%s %s' % (c, i))
    if d < 8 and re.match(r'(buf|clkbuf|dlygate|inv)', c) and ins[i]: return src(ins[i][0], d + 1)
    if d < 8 and ins[i]:
        r = [src(x, d + 1)[0] for x in ins[i] if not x.startswith('{')]
        if r and all(k.startswith(('tie', 'literal', 'logic of constants')) for k in r): return ('logic of constants', '%s %s' % (c, i))
    return ('other', '%s %s/%s' % (c, i, p))
cnt = {}
for e in ends:
    if '/' in e:
        i, pin = e.rsplit('/', 1); i = nn(i); m = re.match(r'(\w+)\[(\d+)\]$', pin)
        net = conn.get((i, pin)) or (busbit(conn[(i, m.group(1))], int(m.group(2))) if m and (i, m.group(1)) in conn else None)
        k, s = src(net) if net else ('pin not found', '')
    else: k, s = src(e)
    cnt[k] = cnt.get(k, 0) + 1; print('%-48s %-20s %s' % (e, k, s))
print('total', len(ends), 'by cause', cnt)
