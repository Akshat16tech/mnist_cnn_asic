import os, re, subprocess, sys
P, O = sys.argv[1:3]; C = 'sky130_fd_sc_hd__dlygate4sd3_1'
t = open(P + '/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__tt_025C_1v80.lib').read(); a = re.search(r'cell \("?%s"?\)' % C, t).start(); b = re.search(r'\n\s*cell \(', t[a + 9:]); c = t[a:a + 9 + b.start()] if b else t[a:]
nums = lambda s: [float(x) for x in re.findall(r'-?\d[\d.eE+-]*', s)]
def tab(n):
    m = re.search(r'\b%s\s*\([^)]*\)\s*\{(.*?)\}' % n, c, re.S).group(1); g = lambda k: nums(re.search(k + r'\s*\((.*?)\)\s*;', m, re.S).group(1)); v = g('values'); q = len(g('index_2'))
    return g('index_1'), g('index_2'), [v[i:i + q] for i in range(0, len(v), q)]
T = {k: tab(n) for k, n in (('tpd_r', 'cell_rise'), ('tpd_f', 'cell_fall'), ('slew_r', 'rise_transition'), ('slew_f', 'fall_transition'))}
s, l, _ = T['tpd_r']; print('slew_ns load_pF measure liberty_ns spice_ns difference_%'); worst = 0
open(O + '/.spiceinit', 'w').write('set ngbehavior=hsa\nset ng_nomodcheck\n')
for i in (0, len(s) // 2, len(s) - 2):
    for j in (0, len(l) // 2, len(l) - 2):
        r = s[i] / 0.6; f = '%s/d_%d_%d' % (O, i, j)
        open(f + '.cir', 'w').write('''* %s, input slew %g ns 20-80, load %g pF, tt 25C 1.8V
.lib %s/libs.tech/ngspice/sky130.lib.spice tt
.include /home/ak_4682/review_tmp/dlygate_extracted_2026-12-28/par.spice
.temp 25
Vdd vpwr 0 1.8
Vin a 0 pulse(0 1.8 2n %gn %gn %gn %gn)
Xd a 0 0 vpwr vpwr x %s
Cl x 0 %gp
.tran 2p %gn
.meas tran tpd_r trig v(a) val=0.9 rise=1 targ v(x) val=0.9 rise=1
.meas tran tpd_f trig v(a) val=0.9 fall=1 targ v(x) val=0.9 fall=1
.meas tran slew_r trig v(x) val=0.36 rise=1 targ v(x) val=1.44 rise=1
.meas tran slew_f trig v(x) val=1.44 fall=1 targ v(x) val=0.36 fall=1
.end
''' % (C, s[i], l[j], P, r, r, r + 10, 4 * r + 60, C, l[j], 2 * r + 30))
        o = subprocess.run(['ngspice', '-b', f + '.cir'], capture_output=True, text=True, errors='replace', cwd=O, timeout=900); log = o.stdout + o.stderr; open(f + '.log', 'w').write(log)
        for k in T:
            m = re.search(r'^%s\s*=\s*(\S+)' % k, log, re.M | re.I); x = T[k][2][i][j]
            if not m: print(s[i], l[j], k, x, 'NO RESULT'); continue
            y = float(m.group(1)) * 1e9; d = 100 * (y - x) / x; worst = max(worst, abs(d)); print('%.4f %.6f %s %.4f %.4f %.1f' % (s[i], l[j], k, x, y, d))
print('largest difference %.1f %%' % worst)
