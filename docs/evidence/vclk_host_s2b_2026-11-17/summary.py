import sys, json, glob, os
mode, O = sys.argv[1], sys.argv[2]
C = 'max_ss_100C_1v60 min_ss_100C_1v60 nom_ss_100C_1v60 max_tt_025C_1v80 min_tt_025C_1v80 nom_tt_025C_1v80 max_ff_n40C_1v95 min_ff_n40C_1v95 nom_ff_n40C_1v95'.split()
def res(p, c):
    d = {}
    for l in open('%s/%s/%s.log' % (O, p, c)):
        if l.startswith('RESULT '): k, v = l.split()[1:3]; d[k] = v
    return d
if mode == 'gate':
    m = json.load(open(sys.argv[3])); bad = 0
    for c in C:
        r = res('record', c)
        for k in ('setup', 'hold'):
            f = m['timing__%s__ws__corner:%s' % (k, c)]; ok = abs(float(r[k]) - f) <= 0.0001; bad += not ok
            print('GATE %-18s %-5s flow %.4f here %s %s' % (c, k, f, r[k], 'ok' if ok else 'DIFF'))
    print('GATE differences', bad); sys.exit(1 if bad else 0)
if mode == 'lat':
    t = {}
    for c in C:
        F = [l.split() for l in open('%s/record/%s.sinks' % (O, c)) if l.startswith('F ')]
        S = [l.split() for l in open('%s/record/%s.sinks' % (O, c)) if l.startswith('S ')]
        t[c] = (len(F), min(float(x[3]) for x in F), max(float(x[2]) for x in F), len(S), min(float(x[3]) for x in S), max(float(x[2]) for x in S))
        print('LAT %-18s flops %d min %.4f max %.4f  sram pins %d min %.4f max %.4f' % ((c,) + t[c]))
    print('EARLY %.4f LATE %.4f' % (t['min_ff_n40C_1v95'][1], t['max_ss_100C_1v60'][2]))
if mode == 'table':
    print('%-18s %s' % ('corner', ' '.join('%-17s' % k for k in ('setup', 'hold', 'in_setup', 'in_hold', 'out_setup', 'out_hold'))))
    for c in C:
        a, b = res('record', c), res('variant', c)
        print('%-18s %s' % (c, ' '.join('%-17s' % ('%s>%s' % (a[k], b[k])) for k in ('setup', 'hold', 'in_setup', 'in_hold', 'out_setup', 'out_hold'))))
