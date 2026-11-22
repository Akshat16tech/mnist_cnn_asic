"""Turn a flat OpenLane gate netlist into a purely combinational module with
register and SRAM boundaries cut, so two netlists of the same design can be
compared by combinational equivalence with registers matched by instance name.

  flop  I (.CLK(c), .D(d), [.SET_B(s),] .Q(q))  ->  input  ffq_I ; assign q = ffq_I ;
                                                    output ffd_I = d ; ffc_I = c ; [ffs_I = s]
  SRAM  I (.dout0(o), .addr0(a), ...)           ->  input  smo_I_dout0 ; assign o = smo_I_dout0 ;
                                                    output smi_I_addr0 = a ; ...
  diode, fill, decap, tap instances (no outputs) -> removed
Usage: cut_netlist.py in.nl.v out.v newtop report.txt"""
import re, sys, collections
src, dst, newtop, rep = sys.argv[1:5]
t = open(src).read()
m = re.search(r'\bmodule\s+(\S+)\s*\((.*?)\)\s*;(.*)\bendmodule', t, re.S)
assert m, 'no module'
top, ports, body = m.group(1), m.group(2), m.group(3)
FLOP = re.compile(r'^sky130_fd_sc_hd__df\w+$')
SRAM = 'sky130_sram_1kbyte_1rw1r_8x1024_8'
SRAM_W = {'dout0': 8, 'dout1': 8, 'din0': 8, 'addr0': 10, 'addr1': 10, 'wmask0': 1, 'csb0': 1, 'csb1': 1, 'web0': 1, 'clk0': 1, 'clk1': 1}
SRAM_OUT = {'dout0', 'dout1'}
NC = re.compile(r'\{?\s*(\\?_NC\d+\s*,?\s*)+\}?')
DROP = re.compile(r'^sky130_(fd|ef)_sc_hd__(diode|fill|decap|tapvpwrvgnd)\w*$')
inst_re = re.compile(r'(?:(?<=;)|\A)(\s*)([A-Za-z_]\w*)\s+(\\\S+\s|[A-Za-z_]\w*)\s*\((.*?)\)\s*;', re.S)
pin_re = re.compile(r'\.(\w+)\s*\(\s*(.*?)\s*\)\s*(?=,|$)', re.S)
newports, decls, assigns = [], [], []
cnt = collections.Counter(); flops = {}; srams = {}
def pname(prefix, inst, pin=None):
    s = re.sub(r'\W', '_', inst.strip().lstrip('\\'))
    return '%s_%s' % (prefix, s) + ('_' + pin if pin else '')
out_body = []; pos = 0
for mm in inst_re.finditer(body):
    ctype, inst, pins = mm.group(2), mm.group(3), mm.group(4)
    if ctype in ('wire', 'input', 'output', 'assign', 'inout', 'reg'):
        continue
    is_flop, is_sram, is_drop = bool(FLOP.match(ctype)), ctype == SRAM, bool(DROP.match(ctype))
    if not (is_flop or is_sram or is_drop):
        cnt['kept'] += 1; continue
    a, b = mm.start(1), mm.end()
    out_body.append(body[pos:a]); pos = b
    if is_drop:
        cnt['dropped ' + re.sub(r'_\d+$', '', ctype.split('__')[1])] += 1; continue
    pl = dict((p, n.strip()) for p, n in pin_re.findall(pins.strip()))
    key = inst.strip()
    if is_flop:
        cnt['flops cut'] += 1; flops[key] = ctype
        assert set(pl) <= {'CLK', 'D', 'Q', 'SET_B', 'RESET_B', 'Q_N'}, (key, pl)
        assert 'Q_N' not in pl or not pl['Q_N'], ('Q_N used', key)
        if pl.get('Q'):
            n = pname('ffq', key); newports.append(n); decls.append('input %s;' % n); assigns.append('assign %s = %s ;' % (pl['Q'], n))
        for pin, pre in (('D', 'ffd'), ('CLK', 'ffc'), ('SET_B', 'ffs'), ('RESET_B', 'ffr')):
            if pl.get(pin):
                n = pname(pre, key); newports.append(n); decls.append('output %s;' % n); assigns.append('assign %s = %s ;' % (n, pl[pin]))
    else:
        cnt['SRAMs cut'] += 1; srams[key] = ctype
        assert set(pl) <= set(SRAM_W), (key, sorted(set(pl) - set(SRAM_W)))
        for pin in sorted(SRAM_W):
            net = pl.get(pin, '')
            w = SRAM_W[pin]; rng = '[%d:0] ' % (w - 1) if w > 1 else ''
            if pin in SRAM_OUT:
                # SRAM outputs always become cut inputs on both sides; an output left open
                # ('.dout0()') or tied to OpenROAD no-connect nets (_NCn) drives nothing.
                n = pname('smo', key, pin); newports.append(n); decls.append('input %s%s;' % (rng, n))
                if net and not NC.fullmatch(net): assigns.append('assign %s = %s ;' % (net, n))
                else: cnt['SRAM output pins open'] += 1
            else:
                if not net: continue
                n = pname('smi', key, pin); newports.append(n); decls.append('output %s%s;' % (rng, n)); assigns.append('assign %s = %s ;' % (n, net))
out_body.append(body[pos:])
assert len(set(newports)) == len(newports), 'port name collision'
plist = ports.strip().rstrip(',')
allports = (plist + (',\n    ' if plist else '') + ',\n    '.join(newports))
o = 'module %s (%s);\n%s\n%s\n%s\nendmodule\n' % (newtop, allports, ''.join(out_body), '\n'.join(decls), '\n'.join(assigns))
open(dst, 'w').write(o)
with open(rep, 'w') as f:
    f.write('source %s (module %s) -> %s\n' % (src, top, newtop))
    for k in sorted(cnt): f.write('  %-28s %d\n' % (k, cnt[k]))
    f.write('  new ports %d\n' % len(newports))
    f.write('FLOPS ' + ' '.join(sorted(flops)) + '\n')
    f.write('SRAMS ' + ' '.join(sorted(srams)) + '\n')
print(open(rep).read().split('FLOPS')[0], end='')
