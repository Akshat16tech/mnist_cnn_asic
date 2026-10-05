"""Register-correspondence cut for RTL (Yosys JSON after proc/flatten/memory_map) vs a gate netlist.

Writes, into OUTDIR:
  gold_cut.json  RTL with every $dff/$adff and SRAM cell cut into ports (module gold_top)
  miter_top.v    shared state inputs drive both cut circuits; one output per check (chk_NNNNN)
  checks.tsv     what each chk output compares
  pairs.tsv      every gate flop and every RTL register bit with its class
  report.txt     counts per class
The gate side is cut separately with cut_netlist.py (module gate_top), unchanged from the netlist proof.

Classes. Gate flop: fsm (one-hot bit of a re-encoded FSM, driven by a decode of the RTL state),
pair (explicit table or cone rule), name (Q net name equals an alias of an RTL register bit).
RTL bit not paired, looked up in a copy of the RTL after opt -full; opt_dff -sat:
dead (removed or unread there), nohit (no alias found there; hidden names do not survive opt_clean)
and free (no netlist partner, not proven constant) are left as free
inputs, which can only make the proof harder, never easier; twin (merged with another register there:
Q tied to it, check D equal); const (proven constant there: Q tied to the value, check D equal).
A 'twin A B' line in pairs.in ties RTL bit A to paired RTL bit B (Q tied, check D equal).
A 'const A V' line ties RTL bit A to the constant V (Q tied, check D == V); twins of A become the same constant.
An 'inv EXPR' line is an invariant over RTL register values (Verilog expression; a register name means its whole
vector R[n-1:0], R[i] one bit): assumed on the current state (part of valid) and checked on the next state.
Every tie and every FSM assumption has its own check, so a wrong guess fails the proof.
'x'/'z' constants in the RTL become free inputs (gx_N), so the netlist must match for every value.

Usage: build14.py rtl.json rtl_opt.json netlist.v synth.log pairs.in outdir"""
import json, re, sys, collections, os
rtl_js, opt_js, nl_v, syn_log, pairs_in, out = sys.argv[1:7]
os.makedirs(out, exist_ok=True)
SRAM = 'sky130_sram_1kbyte_1rw1r_8x1024_8'
SRAM_W = {'dout0': 8, 'dout1': 8, 'din0': 8, 'addr0': 10, 'addr1': 10, 'wmask0': 1, 'csb0': 1, 'csb1': 1, 'web0': 1, 'clk0': 1, 'clk1': 1}
SRAM_OUT = {'dout0', 'dout1'}
FF = re.compile(r'^\$(a?dff)$')
def pname(prefix, inst, pin=None):
    return '%s_%s' % (prefix, re.sub(r'\W', '_', inst.strip().lstrip('\\'))) + ('_' + pin if pin else '')
def top_of(path):
    mods = json.load(open(path))['modules']
    t = [m for m, v in mods.items() if v.get('attributes', {}).get('top') not in (None, 0, '0', '00000000000000000000000000000000')]
    return mods[t[0]] if t else mods[max(mods, key=lambda m: len(mods[m].get('cells', {})))]
def aliases(M):
    al = collections.defaultdict(set); byname = {}
    for n, w in M['netnames'].items():
        bits = w['bits']; off = w.get('offset', 0); upto = w.get('upto', 0)
        for i, b in enumerate(bits):
            nm = n if len(bits) == 1 else '%s[%d]' % (n, (off + len(bits) - 1 - i) if upto else (off + i))
            byname[nm] = b
            if isinstance(b, int): al[b].add(nm)
    return al, byname
def pint(v):
    s = str(v); return int(s, 2) if s and set(s) <= set('01') else int(v)
rep = []; R = lambda *a: rep.append(' '.join(str(x) for x in a))

