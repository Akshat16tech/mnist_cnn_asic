import sys, re, glob, os, statistics, hashlib
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
plt.rcParams['font.family'] = 'DejaVu Sans'
BEFORE_RUN, AFTER_RUN, STRIKE2B, OUTDIR = sys.argv[1:5]
row = re.compile(r'^(\S+\.u_sram/addr[01]\[\d+\])\s+(-?\d+\.\d+)\s+(-?\d+\.\d+)\s+(-?\d+\.\d+)', re.M)
def worst(run):
    st = sorted(glob.glob(os.path.join(run, '*-openroad-stapostpnr')), key=lambda p: int(os.path.basename(p).split('-')[0]))
    if not st: sys.exit('STOP: no stapostpnr step in ' + run)
    files = sorted(glob.glob(os.path.join(st[-1], '*', 'checks.rpt')))
    if not len(files) == 9: sys.exit('STOP: %d checks.rpt in %s, want 9' % (len(files), st[-1]))
    W = {}
    for f in files:
        corner = os.path.basename(os.path.dirname(f))
        for pin, lim, slew, slack in row.findall(open(f).read()):
            s = float(slew)
            if pin not in W or s > W[pin][0]: W[pin] = (s, corner)
    return W, st[-1]
B, bdir = worst(BEFORE_RUN); A, adir = worst(AFTER_RUN)
print('BEFORE %s pins %d' % (bdir, len(B))); print('AFTER %s pins %d' % (adir, len(A)))
if not (len(B) == 220 and len(A) == 220): sys.exit('STOP: expected 220 address pins in both runs')
ref = {}
for ln in open(STRIKE2B).read().split('\n')[1:]:
    f = ln.split('\t')
    if len(f) == 3: ref[f[0]] = f[1]
mism = [p for p in ref if not ('%.6f' % A[p][0]) == ref[p]] if set(ref) == set(A) else ['PIN_SET_DIFFERS']
print('CONTROL: method on p63 vs committed strike2b.tsv: %d pins, %d mismatches' % (len(ref), len(mism)))
if mism: sys.exit('STOP: the parser does not reproduce strike2b.tsv: %s' % mism[:5])
for name, W in (('before_p51_19ns', B), ('after_p63', A)):
    with open(os.path.join(OUTDIR, 'sram_addr_slew_%s.tsv' % name), 'w') as fh:
        fh.write('pin\tworst_slew_ns\tcorner\n')
        for p, (s, c) in sorted(W.items(), key=lambda x: -x[1][0]): fh.write('%s\t%.6f\t%s\n' % (p, s, c))
bv = [v[0] for v in B.values()]; av = [v[0] for v in A.values()]
mb, ma = statistics.median(bv), statistics.median(av)
ab077 = sum(1 for v in bv if v > 0.077)
print('BEFORE median %.4f worst %.4f above_0.077 %d | AFTER median %.4f worst %.4f above_0.077 %d' % (mb, max(bv), ab077, ma, max(av), sum(1 for v in av if v > 0.077)))
ink, muted, grid = '#1f1f1d', '#52514e', '#e6e5e1'
fig, ax = plt.subplots(figsize=(12, 6))
w = 0.0025; lo = min(av + bv); hi = max(av + bv)
import math
edges = [math.floor(lo / w) * w + i * w for i in range(int((hi - lo) / w) + 3)]
ax.hist(bv, bins=edges, color='#eb6834', edgecolor='white', linewidth=1.5, label='before the ECO, p51_19ns (220 pins)')
ax.hist(av, bins=edges, color='#2a78d6', edgecolor='white', linewidth=1.5, label='after the ECO, p63_19ns_eco (220 pins)')
for x, t, yy in ((0.04, 'vendor table limit 0.04 ns (LIM-15)', 1.075), (0.077, 'project target 0.077 ns (D-060)', 1.015)):
    ax.axvline(x, color=ink, lw=1, ls='--'); ax.text(x + 0.001, yy, t, transform=ax.get_xaxis_transform(), fontsize=8.5, color=ink, va='bottom', ha='left')
ax.set_xlabel('worst slew over the 9 corners at each SRAM address pin (ns)', color=ink); ax.set_ylabel('address pins', color=ink)
ax.grid(axis='y', color=grid, lw=0.8); ax.set_axisbelow(True)
for s in ('top', 'right'): ax.spines[s].set_visible(False)
ax.legend(frameon=False, loc='upper right')
from matplotlib.ticker import MaxNLocator; ax.yaxis.set_major_locator(MaxNLocator(integer=True))
ax.set_title('Before: median %.4f ns, worst %.4f ns, %d of 220 above 0.077.   After: median %.4f ns, worst %.4f ns, %d above 0.077.' % (mb, max(bv), ab077, ma, max(av), sum(1 for v in av if v > 0.077)), fontsize=10, loc='left', color=ink, pad=42)
fig.suptitle('C17  SRAM address-pin slew before and after the post-route ECO (220 pins, 11 macros)', fontsize=12, x=0.01, ha='left', color=ink)
sh = lambda p: hashlib.sha256(open(p, 'rb').read()).hexdigest()[:16]
fig.text(0.01, 0.01, 'Source: c17.py on the checks.rpt max-slew rows of %s and %s (9 corners each).\nThe after list equals docs/evidence/eco_19ns_2026-10-08/sram_addr_slew_strike2b.tsv (sha16 %s) pin for pin.\nAfter the ECO %d of 220 pins are above the vendor 0.04 ns table limit: waiver W-SLEW / LIM-15 (the SRAM tables are flat across slew).' % ('p51_19ns/' + os.path.basename(bdir), 'p63_19ns_eco/' + os.path.basename(adir), sh(STRIKE2B), sum(1 for v in av if v > 0.04)), fontsize=7.5, color=muted)
fig.tight_layout(rect=(0, 0.1, 1, 0.95)); out = os.path.join(OUTDIR, 'C17_addr_slew_before_after.png'); fig.savefig(out, dpi=150); print('WROTE', out)
