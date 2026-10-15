import sys, json, hashlib
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt, matplotlib.image as mpimg
plt.rcParams['font.family'] = 'DejaVu Sans'
JS, B, A, OUT, TSV = sys.argv[1:6]
J = json.load(open(JS)); sh = lambda p: hashlib.sha256(open(p, 'rb').read()).hexdigest()[:16]
ink, muted = '#1f1f1d', '#52514e'
nw = len(J['boxes'])
fig, axs = plt.subplots(nw, 2, figsize=(13, 6.2 * nw + 1.6), squeeze=False)
for i, w in enumerate(J['boxes']):
    b = w['box']; lab = '%s (%.0f x %.0f um at %.0f, %.0f)' % (__import__('textwrap').fill(', '.join(w['pins']), 60), b[2] - b[0], b[3] - b[1], b[0], b[1])
    for ax, p, t in ((axs[i][0], B.replace('.png', '_w%d.png' % i), 'Before, p51_19ns (cyan: original drivers; layout in grey)'), (axs[i][1], A.replace('.png', '_w%d.png' % i), 'After, p63_19ns_eco (yellow: inserted buf_12, cyan: same drivers; layout in grey)')):
        ax.imshow(mpimg.imread(p)); ax.set_xticks([]); ax.set_yticks([]); ax.set_title(t + '\n' + lab, fontsize=8.5, loc='left', color=ink)
fig.suptitle('L17  %s address pins before and after the post-route ECO: the same windows on both GDS files' % J['sram'], fontsize=12, x=0.01, ha='left', color=ink)
fig.text(0.01, 0.03, '%d address pins of this macro got a buf_12 next to the pin. Before, each was driven over a median %.1f um (max %.1f um) from its original driver\n(driver distance column of docs/evidence/eco_19ns_2026-10-08/list.tsv). After, the inserted buf_12 sits a median %.2f um (max %.2f um) from the macro boundary\n(p63 DEF placement against the macro LEF size). Windows group pins whose inserted cells lie within 60 um of each other.' % (J['n'], J['dist_med'], J['dist_max'], J['edge_med'], J['edge_max']), fontsize=9, color=ink, va='bottom')
fig.text(0.01, 0.012, 'Source: l17_prep.py (DEFs of p51_19ns and p63_19ns_eco, list.tsv, SRAM LEF) and l17_render.py (KLayout batch, sky130A.lyp) on the two GDS files; per-pin table %s (sha16 %s).' % (TSV.split('/')[-1], sh(TSV)), fontsize=7.5, color=muted)
fig.tight_layout(rect=(0, 0.08, 1, 0.97)); fig.savefig(OUT, dpi=130); print('WROTE', OUT)
