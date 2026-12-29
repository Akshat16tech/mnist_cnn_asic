"""The flow from RTL to GDS: tool, version, step numbers and output hash of each stage."""
import re
from figlib import *
from matplotlib.patches import FancyBboxPatch
R = 'pnr/openlane/runs/'; A, B = 'p119_final_t1550', 'p119_final_t1550_s2b'; T = {r[0]: r[1] for r in table('docs/TOOLS.md', '| Tool | Version |', 16)}
K = sorted(d for d in os.listdir(os.path.join(repo, R, A)) if re.match(r'\d\d-', d))
if not K[43].startswith('44-') or not K[-1].startswith('74-'): sys.exit('REFUSE: the parent run does not end at step 74')
V = lambda k: re.match(r'v?[\d.]+\w*|[0-9a-f]{7}', T[k])[0]; O = 'OpenROAD ' + T['OpenROAD'][:7]
def h(p):
    s = hashlib.sha256()
    with open(os.path.join(repo, p), 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''): s.update(b)
    print('source %s sha256 %s' % (p, s.hexdigest()[:16])); return s.hexdigest()[:8]
def st(run, *names):
    k = [d for d in os.listdir(os.path.join(repo, R, run)) if re.match(r'\d\d-', d)]; q = [int(d[:2]) for n in names for d in k if d[3:] == n]
    if len(q) != len(names): sys.exit('REFUSE: steps %s not all in %s' % (names, run))
    return ('steps %02d to %02d' % tuple(q)) if len(q) == 2 else 'step %02d' % q[0]
F = R + B + '/final/'; N = 'mnist_cnn_top'
box = [('RTL and constraints', ['Verilog, SDC'], 'SDC ' + h('syn/constraints_t1550.sdc')),
 ('Synthesis', ['Yosys ' + V('Yosys (inside OpenLane)'), st(A, 'yosys-synthesis')], 'netlist ' + h(R + A + '/06-yosys-synthesis/%s.nl.v' % N)),
 ('Floorplan, power grid', [O, st(A, 'openroad-floorplan', 'odb-addroutingobstructions')], ''), ('Placement', [O, st(A, 'openroad-globalplacementskipio', 'openroad-detailedplacement')], ''),
 ('Clock tree, hold repair', [O, st(A, 'openroad-cts', 'openroad-resizertimingpostcts')], ''), ('Global route, repair', [O, st(A, 'openroad-globalrouting', 'openroad-resizertimingpostgrt')], ''),
 ('Post-route ECO', [O, 'detailed route, antennas'], ''), ('Fill, extraction, STA', [O, st(B, 'openroad-fillinsertion', 'openroad-stapostpnr')], 'netlist %s\nDEF %s' % (h(F + 'nl/%s.nl.v' % N), h(F + 'def/%s.def' % N))),
 ('Stream-out', ['Magic ' + V('Magic'), 'KLayout ' + V('KLayout'), st(B, 'magic-streamout', 'magic-writelef')], 'GDS %s\nLEF %s' % (h(F + 'gds/%s.gds' % N), h(F + 'lef/%s.lef' % N))),
 ('XOR and DRC', ['KLayout ' + V('KLayout'), st(B, 'klayout-xor', 'checker-klayoutdrc')], ''), ('LVS', ['Magic ' + V('Magic'), 'Netgen ' + V('Netgen'), st(B, 'magic-spiceextraction', 'checker-lvs')], ''),
 ('Timing and limits checks', ['OpenLane ' + V('OpenLane 2'), st(B, 'checker-setupviolations', 'checker-maxcapviolations')], '')]
fig, ax = plt.subplots(figsize=(11, 6.5)); fig.subplots_adjust(left=0.01, right=0.99, top=0.91, bottom=0.09); ax.axis('off'); ax.set_xlim(0, 120); ax.set_ylim(0, 68)
def draw(x, y, w, g, t, l, o, c): ax.add_patch(FancyBboxPatch((x, y), w, g, boxstyle='round,pad=0,rounding_size=0.9', fc='white', ec=c, lw=1.5)); ax.text(x + w / 2, y + g - 2.2, t, ha='center', va='center', fontsize=8.2); ax.text(x + w / 2, y + g - 4.4, '\n'.join(l), ha='center', va='top', fontsize=7, color=SOFT, linespacing=1.4); ax.text(x + w / 2, y + 1, o, ha='center', va='bottom', fontsize=7, linespacing=1.4)
for i, (t, l, o) in enumerate(box):
    x, y = 1 + 20.1 * (i % 6), 39 if i < 6 else 18; draw(x, y, 17.4, 15, t, l, o, BLUE if i < 6 else ORANGE)
    if i % 6 < 5: ax.annotate('', (x + 20.1, y + 7.5), (x + 17.4, y + 7.5), arrowprops=dict(arrowstyle='-|>', color=INK, lw=1.3, shrinkA=0, shrinkB=0))
ax.plot([110.2, 110.2, 9.7], [39, 36, 36], color=INK, lw=1.3); ax.annotate('', (9.7, 33), (9.7, 36.1), arrowprops=dict(arrowstyle='-|>', color=INK, lw=1.3, shrinkA=0, shrinkB=0))
draw(84.5, 58.5, 34.4, 8, 'Detailed route, first signoff', ['of the parent run, steps 44 to 74'], '', BLUE); ax.annotate('', (110.2, 58.5), (110.2, 54), arrowprops=dict(arrowstyle='-|>', color=INK, lw=1.3, shrinkA=0, shrinkB=0))
ax.text(1, 56, 'Run ' + A, fontsize=8, color=BLUE, va='center'); ax.text(12, 34.7, 'ECO outside the flow, from the step 43 database; then run ' + B, fontsize=8, color=ORANGE, va='center')
for i, (t, l) in enumerate((('RTL simulation', 'Verilator %s, cocotb %s' % (V('Verilator'), V('cocotb'))), ('RTL to netlist proof', 'Yosys %s, yosys-abc' % re.match(r'[\d.]+', T['Yosys (native)'])[0]), ('SDF gate simulation', 'OSS-CVC ' + V('OSS-CVC')), ('AXI slave formal proof', 'SymbiYosys ' + V('SymbiYosys')), ('Magic DRC', 'Magic ' + V('Magic')))): draw(1 + 24.1 * i, 3, 21.4, 8, t, [l], '', AQUA)
ax.text(1, 13, 'Checks outside the flow', fontsize=8, color='#008a6f', va='center')
fig.text(0.01, 0.045, 'Hashes are the first 8 hex digits of the sha256 of the file. Flow: OpenLane %s, sky130A, open_pdks 0fe599b2. Checker and report steps between the ranges are left out.' % V('OpenLane 2'), fontsize=7.5)
save(fig, 'fig_flow_s2b.png', 'From RTL to GDS, ' + LAY, 'docs/TOOLS.md, the step folders of both runs, and their files (not in git)')
