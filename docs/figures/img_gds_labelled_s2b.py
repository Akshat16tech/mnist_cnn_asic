# Layer coverage table, DEF cross-check, labelled full-die figure and FIGURES.md (read-only on the run).
#   python3 img_gds_labelled_s2b.py <outdir> <def> <s1532 img dir> <gds> <gds sha16> <lyp> <lyp sha16> <klayout cmd file>
import sys, os, re, json, hashlib
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt, matplotlib.image as mpimg, matplotlib.patches as pa
O, DEF, OLD, GDS, GSHA, LYP, LSHA, CMDF = sys.argv[1:9]; NS = int(sys.argv[9]) if len(sys.argv) > 9 else 11
MAXB = 5 * 1024 * 1024
geo = json.load(open(os.path.join(O, 'geometry.json')))
rb = geo['render_box']; die = geo['die']
def sha16(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()[:16]
# 1. which layer paints the core solid
rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(O, 'layers.tsv'))][1:]
def cov(p):
    a = mpimg.imread(p)[..., :3]; h, w = a.shape[:2]
    fx = lambda x: int(round((x - rb[0]) / (rb[2] - rb[0]) * w)); fy = lambda y: int(round((rb[3] - y) / (rb[3] - rb[1]) * h))
    a = a[fy(die[3]):fy(die[1]), fx(die[0]):fx(die[2])]
    nz = (a.sum(axis=2) > 0.05); c = a[nz].mean(axis=0) if nz.any() else [0, 0, 0]
    return nz.mean(), '#%02x%02x%02x' % tuple(int(255 * v) for v in c)
tab = []
for r in rows:
    k, l, d, name, fill, dither, vis, has = r
    p = os.path.join(O, 'solo', '%02d_%s_%s.png' % (int(k), l, d))
    if os.path.exists(p): c, mc = cov(p); tab.append((c, int(l), int(d), name, fill, dither, vis, mc))
tab.sort(reverse=True)
print('== per-layer coverage of the die (solo renders, 300 px), top 15:')
print('   coverage  layer   name                      lyp fill  dither  visible  drawn colour')
for c, l, d, name, fill, dither, vis, mc in tab[:15]:
    print('   %6.1f %%  %3d/%-3d %-25s %-9s %-7s %-8s %s' % (100 * c, l, d, name[:25], fill, dither, vis, mc))
def ismag(h): r, g, b = int(h[1:3], 16), int(h[3:5], 16), int(h[5:7], 16); return r > 200 and g < 80 and b > 200
sus = [t for t in tab if t[0] > 0.5 and ismag(t[7])]
print('== layers covering > 50 %% of the die and drawn magenta: %s' % (['%d/%d %s (%.1f %%)' % (t[1], t[2], t[3], 100 * t[0]) for t in sus] or 'none'))
met1_solid = any((t[1], t[2]) == (68, 20) for t in sus)
# 2. DEF: die, units, SRAM components, pins
T = open(DEF, errors='replace').read()
u = float(re.search(r'UNITS DISTANCE MICRONS (\d+)', T).group(1))
da = [float(x) / u for x in re.search(r'DIEAREA\s*\(\s*(-?\d+)\s+(-?\d+)\s*\)\s*\(\s*(-?\d+)\s+(-?\d+)\s*\)', T).groups()]
comp = T[T.index('\nCOMPONENTS'):T.index('END COMPONENTS')]
S = []
for m in re.finditer(r'-\s+(\S+)\s+(sky130_sram_1kbyte_1rw1r_8x1024_8)\s+[^;]*?\+\s*(?:FIXED|PLACED)\s*\(\s*(-?\d+)\s+(-?\d+)\s*\)\s*(\S+)', comp):
    S.append(dict(name=m.group(1).replace('\\', ''), x=int(m.group(3)) / u, y=int(m.group(4)) / u, orient=m.group(5)))
gb = geo['sram']; W = gb[0]['box'][2] - gb[0]['box'][0]; H = gb[0]['box'][3] - gb[0]['box'][1]
ok = 0
for s in S:
    w, h = (H, W) if s['orient'] in ('E', 'W', 'FE', 'FW') else (W, H)
    s['box'] = [s['x'], s['y'], s['x'] + w, s['y'] + h]
    s['gds'] = any(all(abs(a - b) < 0.011 for a, b in zip(s['box'], g['box'])) for g in gb)
    ok += s['gds']
