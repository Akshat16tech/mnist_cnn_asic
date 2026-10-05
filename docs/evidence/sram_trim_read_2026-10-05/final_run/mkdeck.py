"""Build the final read deck: data set by initial condition (no write cycles), read address 0 at the first clk0 edge.
Usage: mkdeck.py base_deck.sp trim.spice out.sp  (exit 3 if the hierarchy or the cell storage nodes are not found)"""
import sys, re, collections
base, net, out = sys.argv[1:4]
raw = open(net).read().split('\n'); L = []
for l in raw:
    if l.startswith('+') and L: L[-1] += ' ' + l[1:]
    else: L.append(l)
subs = collections.OrderedDict(); ports = {}; cur = None
for l in L:
    w = l.split()
    if not w: continue
    k = w[0].lower()
    if k == '.subckt': cur = w[1]; subs[cur] = []; ports[cur] = [x for x in w[2:] if '=' not in x]
    elif k == '.ends': cur = None
    elif cur: subs[cur].append(w)
top = 'sky130_sram_1kbyte_1rw1r_8x1024_8'
def child(w): return [x for x in w[1:] if '=' not in x][-1]
def find(s, target, path):
    for w in subs.get(s, []):
        if w[0][0] in 'xX':
            c = child(w)
            if c == target: return path + [w[0]]
            if c in subs:
                p = find(c, target, path + [w[0]])
                if p: return p
    return None
d = [l for l in open(base).read().split('\n')]
inst = [l.split()[0] for l in d if l.strip() and l.split()[0][0] in 'xX' and l.split()[-1] == top]
if len(inst) != 1: print('STOP: macro instance in deck not found exactly once: %s' % inst); sys.exit(3)
path = find(top, 'bitcell_array', [inst[0]])
if not path: print('STOP: no instance path from %s to bitcell_array' % top); sys.exit(3)
cell = 'sky130_fd_bd_sram__openram_dp_cell'
nets = set()
for w in subs.get(cell, []):
    k = w[0][0].lower()
    if k == 'm': nets.update(w[1:5])
    elif k == 'x': nets.update([x for x in w[1:-1] if '=' not in x])
internal = sorted(nets - set(ports.get(cell, [])) - {'0'})
q = [n for n in internal if re.fullmatch(r'q', n, re.I)]; qb = [n for n in internal if re.fullmatch(r'q_?b(ar)?', n, re.I)]
print('  deck instance %s; path to bitcell_array: %s; cell internal nets: %s' % (inst[0], '.'.join(path), ' '.join(internal)))
if len(q) != 1 or len(qb) != 1: print('STOP: storage nodes Q/Q_bar not identified in %s' % cell); sys.exit(3)
pre = '.'.join(x.lower() for x in path)
ic = []
for b in range(8):
    v = 1.8 if b % 2 == 0 else 0.0
    nm = '%s.xbit_r0_c%d' % (pre, 8 * b)
    ic.append('.ic v(%s.%s)=%g v(%s.%s)=%g' % (nm, q[0].lower(), v, nm, qb[0].lower(), 1.8 - v))
o = []
for l in d:
    s = l.strip(); w = s.split(); low = s.lower()
    if low.startswith(('.tran', '.save', '.meas', '.ic')) or low == '.end': continue
    if w and re.fullmatch(r'vweb0', w[0], re.I): o.append('Vweb0 web0 0 1.8'); continue
    m = re.fullmatch(r'v(addr0_\d+)', w[0], re.I) if w else None
    if m: o.append('V%s %s 0 0' % (m.group(1), m.group(1))); continue
    o.append(l)
o += ['* data set by initial condition (no write cycles): row 0, column 8*b holds 1 for even b, 0 for odd b'] + ic
o += ['.save v(clk0) ' + ' '.join('v(dout0_%d)' % b for b in range(8)), '.tran 50p 12n',
      '.meas tran clk_fall1 WHEN v(clk0)=0.9 FALL=1']
o += ['.meas tran d%d_fall1 TRIG v(clk0) VAL=0.9 FALL=1 TARG v(dout0_%d) VAL=0.9 CROSS=1 TD=10n' % (b, b) for b in range(8)]
o += ['.end']
open(out, 'w').write('\n'.join(o) + '\n')
print('  deck written: %d lines, %d .ic lines, read address 0 at the 5 ns clk0 rise, clk0 falls at 10 ns, .tran 50p 12n' % (len(o), len(ic)))
