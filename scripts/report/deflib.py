"""Reads the final DEF of s2b for the layout figures. All lengths in um."""
import re
from figlib import *
D = 'pnr/openlane/runs/p119_final_t1550_s2b/final/def/mnist_cnn_top.def'; SRC = 'p119_final_t1550_s2b/final/def/mnist_cnn_top.def (be593eb9765b4790, not in git)'
W, H, SW, SH = 2084.08, 2058.56, 455.3, 446.46; LAYERS = ['li1', 'met1', 'met2', 'met3', 'met4', 'met5']
txt = read(D)
if hashlib.sha256(txt.encode()).hexdigest()[:16] != 'be593eb9765b4790': sys.exit('REFUSE: the DEF is not the one of the layout of record')
if 'UNITS DISTANCE MICRONS 1000 ;' not in txt or 'DIEAREA ( 0 0 ) ( 2084080 2058560 ) ;' not in txt: sys.exit('REFUSE: units or die differ')
def sec(n): i = txt.index('\n%s ' % n); return txt[txt.index('\n', i + 1) + 1:txt.index('\nEND ' + n, i)]
def comps(): return [(n.replace('\\', ''), m, int(x) / 1000, int(y) / 1000, o) for n, m, x, y, o in re.findall(r'^ *- (\S+) (\S+) .*?(?:PLACED|FIXED) \( (-?\d+) (-?\d+) \) (\w+)', sec('COMPONENTS'), re.M)]
def wires(b):
    for l in b.split('\n'):
        m = re.match(r'\s*(?:\+ (?:ROUTED|FIXED)|NEW) (\w+)', l)
        if m:
            p = []
            for x, y in re.findall(r'\( (\S+) (\S+)(?: \S+)? \)', re.sub(r'RECT \([^)]*\)', '', l)): p.append((p[-1][0] if x == '*' else int(x) / 1000, p[-1][1] if y == '*' else int(y) / 1000))
            yield m[1], p, l
def nets(n='NETS'):
    for b in re.split(r'^ *- ', sec(n), flags=re.M)[1:]: yield b.split(None, 1)[0].replace('\\', ''), b
def srams(c):
    s = [x for x in c if x[1].startswith('sky130_sram_1kbyte')]
    if len(s) != 11: sys.exit('REFUSE: %d SRAMs' % len(s))
    return s
def die(a, s, fill='#f1f1f1', bar=True):
    from matplotlib.patches import Rectangle
    a.add_patch(Rectangle((0, 0), W, H, fc='none', ec='#8a8a8a', lw=1))
    for x in s: a.add_patch(Rectangle((x[2], x[3]), SW, SH, fc=fill, ec='#b5b5b5', lw=0.7, zorder=0.5 if fill != 'none' else 3))
    if bar: a.plot([0, 500], [-60, -60], color=INK, lw=2, solid_capstyle='butt', clip_on=False); a.text(520, -60, '500 um', va='center', fontsize=7)
    a.set_xlim(-15, W + 15); a.set_ylim(-100, H + 15); a.set_aspect('equal'); a.axis('off')
