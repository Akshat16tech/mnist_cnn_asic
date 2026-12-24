"""Shared by fig_*_s2b.py. Usage: python3 fig_NAME_s2b.py REPO OUTDIR"""
import hashlib, os, sys
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
repo, out = sys.argv[1:3]
BLUE, ORANGE, AQUA, INK, SOFT, GRID = '#257de0', '#f47230', '#00b894', '#191919', '#666666', '#e7e7e7'
LAY = 's2b (p119_final_t1550_s2b, 15.5 ns)'
plt.rcParams.update({'font.family': 'DejaVu Sans', 'font.size': 8.5, 'text.color': INK, 'axes.edgecolor': '#c2c2c2', 'axes.labelcolor': SOFT, 'xtick.color': SOFT, 'ytick.color': INK, 'axes.titlesize': 9.5, 'axes.titlelocation': 'left', 'axes.spines.top': False, 'axes.spines.right': False, 'axes.axisbelow': True})
def read(p):
    b = open(os.path.join(repo, p), 'rb').read(); print('source %s sha256 %s' % (p, hashlib.sha256(b).hexdigest()[:16])); return b.decode()
def table(p, head, rows):
    ls = read(p).split('\n'); i = next(k for k, l in enumerate(ls) if l.startswith(head)) + 2; r = []
    while i < len(ls) and ls[i].startswith('|'): r.append([c.strip() for c in ls[i].strip('|').split('|')]); i += 1
    if len(r) != rows: sys.exit('REFUSE: %s has %d rows under "%s", expected %d' % (p, len(r), head, rows))
    return r
num = lambda s: float(s.replace(',', '').replace('+', ''))
def save(fig, name, title, src):
    fig.suptitle(title, x=0.01, y=0.985, ha='left', fontsize=11); fig.text(0.01, 0.012, 'Source: ' + src, fontsize=7, color=SOFT)
    p = os.path.join(out, name); fig.savefig(p, dpi=160, facecolor='white'); print('wrote %s sha256 %s, %d bytes' % (name, hashlib.sha256(open(p, 'rb').read()).hexdigest(), os.path.getsize(p)))
