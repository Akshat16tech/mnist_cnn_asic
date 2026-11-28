import sys, os, re, collections, textwrap
import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
S, O, FT = sys.argv[1], sys.argv[2], sys.argv[3]
C = ['max_ss_100C_1v60', 'max_tt_025C_1v80', 'max_ff_n40C_1v95', 'nom_ss_100C_1v60', 'nom_tt_025C_1v80', 'nom_ff_n40C_1v95', 'min_ss_100C_1v60', 'min_tt_025C_1v80', 'min_ff_n40C_1v95']
R = re.compile(r'(-?\d+\.\d+)\s+\((MET|VIOLATED)\)\s*$')
BAR = '#257de0'; WORST = '#f47230'


def load(p):
    v = []
    for l in open(p):
        m = R.search(l.strip())
        if m:
            v.append(float(m.group(1)))
    return v


foot = '\n'.join(textwrap.fill(x, 205) for x in open(FT).read().strip().splitlines())
for side, ttl, hi in (('setup', 'Setup slack per endpoint, p119_final_t1550_s2b at 15.5 ns, 9 corners', None), ('hold', 'Hold slack per endpoint, p119_final_t1550_s2b at 15.5 ns, 9 corners', 1.5)):
    data = {c: load('%s/%s_%s_end.log' % (S, c, side)) for c in C}
    bad = [c for c in C if not len(data[c]) == 3102]
    if bad:
        print('STOP', side, {c: len(data[c]) for c in bad}); sys.exit(1)
    top = hi if hi else max(max(data[c]) for c in C); bw = top / 60.0
    f, axs = plt.subplots(3, 3, figsize=(13, 9.4), sharex=True)
    for ax, c in zip(axs.flat, C):
        s = data[c]; w = min(s)
        drawn = sum(1 for x in s if 0.0 <= x <= top); out = sum(1 for x in s if x > top); below = sum(1 for x in s if x < 0.0)
        hn = ax.hist([x for x in s if 0.0 <= x <= top], bins=[i * bw for i in range(61)], color=BAR, edgecolor='white', linewidth=0.3)[0]
        ax.set_ylim(0, max(max(hn), 1) * 1.6)
        ax.axvline(w, color=WORST, lw=1.2)
        ax.tick_params(labelsize=7)
        ax.set_title('%s: worst %.4f ns' % (c, w), fontsize=8, loc='left')
        box = 'drawn %s' % '{:,}'.format(drawn)
        if out:
            box += '\nabove %.1f ns, not drawn %s' % (top, '{:,}'.format(out))
        if below:
            box += '\nbelow 0 ns %s' % '{:,}'.format(below)
        box += '\ntotal %s' % '{:,}'.format(drawn + out + below)
        ax.text(0.98, 0.95, box, transform=ax.transAxes, ha='right', va='top', fontsize=7, linespacing=1.3,
                bbox=dict(boxstyle='round,pad=0.35', fc='white', ec='#bbbbbb', lw=0.6))
        print(side, c, 'n', len(s), 'worst %.4f' % w, 'drawn', drawn, 'off', out, 'below', below)
    for ax in axs[2]:
        ax.set_xlabel('slack (ns)', fontsize=8)
    for ax in axs[:, 0]:
        ax.set_ylabel('endpoints', fontsize=8)
    f.suptitle(ttl, x=0.06, ha='left', fontsize=11)
    f.text(0.06, 0.012, foot, fontsize=7, color='#555555', va='bottom')
    f.subplots_adjust(bottom=0.15, top=0.92, hspace=0.38)
    p = '%s/fig_slack_%s_s2b.png' % (O, side); f.savefig(p, dpi=200, facecolor='white'); print('wrote', p, os.path.getsize(p))
print('SLACK_FIGS_DONE')
