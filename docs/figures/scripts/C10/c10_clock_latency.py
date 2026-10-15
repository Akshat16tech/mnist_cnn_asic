import sys, csv, statistics, hashlib
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
plt.rcParams['font.family'] = 'DejaVu Sans'
S8, out = sys.argv[1], sys.argv[2]
CORN = (('max_ss_100C_1v60', 'arr_max_rise', 'late (max) arrival'), ('min_ff_n40C_1v95', 'arr_min_rise', 'early (min) arrival'))
col = {'flop': '#2a78d6', 'sram_clk0': '#eb6834', 'sram_clk1': '#1baf7a'}
fig, axs = plt.subplots(2, 1, figsize=(13, 8.8)); shas = []
for ax, (c, key, word) in zip(axs, CORN):
    f = '%s/%s/sinks.tsv' % (S8, c); shas.append(hashlib.sha256(open(f, 'rb').read()).hexdigest()[:16])
    rows = list(csv.DictReader(open(f), delimiter='\t'))
    v = {g: [float(r[key]) for r in rows if r['group'] == g] for g in col}
    fv = v['flop']; sp = max(fv) - min(fv)
    ax.hist(fv, bins=50, color=col['flop'], label='logic flop CLK pins: %d, %.3f to %.3f ns (spread %.3f), median %.3f' % (len(fv), min(fv), max(fv), sp, statistics.median(fv)))
    yl = ax.get_ylim()[1]
    for g, yy in (('sram_clk0', 0.93), ('sram_clk1', 0.80)):
        ax.scatter(v[g], [yl * yy] * len(v[g]), marker='|', s=300, color=col[g], lw=2, label='SRAM %s pins: %d, %.3f to %.3f ns' % (g.split('_')[1], len(v[g]), min(v[g]), max(v[g])))
    ax.set_title('%s: clock latency at every sink, rising edge, %s' % (c, word), fontsize=10, loc='left')
    ax.set_xlabel('clock latency (ns)'); ax.set_ylabel('flop CLK pins'); ax.legend(frameon=True, framealpha=0.9, fontsize=8.5, loc='upper left', bbox_to_anchor=(1.01, 1.0))
fig.suptitle('C10  Clock latency of p63_19ns_eco at max_ss_100C_1v60 and min_ff_n40C_1v95', fontsize=12, x=0.01, ha='left')
fig.text(0.01, 0.005, 'Source: c10_clock_latency.py on OpenSTA pin arrival times (signoff SDC, propagated clock, corner Liberty plus SRAM estimate Liberty), sinks tables sha16 %s, %s.\nThe clk1 values are the rising-edge arrival at the pin; the half-cycle SRAM read launches on the falling edge.' % tuple(shas), fontsize=7.5, color='#52514e')
fig.tight_layout(rect=(0, 0.04, 1, 0.97)); fig.savefig(out, dpi=150); print('WROTE', out)
