# v2: fixes a Python 3.10 f-string syntax error in hand_calcs.py (whose committed output is empty). Hand checks against run so_3660582 (nom_tt): clock switching power = (wire C + sink pin C) x V^2 x f, and Elmore delay of net _00007_ vs its SDF interconnect delay.
import re, sys, glob, collections
R = 'pnr/openlane/runs/so_3660582'; S = glob.glob(f'{R}/*-openroad-stapostpnr')[0]
SP = glob.glob(f'{R}/final/spef/nom/*.spef')[0]; NL = glob.glob(f'{R}/final/nl/*.nl.v')[0]; SDF = glob.glob(f'{S}/nom_tt_025C_1v80/*.sdf')[0]
PDK = '/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref'
LIB = open(f'{PDK}/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__tt_025C_1v80.lib').read() + open(f'{PDK}/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib').read()
V, f = 1.8, 1 / 30e-9
cache = {}
def pcap(cell, pin):
    if (cell, pin) not in cache:
        i = LIB.find(f'cell ("{cell}")'); i = LIB.find(f'cell ({cell})') if i < 0 else i; v = None
        if i >= 0:
            seg = LIB[i:i + 400000]; j = re.search(r'\bpin\s*\(\s*"?%s"?\s*\)' % re.escape(pin), seg)
            if j: v = float(re.search(r'\bcapacitance\s*:\s*([0-9.eE+-]+)', seg[j.end():j.end() + 3000])[1])
        cache[(cell, pin)] = v
    return cache[(cell, pin)]
names = {}; clk_wire = 0.0; tgt = None; cur = None; sec = None; cunit = None
for line in open(SP):
    t = line.split()
    if not t: continue
    if t[0] == '*C_UNIT': cunit = t[1:]
    if cur is None and tgt is None and len(t) == 2 and re.fullmatch(r'\*\d+', t[0]): names[t[0]] = t[1]; continue
    if t[0] == '*D_NET':
        n = names.get(t[1], t[1])
        if n == 'clk' or n.startswith('clknet'): clk_wire += float(t[2])
        cur = {'n': n, 'tot': float(t[2]), 'conn': [], 'cap': collections.defaultdict(float), 'res': []} if n == '_00007_' else None; sec = None; continue
    if cur is not None:
        if t[0] in ('*CONN', '*CAP', '*RES'): sec = t[0]
        elif t[0] == '*END': tgt = cur; cur = None
        elif sec == '*CONN' and t[0] in ('*I', '*P'): cur['conn'].append((t[1], t[2]))
        elif sec == '*CAP' and len(t) == 3: cur['cap'][t[1]] += float(t[2])
        elif sec == '*RES' and len(t) == 4: cur['res'].append((t[1], t[2], float(t[3])))
assert cunit == ['1', 'PF'], cunit
nl = open(NL).read(); OUT = {'X','Y','Q','Q_N','LO','HI','dout0','dout1'}; PWR = {'VPWR','VGND','VPB','VNB','vccd1','vssd1'}
loads = collections.defaultdict(list); cellof = {}
for cell, name, body in re.findall(r'^\s*(sky130_\w+)\s+(\\\S+\s|\S+)\s*\((.*?)\);', nl, re.M | re.S):
    cellof[name.strip().lstrip('\\')] = cell
    for p, v in re.findall(r'\.(\w+)\(\s*([^()]*?)\s*\)', body):
        if p in OUT or p in PWR: continue
        for n in re.findall(r"\\\S+|[A-Za-z_][\w$.\[\]]*", v.strip('{} ')): loads[n.lstrip('\\').strip()].append((cell, p))
pins = [pcap(c, p) for n, ls in loads.items() if n == 'clk' or n.startswith('clknet') for c, p in ls]
assert None not in pins
pin_c = sum(pins); rpt = open(f'{S}/nom_tt_025C_1v80/power.rpt').read()
clk_sw = float(re.search(r'^Clock\s+\S+\s+(\S+)', rpt, re.M)[1])
hand = (clk_wire + pin_c) * 1e-12 * V * V * f
print(f'1. Clock switching power, nom_tt: sinks {len(pins)}, wire C {clk_wire:.3f} pF (SPEF), pin C {pin_c:.3f} pF (Liberty)')
print(f'   hand (wire + pin) x {V}^2 x {f/1e6:.2f} MHz = {hand*1e3:.3f} mW; report Clock switching {clk_sw*1e3:.3f} mW; difference {100*(hand-clk_sw)/clk_sw:+.1f}%')
real = lambda pin: (names.get(pin.rsplit(':', 1)[0], pin.rsplit(':', 1)[0]).replace('\\', ''), pin.rsplit(':', 1)[1])
drv = [p for p, d in tgt['conn'] if d == 'O'][0]; ld = [p for p, d in tgt['conn'] if p != drv][0]
(di, dp), (li, lp) = real(drv), real(ld); lcap = pcap(cellof[li], lp) * 1e-12
adj = collections.defaultdict(list)
for a, b, r in tgt['res']: adj[a].append((b, r)); adj[b].append((a, r))
par = {drv: (None, 0)}; order = [drv]
for u in order:
    for v, r in adj[u]:
        if v not in par: par[v] = (u, r); order.append(v)
capF = {k: v * 1e-12 for k, v in tgt['cap'].items()}; capF[ld] = capF.get(ld, 0) + lcap
down = collections.defaultdict(float)
for u in reversed(order):
    down[u] += capF.get(u, 0)
    if par[u][0] is not None: down[par[u][0]] += down[u]
el = 0; u = ld
while par[u][0] is not None: p, r = par[u]; el += r * down[u]; u = p
sdf = next(l.strip() for l in open(SDF) if 'INTERCONNECT' in l and f'{di}.{dp}' in l.replace('\\', '') and f'{li}.{lp}' in l.replace('\\', ''))
print(f'2. Elmore, net _00007_: {di}/{dp} -> {li}/{lp} ({cellof[li]}, pin C {lcap*1e15:.3f} fF); wire C {tgt["tot"]*1e3:.3f} fF over {len(tgt["res"])} resistors, {sum(r for *_, r in tgt["res"]):.2f} ohm')
print(f'   hand Elmore {el*1e12:.3f} ps; SDF: {sdf}  (SDF resolution 1 ps)')
print('3. Total power per corner (power.rpt Total, mW):')
for c in sorted(glob.glob(f'{S}/*_*_*/power.rpt')):
    tot = float(re.search(r'^Total\s+\S+\s+\S+\s+\S+\s+(\S+)', open(c).read(), re.M)[1])
    print(f'   {c.split("/")[-2]:18} {tot*1e3:.3f}')