# ---------------- RTL (gold) ----------------
G = top_of(rtl_js); gal, gname = aliases(G)
gff = {}                                   # Q bit -> (cell name, index)
for cn, c in G['cells'].items():
    if FF.match(c['type']):
        p = c['parameters']; assert pint(p.get('CLK_POLARITY', 1)) == 1, (cn, 'negedge')
        for i, b in enumerate(c['connections']['Q']):
            assert isinstance(b, int), (cn, 'constant Q')
            gff[b] = (cn, i)
    else:
        assert not re.search(r'dff|dlatch|\$sr$|\$ff$', c['type'], re.I), ('unsupported state cell', cn, c['type'])
R('RTL register bits', len(gff), 'in', len({v[0] for v in gff.values()}), 'cells')

# ---------------- gate netlist ----------------
t = open(nl_v).read()
m = re.search(r'\bmodule\s+(\S+)\s*\((.*?)\)\s*;(.*)\bendmodule', t, re.S); body = m.group(3)
inst_re = re.compile(r'(?:(?<=;)|\A)(\s*)([A-Za-z_]\w*)\s+(\\\S+\s|[A-Za-z_]\w*)\s*\((.*?)\)\s*;', re.S)
pin_re = re.compile(r'\.(\w+)\s*\(\s*(.*?)\s*\)\s*(?=,|$)', re.S)
OUTP = {'X', 'Y', 'Q', 'Q_N', 'HI', 'LO', 'COUT', 'SUM'}
nflop = {}; drv = {}; cins = {}
norm = lambda s: s.strip().lstrip('\\').strip()
for mm in inst_re.finditer(body):
    ctype, inst = mm.group(2), norm(mm.group(3))
    if ctype in ('wire', 'input', 'output', 'assign', 'inout', 'reg'): continue
    pl = {p: n.strip() for p, n in pin_re.findall(mm.group(4).strip())}
    if re.match(r'^sky130_fd_sc_hd__df\w+$', ctype):
        nflop[inst] = {'type': ctype, 'Q': norm(pl.get('Q', '')), 'D': norm(pl.get('D', '')), 'SET_B': norm(pl.get('SET_B', '')), 'RESET_B': norm(pl.get('RESET_B', ''))}
    for p, n in pl.items():
        if not n or n.startswith('{'): continue
        if p in OUTP: drv[norm(n)] = inst
        else: cins.setdefault(inst, []).append(norm(n))
anon = lambda n: bool(re.fullmatch(r'_\d+_', n))
def cone(net, depth=3):
    seen = set(); front = [net]; pub = set()
    for _ in range(depth):
        nxt = []
        for n in front:
            i = drv.get(n)
            if i is None or i in nflop or i in seen: continue
            seen.add(i)
            for x in cins.get(i, []):
                nxt.append(x)
                if not anon(x): pub.add(x)
        front = nxt
    return pub
R('gate flops', len(nflop))

# ---------------- FSM tables from the synthesis log ----------------
fsm = collections.OrderedDict(); cur = None
for line in open(syn_log, errors='replace'):
    mm = re.match(r"Recoding FSM `\$fsm\$\\(\S+)\$\d+' from module", line)
    if mm: cur = mm.group(1); fsm[cur] = []; continue
    mm = re.match(r'^ +([01]+) -> ([-01]+)\s*$', line)
    if cur and mm:
        old, new = mm.groups(); assert new.count('1') == 1, line
        fsm[cur].append((old, len(new) - 1 - new.index('1')))
    elif cur and not line.startswith('  '): cur = None
for s, codes in fsm.items():
    w = len(codes[0][0]); assert all(len(o) == w for o, _ in codes)
    vec = [gname.get('%s[%d]' % (s, i)) if w > 1 else gname.get(s) for i in range(w)]
    assert all(b in gff for b in vec), ('FSM vector not RTL register bits', s)
    fsm[s] = {'codes': codes, 'vec': vec, 'w': w}
    R('fsm', s, 'width', w, 'states', len(codes))

