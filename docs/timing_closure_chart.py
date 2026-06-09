import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
import numpy as np

runs = [
    ("31-05 initial",     -171.15),
    ("CLEAN_0229",        -191.06),
    ("NOMEMMAP_0243",     -191.06),
    ("FIXED_0106",        -166.14),
    ("DIE_FIX syn",       -166.14),
    ("fresh_2035",        -171.93),
    ("fresh_2134 syn",    -8.72),
    ("fresh_2134 cts",    -3.37),
    ("gds_2310 syn",      -8.72),
    ("gds_2310 cts",      -3.31),
    ("gds_final cts",     -3.21),
    ("TIMING_FIX",        -4.66),
    ("FINAL_CLEAN cts",   -7.95),
    ("FINAL_GDSII_1320",   0.00),
]

labels = [r[0] for r in runs]
wns    = [r[1] for r in runs]
colors = ['green' if w >= 0 else 'red' for w in wns]

fig, ax = plt.subplots(figsize=(14, 5))
bars = ax.bar(range(len(runs)), wns, color=colors, edgecolor='black', linewidth=0.5)
ax.axhline(0, color='black', linewidth=1.5, linestyle='--', label='Timing closure target')
ax.set_xticks(range(len(runs)))
ax.set_xticklabels(labels, rotation=45, ha='right', fontsize=8)
ax.set_ylabel('WNS (ns)')
ax.set_title('Timing Closure Progression — mnist_cnn_top (SKY130HD, 10ns clock)')
ax.legend()
plt.tight_layout()
plt.savefig('/home/ak_4682/mnist_cnn_asic/docs/timing_closure_chart.png', dpi=150)
print("SAVED: docs/timing_closure_chart.png")