print('== DEF: units %g, die %.2f x %.2f um; %d SRAM components, %d of them match a GDS instance box within 0.01 um (GDS has %d)' % (u, da[2] - da[0], da[3] - da[1], len(S), ok, len(gb)))
for s in sorted(S, key=lambda s: (s['x'], s['y'])): print('   %-36s %-3s at %.2f %.2f %.2f %.2f  %s' % (s['name'], s['orient'], s['box'][0], s['box'][1], s['box'][2], s['box'][3], 'GDS match' if s['gds'] else 'NO GDS MATCH'))
pins = T[T.index('\nPINS'):T.index('END PINS')]
P = []
for rec in pins.split(';'):
    m = re.search(r'-\s+(\S+)', rec); q = re.search(r'\+\s*(?:PLACED|FIXED|COVER)\s*\(\s*(-?\d+)\s+(-?\d+)\s*\)', rec)
    if m and q: P.append((m.group(1).replace('\\', ''), int(q.group(1)) / u, int(q.group(2)) / u))
def side(x, y):
    t = 0.01 * (da[2] - da[0])
    return 'W' if x - da[0] < t else 'E' if da[2] - x < t else 'S' if y - da[1] < t else 'N' if da[3] - y < t else 'inner'
sides = {}
for n, x, y in P: sides.setdefault(side(x, y), []).append(n)
print('== DEF pins: %d; per edge %s' % (len(P), {k: len(v) for k, v in sorted(sides.items())}))
wy = sorted(y for n, x, y in P if side(x, y) == 'W')
ok_all = ok == len(S) == len(gb) == NS and abs((da[2] - da[0]) - (die[2] - die[0])) < 0.01
if ok_all == False: print('== FAIL: DEF and GDS disagree (macro boxes or die); labelled figure not made'); sys.exit(1)
# 3. labelled figure
base = 'img_gds_full_metal_no_met1.png' if met1_solid else 'img_gds_full_metal.png'
img = mpimg.imread(os.path.join(O, base))
fig = plt.figure(figsize=(8, 8), dpi=300); ax = fig.add_axes([0, 0, 1, 1]); ax.imshow(img, extent=[rb[0], rb[2], rb[1], rb[3]], interpolation='lanczos'); ax.set_xlim(rb[0], rb[2]); ax.set_ylim(rb[1], rb[3]); ax.axis('off')
for s in S:
    b = s['box']; ax.add_patch(pa.Rectangle((b[0], b[1]), b[2] - b[0], b[3] - b[1], fill=False, ec='#00e5ff', lw=1.2))
    lab = s['name'].replace('.u_sram', '')
    ax.text((b[0] + b[2]) / 2, (b[1] + b[3]) / 2, '%s\n%s' % (lab, s['orient']), ha='center', va='center', color='white', fontsize=6.5, family='monospace', bbox=dict(fc='black', ec='none', alpha=0.75, pad=1.5))
x0, y0 = da[0] + 60, da[1] + 30
ax.add_patch(pa.Rectangle((x0, y0), 500, 12, fc='white', ec='black', lw=0.5)); ax.text(x0 + 250, y0 + 22, '500 um', ha='center', va='bottom', color='white', fontsize=7, bbox=dict(fc='black', ec='none', alpha=0.75, pad=1))
ax.text((da[0] + da[2]) / 2, da[3] + 8, 'die %.0f x %.0f um (p119_final_t1550_s2b final GDS)' % (da[2] - da[0], da[3] - da[1]), ha='center', va='bottom', color='white', fontsize=7)
if wy:
    ax.plot([da[0] - 15, da[0] - 15], [wy[0], wy[-1]], color='#ffd400', lw=2)
    bases = sorted(set(re.sub(r'\[.*', '', n) for n, x, y in P if side(x, y) == 'W'))
    print('== west-edge pin names (buses collapsed): %s' % ' '.join(bases))
    short = ', '.join(bases[:5]) + (', ... (%d names)' % len(bases) if len(bases) > 5 else '')
    ax.text(da[0] + 20, (wy[0] + wy[-1]) / 2, 'I/O pins: west edge, %d pins\n%s\ny %.0f-%.0f um' % (len(wy), short, wy[0], wy[-1]), color='#ffd400', fontsize=6.5, rotation=90, ha='left', va='center', bbox=dict(fc='black', ec='none', alpha=0.75, pad=1))
nx = sorted(x for n, x, y in P if side(x, y) == 'N')
if nx:
    ax.plot([nx[0], nx[-1]], [da[3] - 8, da[3] - 8], color='#ffd400', lw=2)
    nb = sorted(set(re.sub(r'\[.*', '', n) for n, x, y in P if side(x, y) == 'N'))
    print('== north-edge pin names (buses collapsed): %s' % ' '.join(nb))
    ax.text((nx[0] + nx[-1]) / 2, da[3] - 20, 'I/O pins: north edge, %d pins, x %.0f-%.0f um' % (len(nx), nx[0], nx[-1]), ha='center', va='top', color='#ffd400', fontsize=6.5, family='monospace')