# ---------------- pairing ----------------
fsm_gate = {}; pair = {}; cls = {}; twin_rule = {}; const_rule = {}; inv_rule = []
for line in open(pairs_in):
    f = line.split()
    if not f or f[0].startswith('#'): continue
    if f[0] == 'fsm': fsm_gate[f[3]] = (f[1], int(f[2]))
    elif f[0] == 'twin':
        assert f[1] in gname and gname[f[1]] in gff and f[2] in gname and gname[f[2]] in gff, ('twin: not RTL register bits', f[1], f[2])
        twin_rule[gname[f[1]]] = gname[f[2]]
    elif f[0] == 'const':
        assert f[1] in gname and gname[f[1]] in gff and f[2] in ('0', '1'), ('const: not an RTL register bit or not 0/1', f[1:3])
        const_rule[gname[f[1]]] = f[2]
    elif f[0] == 'inv':
        inv_rule.append(line.split(None, 1)[1].strip())
    elif f[0] == 'pair':
        g = [i for i, v in nflop.items() if v['Q'] == f[1]]; assert len(g) == 1, ('pair: gate Q not unique', f[1], g)
        assert f[2] in gname and gname[f[2]] in gff, ('pair: not an RTL register bit', f[2])
        pair[g[0]] = gname[f[2]]; cls[g[0]] = 'pair'
    elif f[0] == 'cone':
        golds = f[2].split(',')
        g = sorted((i for i, v in nflop.items() if anon(v['Q']) and any(x.startswith(f[1]) for x in cone(v['D']))), key=lambda i: int(re.sub(r'\D', '', i) or 0))
        assert len(g) == len(golds), ('cone rule %s: %d gate flops for %d RTL bits' % (f[1], len(g), len(golds)), g)
        for i, gb in zip(g, golds):
            assert gb in gname and gname[gb] in gff, ('cone: not an RTL register bit', gb)
            assert i not in pair, ('gate flop in two rules', i)
            pair[i] = gname[gb]; cls[i] = 'cone:' + f[1]
for i, v in nflop.items():
    if i in pair: continue
    q = v['Q']
    if q in fsm_gate: s, k = fsm_gate[q]; cls[i] = ('fsm', s, k); continue
    mm = re.fullmatch(r'(.+)\[(\d+)\]', q)
    if mm and mm.group(1) in fsm and int(mm.group(2)) in {k for _, k in fsm[mm.group(1)]['codes']}:
        cls[i] = ('fsm', mm.group(1), int(mm.group(2))); continue
for i, v in nflop.items():
    if i in cls: continue
    b = gname.get(v['Q'])
    if b in gff: pair[i] = b; cls[i] = 'name'
unres = sorted(i for i in nflop if i not in cls)
assert not unres, ('gate flops without a class', [(i, nflop[i]['Q']) for i in unres][:20])
dup = [b for b, n in collections.Counter(pair.values()).items() if n > 1]
assert not dup, ('RTL bit paired twice', [sorted(gal[b])[0] for b in dup][:10])
fsm_bits = {b for s in fsm.values() for b in s['vec']}
bad = [sorted(gal[b])[0] for i, b in pair.items() if b in fsm_bits and cls[i] == 'name']
assert not bad, ('FSM state bit matched by name to a gate flop (re-encoded, so not the same bit)', bad)
for s in fsm:
    got = sorted(k for c in cls.values() if isinstance(c, tuple) and c[1] == s for k in [c[2]])
    R('fsm', s, 'one-hot gate flops', len(got), 'bits', got)
R('gate flops by class', dict(collections.Counter(c if isinstance(c, str) else 'fsm' for c in cls.values())))

# ---------------- unpaired RTL bits: classify on the optimized copy ----------------
O = top_of(opt_js); oal, oname = aliases(O)
off = {}; srst = {}
for cn, c in O['cells'].items():
    if re.search(r'dff', c['type']):
        p = c.get('parameters', {})
        for k, b in enumerate(c['connections'].get('Q', [])):
            if isinstance(b, int):
                off[b] = cn
                if 'SRST_VALUE' in p: srst[b] = str(p['SRST_VALUE'])[::-1][k] if len(str(p['SRST_VALUE'])) > k else '0'
