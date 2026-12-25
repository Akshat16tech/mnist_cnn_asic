"""Which SRAMs and which registers each CNN stage uses, one die per stage."""
from matplotlib.patches import Rectangle
from deflib import *
A, Y = 'docs/ARCHITECTURE.md', 'docs/evidence/ledger_checks_s2b_2026-12-01c/README.md'; T = table(A, '| Phase | Reads | Writes |', 6); c = comps(); s = srams(c); pos = {x[0]: x[2:4] for x in c}
if [r[0] for r in T] != ['CONV1', 'POOL1', 'CONV2', 'POOL2', 'FC1', 'FC2'] or 'fc2 is not requantized' not in read(A): sys.exit('REFUSE: ARCHITECTURE.md differs')
if 'Tails: 5 x 7 x 8 = 280 plus 6 x 32 = 192, so 472 flops' not in read(Y): sys.exit('REFUSE: ' + Y)
ff = {n for n, m, *_ in c if re.match(r'sky130_fd_sc_hd__e?df', m)}; g = {k: [] for k in ('conv', 'pool', 'fc', 'requantizer', 'fc2_buf')}; tail = {'conv': 0, 'fc2_buf': 0}
for n, b in nets():
    for i, p in re.findall(r'\( (\S+) (\S+) \)', b.split('+', 1)[0]):
        if p != 'Q' or i not in ff: continue
        k = 'conv' if n.startswith(('u_conv.', 'conv_out_')) else 'pool' if n.startswith(('mp_', 'pool_out')) else 'fc' if n.startswith(('u_fc.', 'fc_out_acc')) else 'requantizer' if n.startswith('u_fsm.rq_') else 'fc2_buf' if n.startswith('u_fsm.fc2_buf') else ''
        e = re.search(r'(wbank_\d|act_bank|fc2_buf)\[(\d+)\]\[', n)
        if e and int(e[2]) > (9 if k == 'fc2_buf' else 8): tail[k] += 1
        elif k: g[k].append(pos[i])
print('flops', len(ff), {k: len(v) for k, v in g.items()}, 'left out', tail)
if len(ff) != 2753 or not all(g.values()) or tail != {'conv': 280, 'fc2_buf': 192} or len(g['fc2_buf']) != 320: sys.exit('REFUSE: the register groups are not as expected')
def ids(t):
    q = set()
    for u, v in re.findall(r'\[(\d)\](?: to \[(\d)\])?', t): q |= set(range(int(u), int(v or u) + 1))
    return q
def name(n): k = re.search(r'feat_buf.g_sram\[(\d)\]', n); return int(k[1]) if k else 'image' if 'img' in n else 'weights'
fig, ax = plt.subplots(2, 3, figsize=(12, 8.9)); fig.subplots_adjust(left=0.01, right=0.99, top=0.9, bottom=0.1, wspace=0.03, hspace=0.12); held = {}
for a, r in zip(ax.flat, T):
    st = r[0].lower(); rd, wr = {}, {}
    for w in r[1].split('; '):
        if w == 'image_buffer': rd['image'] = 'image'
        elif w == 'weight_buffer': rd['weights'] = 'weights'
        else: q, t = held[w]; rd.update({k: t + ' output' for k in q})
    if r[2].startswith('feature bank'): wr = {k: st + ' output' for k in ids(r[4])}; held[r[2]] = (ids(r[4]), st)
    use = [st[:-1]] + (['requantizer'] if st in ('conv1', 'conv2', 'fc1') else []); die(a, s, bar=st == 'conv1'); print(st, 'reads', rd, 'writes', wr, 'uses', use)
    if set(rd) & set(wr): sys.exit('REFUSE: one SRAM is read and written in ' + st)
    for n, m, x, y, o in s:
        k = name(n); d = (BLUE, '#d6e8fb', 'read') if k in rd else (ORANGE, '#fde0d3', 'write') if k in wr else None
        if d: a.add_patch(Rectangle((x, y), SW, SH, fc=d[1], ec=d[0], lw=1.6, zorder=2)); a.text(x + SW / 2, y + SH / 2, d[2] + '\n' + (rd.get(k) or wr[k]).replace(' ', '\n'), ha='center', va='center', fontsize=8, linespacing=1.3, zorder=3)
    for k, col in [(use[0], INK)] + [(u, AQUA) for u in use[1:]] + ([('fc2_buf', ORANGE)] if st == 'fc2' else []): a.scatter(*zip(*g[k]), s=3.5, color=col, lw=0, zorder=4)
    a.set_title(st)
n = {k: format(len(v), ',') for k, v in g.items()}
fig.text(0.01, 0.033, 'Blue: SRAMs the stage reads. Orange: SRAMs it writes. Grey: not used by the stage. Black dots: the registers of the block that computes the stage: %s for conv, %s for pooling, %s for fc.\nGreen dots: the %s registers of the shared requantizer, used after conv1, conv2 and fc1. In fc2 the orange dots are the %s registers of fc2_buf, which hold the 10 outputs.\nNot drawn: 472 registers that synthesis added past the array sizes in the RTL, 280 in conv and 192 in fc2_buf (ledger_checks_s2b_2026-12-01c).' % (n['conv'], n['pool'], n['fc'], n['requantizer'], n['fc2_buf']), fontsize=8)
save(fig, 'fig_stage_map_s2b.png', 'What each CNN stage reads, writes and uses, ' + LAY, SRC + '; ' + A + '; ledger_checks_s2b_2026-12-01c/README.md')
