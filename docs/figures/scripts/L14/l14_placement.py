import sys, re, hashlib, statistics, math
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle
plt.rcParams['font.family'] = 'DejaVu Sans'
A, B, T, out = sys.argv[1:5]
WX, WY = (80.0, 600.0), (550.0, 1450.0)
def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()[:16]
SKIP_M = ('tapvpwrvgnd', 'decap', '__fill', 'sky130_sram')
SKIP_N = ('PHY', 'TAP', 'FILLER')
def read_def(p):
    units = None; cells = {}; mast = {}; inside = False; buf = ''; dropped = 0
    for ln in open(p):
        s = ln.strip()
        if units is None and s.startswith('UNITS DISTANCE MICRONS'): units = float(s.split()[3])
        if s.startswith('COMPONENTS '): inside = True; continue
        if s.startswith('END COMPONENTS'): break
        if not inside: continue
        buf += ' ' + s
        if not s.endswith(';'): continue
        st = buf.strip(); buf = ''
        if not st.startswith('-'): continue
        tok = st.split(); name, master = tok[1], tok[2]
        m = re.search(r'\+ (PLACED|FIXED|FIRM) \( (-?\d+) (-?\d+) \)', st)
        if m is None: dropped += 1; continue
        if any(k in master for k in SKIP_M) or name.startswith(SKIP_N): continue
        cells[name] = (int(m.group(2)) / units, int(m.group(3)) / units); mast[name] = master
    if units is None: sys.exit('STOP: no UNITS in ' + p)
    return cells, mast, dropped
ga, ma, da = read_def(A); gb, mb, db = read_def(B)
print('STDCELLS step27 %d step33 %d unplaced_or_unparsed step27 %d step33 %d' % (len(ga), len(gb), da, db))
if len(ga) == 0 or len(gb) == 0: sys.exit('STOP: no cells parsed')
common = [n for n in ga if n in gb]
d = sorted(math.dist(ga[n], gb[n]) for n in common)
med, mx = statistics.median(d), d[-1]
p95 = d[int(0.95 * (len(d) - 1))]
print('COMMON %d ONLY_IN_33 %d ONLY_IN_27 %d' % (len(common), len(gb) - len(common), len(ga) - len(common)))
print('DISPLACEMENT_UM median %.3f p95 %.3f max %.3f' % (med, p95, mx))
far = max(common, key=lambda n: math.dist(ga[n], gb[n])); print('MAX_CELL', far, ga[far], gb[far])
lines = open(T).read().split('\n'); h = lines[0].split('\t'); dbu = float(h[1]); srams = []; msz = {}
for ln in lines[2:]:
    f = ln.split('\t')
    if len(f) > 5: msz[f[1]] = (float(f[4]) / dbu, float(f[5]) / dbu)
    if len(f) > 5 and 'sky130_sram' in f[1]:
        nm = f[0].replace('\\', ''); k = re.findall(r'\[(\d+)\]', nm)
        srams.append(('SRAM %s' % k[-1] if k else nm, *(float(v) / dbu for v in f[2:6])))
inw = lambda c: WX[0] <= c[0] <= WX[1] and WY[0] <= c[1] <= WY[1]
ZX, ZY = (WX[0] + WX[1]) / 2 - 20, (WY[0] + WY[1]) / 2 - 12
ZW, ZH = 40.0, 24.0
fig = plt.figure(figsize=(15, 12.5))
gs = fig.add_gridspec(2, 3, width_ratios=[1, 1, 1.15], height_ratios=[1.6, 1], wspace=0.28, hspace=0.32)
nosize = set()
for i, (cells, mast, t) in enumerate(((ga, ma, 'Global placement (step 27)'), (gb, mb, 'Detailed placement (step 33)'))):
    ax = fig.add_subplot(gs[0, i]); pts = [c for c in cells.values() if inw(c)]
    for (lab, x, y, w, hh) in srams:
        ax.add_patch(Rectangle((x, y), w, hh, fc='#e8e7e3', ec='#666666', lw=0.8))
        yc = min(max(y + hh / 2, WY[0] + 40), WY[1] - 40)
        if x < WX[1] + 40 and y < WY[1] and y + hh > WY[0]: ax.text(WX[1] + 20, yc, lab, fontsize=7, color='#52514e', va='center', ha='center', rotation=90)
    ax.scatter([p[0] for p in pts], [p[1] for p in pts], s=0.15, c='#2a78d6', lw=0, rasterized=True)
    ax.add_patch(Rectangle((ZX, ZY), ZW, ZH, fill=False, ec='#eb6834', lw=1.2))
    ax.set_xlim(WX[0], WX[1] + 40); ax.set_ylim(*WY); ax.set_aspect('equal')
    ax.set_title('%s\n%d of %d standard cells in this window' % (t, len(pts), len(cells)), fontsize=10)
    ax.set_xlabel('x (um)')
    if i == 0: ax.set_ylabel('y (um)')
    az = fig.add_subplot(gs[1, i]); nz = 0
    for n, (x, y) in cells.items():
        if ZX - 15 <= x <= ZX + ZW and ZY - 3 <= y <= ZY + ZH:
            wh = msz.get(mast[n])
            if wh is None: nosize.add(mast[n]); continue
            az.add_patch(Rectangle((x, y), wh[0], wh[1], fc='#2a78d6', ec='#16365f', lw=0.4, alpha=0.45)); nz += 1
    az.set_xlim(ZX, ZX + ZW); az.set_ylim(ZY, ZY + ZH); az.set_aspect('equal')
    az.set_title('Zoom (orange box above): %d cells drawn at true size' % nz, fontsize=9); az.set_xlabel('x (um)')
    if i == 0: az.set_ylabel('y (um)')
if nosize: print('NO_SIZE_MASTERS', len(nosize), sorted(nosize)[:5])
ax = fig.add_subplot(gs[:, 2])
ax.hist(d, bins=60, color='#2a78d6', ec='white', lw=0.3); ax.set_yscale('log')
ax.axvline(med, color='#eb6834', lw=1.2); ax.text(med, 0.985, ' median %.2f um' % med, color='#eb6834', fontsize=9, va='top', transform=ax.get_xaxis_transform(), bbox=dict(fc='white', ec='none', pad=1))
ax.set_xlabel('displacement from step 27 to step 33 (um)'); ax.set_ylabel('cells (log scale)')
ax.set_title('Legalization displacement, %d cells present in both\nmedian %.2f um, 95th pct %.2f um, max %.2f um' % (len(common), med, p95, mx), fontsize=10)
fig.suptitle('L14  Placement of p51_19ns: global (step 27) against detailed (step 33) placement, and the legalization displacement', fontsize=12, x=0.06, ha='left')
fig.text(0.06, 0.035, 'Source: l14_placement.py on the step 27 and step 33 DEFs of p51_19ns (sha16 %s, %s). Standard cells only: tap, endcap, decap and fill excluded.\nCells added at step 31 (repair after global placement) exist only at step 33 and are not in the histogram; %d step 27 cells are absent at step 33 and are not in it either.' % (sha(A), sha(B), len(ga) - len(common)), fontsize=7.5, color='#52514e')
fig.savefig(out, dpi=150, bbox_inches='tight', pad_inches=0.15); print('WROTE', out)