readers = set(b for c in O['cells'].values() for p, bs in c['connections'].items() if c.get('port_directions', {}).get(p, 'input') == 'input' for b in bs if isinstance(b, int))
readers |= set(b for p in O['ports'].values() if p['direction'] == 'output' for b in p['bits'] if isinstance(b, int))
paired_names = {}
for gb in set(pair.values()) | fsm_bits:
    for a in gal[gb]: paired_names[a] = gb
tie = {}; gcls = {}; groups = collections.defaultdict(list)
for gb in sorted(gff):
    if gb in fsm_bits: gcls[gb] = 'fsm'; continue
    if gb in pair.values(): gcls[gb] = 'paired'; continue
    names = sorted(gal[gb], key=lambda a: (a.startswith('$'), a)); hits = [oname[a] for a in names if a in oname]
    ints = [h for h in hits if isinstance(h, int)]
    if ints: groups[ints[0]].append(gb); continue
    if not hits: gcls[gb] = 'nohit'; continue
    if hits[0] in ('x', 'z'): gcls[gb] = 'dead'; continue
    tie[gb] = ('const', hits[0]); gcls[gb] = 'const'
for ob, mem in groups.items():
    rps = [paired_names[a] for a in sorted(oal[ob]) if a in paired_names]
    if rps: rp = rps[0]
    else:
        rp = mem[0]
        gcls[rp] = 'dead' if ob not in readers else 'free'
    for gb in mem:
        if gb != rp: tie[gb] = ('twin', rp); gcls[gb] = 'twin'
for gb, tw in twin_rule.items():
    assert gcls.get(gb) not in ('paired', 'fsm'), ('twin rule on a paired RTL bit', sorted(gal[gb])[0])
    assert gcls.get(tw) in ('paired', 'fsm'), ('twin rule target is not paired', sorted(gal[tw])[0])
    tie[gb] = ('twin', tw); gcls[gb] = 'twin(rule)'
for gb, v in const_rule.items():
    assert gcls.get(gb) not in ('paired', 'fsm', 'twin(rule)'), ('const rule on a paired or twin-rule RTL bit', sorted(gal[gb])[0], gcls.get(gb))
    tie[gb] = ('const', v); gcls[gb] = 'const(rule)'
for gb, (k, v) in list(tie.items()):
    if k == 'twin' and v in const_rule: tie[gb] = ('const', const_rule[v])
nh = [sorted(gal[b])[0] for b, c in gcls.items() if c == 'nohit']
if nh: R('RTL bits with no name in the optimized copy (left free; first 40):', ' '.join(nh[:40]))
unr = [sorted(gal[b])[0] for b, c in gcls.items() if c == 'UNRESOLVED']
R('RTL bits by class', dict(collections.Counter(gcls.values())))
if unr: R('UNRESOLVED RTL bits (first 40):', unr[:40])

# ---------------- gold cut JSON ----------------
G2 = json.loads(json.dumps(G)); nextbit = [1 + max([b for w in G['netnames'].values() for b in w['bits'] if isinstance(b, int)] + [b for c in G['cells'].values() for bs in c['connections'].values() for b in bs if isinstance(b, int)])]
ports = G2['ports']; gx = []
def fresh():
    nextbit[0] += 1; return nextbit[0] - 1
def unx(bits):
    o = []
    for b in bits:
        if b in ('x', 'z'): nb = fresh(); gx.append(nb); o.append(nb)
        else: o.append(b)
    return o
for c in G2['cells'].values():
    for p in c['connections']: c['connections'][p] = unx(c['connections'][p])
