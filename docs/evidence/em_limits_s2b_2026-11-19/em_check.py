# Worst EM current per class of power-grid segment against the DC limits of the sky130 hd tech LEF.
# usage: python3 em_check.py EM_CSV [EM_CSV ...]
# Currents in the CSV are in A. Wire widths are the narrowest the grid uses on each layer;
# via segments are one via array each and the current is shared by its cuts.
import csv, sys
WIDTH = {'met1': 0.48, 'met4': 1.6, 'met5': 1.6}           # um: rail, core ring (straps are 3.0)
WLIM = {'met1': 2.8, 'met2': 2.8, 'met3': 6.8, 'met4': 6.8, 'met5': 10.17}   # mA per um
VIA = {('met1', 'met2'): ('via', 9, 0.29), ('met2', 'met3'): ('via2', 7, 0.48),
       ('met3', 'met4'): ('via3', 7, 0.48), ('met4', 'met5'): ('via4', 1, 2.49)}  # name, cuts, mA per cut
for f in sys.argv[1:]:
    worst = {}
    r = csv.reader(open(f)); next(r)
    for row in r:
        a, b = sorted((row[0], row[3]))
        i = float(row[6]) * 1e3
        if a == b:
            lim = WLIM[a] * WIDTH[a]; k = a + ' wire'
        else:
            name, cuts, per = VIA[(a, b)]; lim = cuts * per; k = name + ' x%d' % cuts
        if k not in worst or i / lim > worst[k][1]: worst[k] = (i, i / lim, lim, row[1], row[2])
    print('==', f.split('/')[-1])
    for k in sorted(worst, key=lambda k: -worst[k][1]):
        i, s, lim, x, y = worst[k]
        print(' %-10s worst %.4f mA limit %.3f mA share %.1f %% at (%s,%s)' % (k, i, lim, 100 * s, x, y))
