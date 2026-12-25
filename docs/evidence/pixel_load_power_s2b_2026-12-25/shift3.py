import sys
src, dst, wl, per = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4])
hdr = []; t0 = None; last = 0; skip = False; nt = 0; dropped = 0
with open(src, errors='replace') as f, open(dst, 'w') as g:
    for l in f:
        if hdr is not None:
            hdr.append(l)
            if l.split()[:1] == ['$enddefinitions']:
                w = [x.split() for x in hdr]
                i0 = next((i for i, x in enumerate(w) if x[:3] == ['$scope', 'module', 'tb']), None)
                ups = [i for i, x in enumerate(w) if x[:1] == ['$upscope']]
                drop = {i0, ups[-1]} if i0 is not None and ups else set()
                for i, x in enumerate(hdr):
                    if i in drop: continue
                    if w[i][:3] == ['$scope', 'module', 'dut']: x = x.replace('dut', 'mnist_cnn_top', 1)
                    g.write(x)
                print('scope tb removed: %s' % (i0 is not None)); hdr = None
            continue
        if l.startswith('$dumpoff'): skip = True; continue
        if skip:
            dropped += 1
            if l.startswith('$end'): skip = False
            continue
        if l.startswith('#'):
            t = int(l[1:]); t0 = t if t0 is None else t0; last = t - t0; nt += 1; g.write('#%d\n' % last); continue
        g.write(l)
print('%d timestamps, span %d, want %d ps, dumpoff lines dropped %d' % (nt, last, wl * per, dropped))