for p in ports.values(): p['bits'] = unx(p['bits'])
cells = G2['cells']; cutinfo = {}
for cn in list(cells):
    c = cells[cn]
    if c['type'] == '$scopeinfo': del cells[cn]; continue
    if FF.match(c['type']):
        idx = len(cutinfo); cutinfo[cn] = idx
        for qb, db in zip(c['connections']['Q'], c['connections']['D']):
            ports['gq_%d' % qb] = {'direction': 'input', 'bits': [qb]}
            ports['gd_%d' % qb] = {'direction': 'output', 'bits': [db]}
        ports['gc_%d' % idx] = {'direction': 'output', 'bits': c['connections']['CLK']}
        if c['type'] == '$adff':
            ports['ga_%d' % idx] = {'direction': 'output', 'bits': c['connections']['ARST']}
        del cells[cn]
    elif c['type'] == SRAM:
        assert set(c['connections']) <= set(SRAM_W), (cn, sorted(set(c['connections']) - set(SRAM_W)))
        for pin in sorted(SRAM_W):
            bs = c['connections'].get(pin, [])
            if pin in SRAM_OUT:
                bs = bs + [fresh() for _ in range(SRAM_W[pin] - len(bs))]
                assert len(bs) == SRAM_W[pin], (cn, pin); ports[pname('smo', cn, pin)] = {'direction': 'input', 'bits': bs}
            elif bs:
                assert len(bs) == SRAM_W[pin], (cn, pin); ports[pname('smi', cn, pin)] = {'direction': 'output', 'bits': bs}
        del cells[cn]
for i, b in enumerate(gx): ports['gx_%d' % i] = {'direction': 'input', 'bits': [b]}
json.dump({'creator': 'build14.py', 'modules': {'gold_top': G2}}, open(os.path.join(out, 'gold_cut.json'), 'w'))
R('gold cut: ports', len(ports), 'x/z made free inputs', len(gx), 'SRAM cells cut', sum(1 for c in G['cells'].values() if c['type'] == SRAM))

# ---------------- miter top ----------------
gsram = {cn: c for cn, c in G['cells'].items() if c['type'] == SRAM}
nsram = re.findall(r'%s\s+(\\\S+\s|\S+)\s*\((.*?)\)\s*;' % SRAM, body, re.S)
nsr = {norm(i): {p: n for p, n in pin_re.findall(pp.strip())} for i, pp in nsram}
assert set(gsram) == set(nsr), ('SRAM instance names differ', sorted(set(gsram) ^ set(nsr)))
L = []; chk = []; W = lambda s: L.append(s)
cbit = lambda b: 'c_%d' % b
def gvec(bits, f): return '{%s}' % ', '.join(f(b) for b in reversed(bits))
def code(s, o): return "%d'b%s" % (fsm[s]['w'], o)
pio = [(n, p) for n, p in G['ports'].items()]
W('module miter_top (')
decl = []
for n, p in pio:
    if p['direction'] == 'input': decl.append('  input %s%s' % ('[%d:0] ' % (len(p['bits']) - 1) if len(p['bits']) > 1 else '', n))
for b in sorted(gff):
    if b not in tie: decl.append('  input %s' % cbit(b))
for cn in sorted(gsram):
    for pin in sorted(SRAM_OUT): decl.append('  input [7:0] %s' % pname('smo', cn, pin))
for i in range(len(gx)): decl.append('  input gx_%d' % i)
decl.append('  output [CHKW-1:0] chk')
W(',\n'.join(decl)); W(');')
for b, (k, v) in sorted(tie.items()):
    W('  wire %s = %s;' % (cbit(b), cbit(v) if k == 'twin' else "1'b%s" % v))
for b in sorted(gff): W('  wire gd_%d;' % b)
for cn, i in sorted(cutinfo.items(), key=lambda x: x[1]): W('  wire gc_%d;' % i); W('  wire ga_%d;' % i) if G['cells'][cn]['type'] == '$adff' else None
for n, p in pio:
    if p['direction'] == 'output':
        r = '[%d:0] ' % (len(p['bits']) - 1) if len(p['bits']) > 1 else ''
        W('  wire %sg_%s, t_%s;' % (r, n, n))
for cn in sorted(gsram):
    for pin in sorted(SRAM_W):
        if pin not in SRAM_OUT: W('  wire [%d:0] g_%s, t_%s;' % (SRAM_W[pin] - 1, pname('smi', cn, pin), pname('smi', cn, pin)))
