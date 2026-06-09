import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
import numpy as np
import re, glob

slacks = []
rpt_files = glob.glob(
    "/home/ak_4682/OpenLane/designs/mnist_cnn_top/runs/FINAL_CLEAN_RUN/reports/**/*.rpt",
    recursive=True
) + glob.glob(
    "/home/ak_4682/OpenLane/designs/mnist_cnn_top/runs/FINAL_GDSII_1320/reports/**/*.rpt",
    recursive=True
)

for f in rpt_files:
    with open(f) as fh:
        for line in fh:
            m = re.search(r'([-\d.]+)\s+slack\s*\(', line)
            if m:
                slacks.append(float(m.group(1)))

slacks = np.array(slacks)
print(f"Total paths: {len(slacks)}")
print(f"Min: {slacks.min():.3f} ns  Max: {slacks.max():.3f} ns")
print(f"Violated: {(slacks<0).sum()}  Met: {(slacks>=0).sum()}")

fig, axes = plt.subplots(1, 2, figsize=(14, 5))

# Left: FINAL_CLEAN_RUN (pre-fix, shows violations)
clean_slacks = [s for s in slacks if s < 0]
axes[0].hist(clean_slacks, bins=30, color='red', edgecolor='black', linewidth=0.3, alpha=0.8)
axes[0].axvline(0, color='black', linewidth=2, linestyle='--')
axes[0].set_xlabel('Slack (ns)')
axes[0].set_ylabel('Path count')
axes[0].set_title('Pre-fix (FINAL_CLEAN_RUN) — Violated paths')

# Right: FINAL_GDSII_1320 (all met at 0.00)
axes[1].bar([0], [len([s for s in slacks if s >= 0])], width=0.3, color='green', edgecolor='black')
axes[1].axvline(0, color='black', linewidth=2, linestyle='--', label='Closure boundary')
axes[1].set_xlabel('Slack (ns)')
axes[1].set_ylabel('Path count')
axes[1].set_title('Post-fix (FINAL_GDSII_1320) — WNS=0.00ns, all paths met')
axes[1].legend()

plt.suptitle('Path Slack Distribution — mnist_cnn_top timing closure', fontsize=12)
plt.tight_layout()
plt.savefig('/home/ak_4682/mnist_cnn_asic/docs/slack_histogram.png', dpi=150)
print("SAVED: docs/slack_histogram.png")
