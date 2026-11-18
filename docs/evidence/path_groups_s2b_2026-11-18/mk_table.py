import sys, os
d = sys.argv[1]
CORN = [('max_ss', 'max_ss_100C_1v60'), ('nom_ss', 'nom_ss_100C_1v60'), ('min_ss', 'min_ss_100C_1v60'),
        ('max_tt', 'max_tt_025C_1v80'), ('nom_tt', 'nom_tt_025C_1v80'), ('min_tt', 'min_tt_025C_1v80'),
        ('max_ff', 'max_ff_n40C_1v95'), ('nom_ff', 'nom_ff_n40C_1v95'), ('min_ff', 'min_ff_n40C_1v95')]
GRP = ['all', 'reg2reg', 'reg2sram', 'sram2reg', 'in2reg', 'in2sram', 'reg2out', 'sram2out']
pg = {}
for short, full in CORN:
    for l in open(os.path.join(d, full + '.log'), errors='replace'):
        w = l.split()
        if w[:1] != ['PG'] or len(w) < 5 or w[4] == 'none' or w[3] == 'ERR':
            continue
        pg.setdefault((short, w[1], w[2]), []).append((int(w[3]), float(w[4]), w[5], w[6]))
out = []
for title, mode in (('setup', 'max'), ('hold', 'min')):
    out.append('%s: worst / second-worst slack (ns), corners %s' % (title, ' '.join(c for c, _ in CORN)))
    for g in GRP:
        cells = []
        for c, _ in CORN:
            v = sorted(pg.get((c, g, mode), []))
            if not v:
                cells.append('-/-')
            else:
                s = ['%.3f' % x[1] for x in v[:2]]
                cells.append('/'.join(s + ['-'] * (2 - len(s))))
        out.append('%-10s%s' % (g, ' '.join(cells)))
out.append('Worst paths at max_ss (setup) and max_ff (hold):')
for g in GRP:
    for c, mode in (('max_ss', 'max'), ('max_ff', 'min')):
        for i, s, sp, ep in sorted(pg.get((c, g, mode), [])):
            out.append('%-10s%s %d %.4f %s %s' % (g, mode, i, s, sp, ep))
print('\n'.join(out))