conn = ['.%s(%s)' % (n, n if p['direction'] == 'input' else 'g_' + n) for n, p in pio]
conn += ['.gq_%d(%s), .gd_%d(gd_%d)' % (b, cbit(b), b, b) for b in sorted(gff)]
conn += ['.gc_%d(gc_%d)' % (i, i) for i in sorted(cutinfo.values())]
conn += ['.ga_%d(ga_%d)' % (i, i) for cn, i in cutinfo.items() if G['cells'][cn]['type'] == '$adff']
gsmi = {(cn, pin) for cn, c in gsram.items() for pin, bs in c['connections'].items() if pin not in SRAM_OUT and bs}
for cn in sorted(gsram):
    for pin in sorted(SRAM_W):
        if pin not in SRAM_OUT and (cn, pin) not in gsmi: continue
        n = pname('smi' if pin not in SRAM_OUT else 'smo', cn, pin); conn.append('.%s(%s)' % (n, ('g_' + n) if pin not in SRAM_OUT else n))
conn += ['.gx_%d(gx_%d)' % (i, i) for i in range(len(gx))]
W('  gold_top g (%s);' % ',\n    '.join(conn))
for s, f in fsm.items():
    sid = re.sub(r'\W', '_', s)
    W('  wire [%d:0] v_%s = %s;' % (f['w'] - 1, sid, gvec(f['vec'], cbit)))
    W('  wire [%d:0] dv_%s = %s;' % (f['w'] - 1, sid, gvec(f['vec'], lambda b: 'gd_%d' % b)))
    W('  wire ok_%s = %s;' % (sid, ' | '.join('(v_%s == %s)' % (sid, code(s, o)) for o, _ in f['codes'])))
def regvec(nm):
    if nm in gname and gname[nm] in gff: return [gname[nm]]
    bb = []
    while '%s[%d]' % (nm, len(bb)) in gname and gname['%s[%d]' % (nm, len(bb))] in gff: bb.append(gname['%s[%d]' % (nm, len(bb))])
    return bb
def subst(e, f):
    o = []; k = 0
    for mm in re.finditer(r'[A-Za-z_][\w.]*(?:\[\d+\])?', e):
        if mm.start() > 0 and (e[mm.start() - 1] == "'" or e[mm.start() - 1].isdigit()): continue
        bb = regvec(mm.group(0)); assert bb, ('inv: not an RTL register or register bit', mm.group(0), e)
        o.append(e[k:mm.start()]); o.append(gvec(bb, f) if len(bb) > 1 else f(bb[0])); k = mm.end()
    return ''.join(o) + e[k:]
for k, e in enumerate(inv_rule):
    W('  wire okv_%d = (%s);' % (k, subst(e, cbit))); W('  wire nxv_%d = (%s);' % (k, subst(e, lambda b: 'gd_%d' % b)))
    R('inv', k, e)