key = [('met1', '#0000ff'), ('met2', '#ff00ff'), ('met3', '#00ffff'), ('met4', '#5e00e6'), ('met5', '#d9cc00')]  # fill colours of 68/20 to 72/20 in sky130A.lyp
for i, (n, c) in enumerate(key):
    kx = da[0] + 760 + 200 * i; ax.add_patch(pa.Rectangle((kx, da[1] - 32), 50, 18, fc=c, ec='white', lw=0.6)); ax.text(kx + 60, da[1] - 23, n, ha='left', va='center', color='white', fontsize=7)
lp = os.path.join(O, 'img_gds_full_labelled.png')
for d in (300, 225, 175):
    fig.savefig(lp, dpi=d, facecolor='black'); n = os.path.getsize(lp)
    print('== img_gds_full_labelled.png: %d px, %.2f MB (base %s)' % (8 * d, n / 1048576.0, base))
    if n < MAXB: break
else: print('== FAIL: labelled figure over 5 MB'); sys.exit(1)
sys.exit(0)  # s2b: labelled figure only
# 4. zoom macro and FIGURES.md
zl = [l for l in open(os.path.join(OLD, 'render_log.txt')) if l.startswith('zoom window')][0]
zw = [float(x) for x in re.findall(r'-?\d+\.\d+', zl)]
zs = [s for s in S if abs(s['box'][0] - (zw[0] + 30)) < 0.011 and abs(s['box'][1] - (zw[1] + 30)) < 0.011]
zn = zs[0]['name'] if zs else 'NOT FOUND'
print('== zoom image: lower-left corner of %s (%s) at %.2f %.2f um; window %.2f %.2f %.2f %.2f um' % (zn, zs[0]['orient'] if zs else '?', zw[0] + 30, zw[1] + 30, zw[0], zw[1], zw[2], zw[3]))
cmd = open(CMDF).read().strip()
F = ['# Figures (F2): layout images of the 19 ns signoff database', '',
     'Source for every image: `%s` (sha256 first 16: `%s`), the p63_19ns_eco final GDS. Layer colours: `%s` (sha256 first 16: `%s`). DEF used for labels and the cross-check: `%s` (sha256 first 16: `%s`).' % (GDS, GSHA, LYP, LSHA, DEF, sha16(DEF)), '',
     'Coordinates are in um from the DEF and GDS; all %d SRAM boxes in the DEF match the GDS instance boxes within 0.01 um. Die %.0f x %.0f um. Pins: %s.' % (len(S), da[2] - da[0], da[3] - da[1], ', '.join('%s %d' % (k, len(v)) for k, v in sorted(sides.items()))), '',
     '| file | what | how | size |', '|---|---|---|---|']
def sz(f): return '%.2f MB' % (os.path.getsize(f) / 1048576.0)
for f, what, how in (
    (os.path.join(OLD, 'img_gds_full.png'), 'whole die, all layers', 'render.py (step 1532), all lyp layers, full hierarchy, 2400 px; the standard-cell area renders as solid magenta (%s)' % (', '.join('%d/%d %s' % (t[1], t[2], t[3]) for t in sus) or 'layer not identified')),
    (os.path.join(OLD, 'img_gds_zoom_sram.png'), 'one SRAM corner', 'render.py (step 1532): 150 x 150 um window %.2f %.2f %.2f %.2f um at the lower-left corner of %s' % (zw[0], zw[1], zw[2], zw[3], zn)),
    (os.path.join(O, 'img_gds_full_metal.png'), 'whole die, routing', 'survey.py (step 1533): met1-met5, via-via4 and prBoundary only, render box = die + 2 %, 2400 px'),
    (os.path.join(O, 'img_gds_full_metal_no_met1.png'), 'whole die, routing without met1', 'survey.py (step 1533): as above without met1'),
    (lp, 'labelled whole die', 'figures.py (step 1533): %s with DEF macro boxes and names, orientation, 500 um scale bar, west pin edge' % base)):
    F.append('| %s | %s | %s | %s |' % (os.path.basename(f), what, how, sz(f)))
F += ['', 'KLayout commands (headless):', '', '```', cmd, '```', '', 'Generating scripts are next to the images: render.py, survey.py, figures.py, s1532.sh, s1533.sh.']
open(os.path.join(O, 'FIGURES.md'), 'w').write('\n'.join(F) + '\n')
print('== FIGURES.md written')
