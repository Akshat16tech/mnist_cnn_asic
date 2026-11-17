import sys, os
d, base = sys.argv[1:3]
def get(f, key):
    for l in open(f):
        if l.startswith('RESULT ' + key): return float(l.split()[-1])
def ws(f, i):
    v = [float(l.split()[-1]) for l in open(f) if l.startswith('worst slack')]; return v[i]
b = get(base + '/max_ss_100C_1v60.log', 'from_dout max'); pts = {1: b}
for k in (2, 3, 5, 10): pts[k] = get('%s/log/ss_x%d.log' % (d, k), 'from_dout max')
ks = sorted(pts); sl = [(pts[a] - pts[c]) / (c - a) for a, c in zip(ks, ks[1:])]; s = sum(sl) / len(sl)
k0 = 3 + pts[3] * 2 / (pts[3] - pts[5])
print('setup from SRAM dout, max_ss, by multiple of the SS estimate:', ' '.join('x%d %+.4f' % (k, pts[k]) for k in ks))
print('slope per unit multiple:', ' '.join('%.4f' % x for x in sl), 'mean %.4f' % s)
print('break-even %.4f x SS estimate = %.4f x TT; dout arc at break-even %.4f ns' % (k0, k0 * 1.93, k0 * (pts[3] - pts[5]) / 2))
fl = ws('%s/log/ss_x2.log' % d, 0); kc = 1 + (b - fl) / s
print('SRAM path becomes the design worst (other paths %+.4f) at %.4f x SS = %.4f x TT' % (fl, kc, kc * 1.93))
print('SS arcs +10%% / +20%%: %+.4f / %+.4f' % (b - 0.1 * s, b - 0.2 * s))
m = min((get('%s/%s' % (base, f), k + ' min'), f[:-4], k) for f in sorted(os.listdir(base)) if f.endswith('.log') for k in ('to_addr', 'to_din', 'to_ctl'))
print('lowest hold into an SRAM pin over 9 corners %+.4f (%s, %s); fails when the real SRAM hold reaches %+.4f ns' % (m[0], m[1], m[2], -0.034720 + m[0]))
for v in ('ff_tt', 'ff_p0.05', 'ff_p0.10', 'ff_p0.15'): print('%-9s hold into ctl %+.4f, design worst hold %+.4f' % (v, get('%s/log/%s.log' % (d, v), 'to_ctl min'), ws('%s/log/%s.log' % (d, v), 1)))