W('  wire valid = %s;' % (' & '.join(['ok_' + re.sub(r'\W', '_', s) for s in fsm] + ['okv_%d' % k for k in range(len(inv_rule))]) or "1'b1"))
tconn = ['.%s(%s)' % (n, n if p['direction'] == 'input' else 't_' + n) for n, p in pio]
for i in sorted(nflop):
    v = nflop[i]; c = cls[i]
    if isinstance(c, tuple):
        s, k = c[1], c[2]; o = [o for o, kk in fsm[s]['codes'] if kk == k][0]; sid = re.sub(r'\W', '_', s)
        qx = '(v_%s == %s)' % (sid, code(s, o)); dexp = '(dv_%s == %s)' % (sid, code(s, o)); gb = fsm[s]['vec'][0]
    else:
        gb = pair[i]; qx = cbit(gb); dexp = 'gd_%d' % gb
    if v['Q']: tconn.append('.%s(%s)' % (pname('ffq', i), qx))
    W('  wire %s, %s;' % (pname('t_ffd', i), pname('t_ffc', i)))
    tconn.append('.%s(%s)' % (pname('ffd', i), pname('t_ffd', i))); tconn.append('.%s(%s)' % (pname('ffc', i), pname('t_ffc', i)))
    chk.append(('%s != %s' % (pname('t_ffd', i), dexp), 'D of %s (%s) vs RTL %s' % (i, v['Q'], c if isinstance(c, tuple) else sorted(gal[gb])[0])))
    cell = gff[gb][0]; ci = cutinfo[cell]
    chk.append(('%s != gc_%d' % (pname('t_ffc', i), ci), 'CLK of %s' % i))
    if v['SET_B'] or v['RESET_B']:
        pin = 'SET_B' if v['SET_B'] else 'RESET_B'; gc = G['cells'][cell]; pre = 'ffs' if pin == 'SET_B' else 'ffr'
        assert gc['type'] == '$adff', ('gate flop has %s, RTL cell is %s' % (pin, gc['type']), i)
        val = str(gc['parameters']['ARST_VALUE'])[::-1][gff[gb][1]]
        assert val == ('1' if pin == 'SET_B' else '0'), ('async value differs', i)
        pol = pint(gc['parameters'].get('ARST_POLARITY', 1))
        W('  wire %s;' % pname('t_' + pre, i)); tconn.append('.%s(%s)' % (pname(pre, i), pname('t_' + pre, i)))
        chk.append(('%s != %sga_%d' % (pname('t_' + pre, i), '~' if pol else '', ci), '%s of %s' % (pin, i)))
for cn in sorted(gsram):
    for pin in sorted(SRAM_W):
        n = pname('smi' if pin not in SRAM_OUT else 'smo', cn, pin)
        if pin in SRAM_OUT: tconn.append('.%s(%s)' % (n, n)); continue
        assert bool(nsr[cn].get(pin)) == ((cn, pin) in gsmi), ('SRAM input connected on one side only', cn, pin)
        if not nsr[cn].get(pin): continue
        tconn.append('.%s(t_%s)' % (n, n)); chk.append(('g_%s != t_%s' % (n, n), 'SRAM %s %s' % (cn, pin)))
for n, p in pio:
    if p['direction'] == 'output': chk.append(('g_%s != t_%s' % (n, n), 'output port %s' % n))
for b, (k, v) in sorted(tie.items()):
    chk.append(('gd_%d != %s' % (b, ('gd_%d' % v) if k == 'twin' else "1'b%s" % v), 'tie %s %s %s' % (k, sorted(gal[b])[0], sorted(gal[v])[0] if k == 'twin' else v)))
for s in fsm:
    sid = re.sub(r'\W', '_', s)
    chk.append(('~(%s)' % ' | '.join('(dv_%s == %s)' % (sid, code(s, o)) for o, _ in fsm[s]['codes']), 'FSM %s next state is a valid code' % s))
for k, e in enumerate(inv_rule): chk.append(('~nxv_%d' % k, 'inv next state: %s' % e))
W('  gate_top t (%s);' % ',\n    '.join(tconn))
for k, (e, d) in enumerate(chk): W('  assign chk[%d] = valid & (%s);' % (k, e))
W('endmodule')
src = '\n'.join(L).replace('CHKW', str(len(chk)))
open(os.path.join(out, 'miter_top.v'), 'w').write(src + '\n')
with open(os.path.join(out, 'checks.tsv'), 'w') as f:
    for k, (e, d) in enumerate(chk): f.write('%d\t%s\n' % (k, d))
with open(os.path.join(out, 'pairs.tsv'), 'w') as f:
    for i in sorted(nflop): c = cls[i]; f.write('gate\t%s\t%s\t%s\n' % (i, nflop[i]['Q'], ('fsm %s %d' % (c[1], c[2])) if isinstance(c, tuple) else '%s %s' % (c, sorted(gal[pair[i]])[0])))
    for b in sorted(gff): f.write('rtl\t%s\t%s\t%s\n' % (sorted(gal[b])[0], gcls[b], tie.get(b, '')))
R('checks', len(chk))
open(os.path.join(out, 'report.txt'), 'w').write('\n'.join(rep) + '\n'); print('\n'.join(rep))
sys.exit(1 if unr else 0)
