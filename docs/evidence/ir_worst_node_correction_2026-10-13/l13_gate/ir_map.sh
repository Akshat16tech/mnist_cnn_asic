set -u -o pipefail
# Static IR-drop map (figure L13), second version. ir_map_readme_gate.sh stopped because its gate used the README
# location, which is the VDD pin. l13b.py gates on ir_report.out line 11: VSS worst 0.001338 V at
# (796.2600, 1115.2000) um, clkbuf_5_21__f_clk/VGND. Pass draws the map; fail draws nothing. Read-only on runs and repo.
O=$HOME/scratch/s1568; C=$HOME/scratch/s1446/default/v_edge_VSS.csv; GEO=$HOME/scratch/s1533/img/geometry.json
E=$HOME/mnist_cnn_asic/docs/evidence/ir_em_19ns_2026-10-08
[ -e $O ] && { echo "STOP: $O exists"; exit 1; }
for f in $C $GEO $E/csv_sha256.txt $E/default/ir_report.out; do [ -s $f ] || { echo "FAIL: missing $f"; exit 1; }; done
[ "$(sha256sum $C | cut -d' ' -f1)" = "$(grep ' default/v_edge_VSS.csv$' $E/csv_sha256.txt | cut -d' ' -f1)" ] || { echo "STOP: CSV sha does not match csv_sha256.txt"; exit 1; }
grep -q 'edge    VSS  208547 nodes; worst 0.001338 V at (796.2600, 1115.2000) um, clkbuf_5_21__f_clk/VGND on li1' $E/default/ir_report.out || { echo "STOP: ir_report.out line 11 not as expected"; exit 1; }
mkdir -p $O; cp $HOME/scratch/s1568.sh $O/
cat > $O/l13b.py <<'EOF_PY'
# L13 static IR-drop map from the PDNSim voltage file of the committed IR run (read-only). v2 of ir_map_readme_gate l13.py: the gate
# follows ir_report.out line 11 (the file closest to the tool), not the README, which quotes the VDD pin location.
#   python3 l13.py <v_edge_VSS.csv> <geometry.json> <outdir>
# CSV columns: Instance,Terminal,Layer,X location,Y location,Voltage (V). On VSS the node voltage is the ground rise, i.e.
# the drop. Gate: CSV maximum 1.338 mV at (796.26, 1115.20) um on clkbuf_5_21__f_clk/VGND (ir_report.out), else STOP.
import sys, os, csv, json, collections
import numpy as np
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt, matplotlib.patches as pa
C, GEO, O = sys.argv[1:4]
geo = json.load(open(GEO)); die = geo['die']; sram = geo['sram']
rows = list(csv.reader(open(C)))
hdr, rows = rows[0], rows[1:]
if not hdr[:6] == ['Instance', 'Terminal', 'Layer', 'X location', 'Y location', 'Voltage']: print('== STOP: unexpected header %s' % hdr); sys.exit(0)
x = np.array([float(r[3]) for r in rows]); y = np.array([float(r[4]) for r in rows]); v = np.array([float(r[5]) for r in rows]) * 1e3
lay = collections.Counter(r[2] for r in rows); term = collections.Counter(r[1] for r in rows)
i = int(np.argmax(v)); w = rows[i]
print('== %d nodes; terminals %s; layers %s' % (len(rows), dict(term.most_common(4)), dict(lay.most_common(6))))
print('== drop mV: min %.4f p50 %.4f p90 %.4f p99 %.4f max %.4f mean %.4f' % (v.min(), *np.percentile(v, [50, 90, 99]), v.max(), v.mean()))
print('== worst node: %s %s %s at (%.2f, %.2f) um, %.4f mV' % (w[0], w[1], w[2], x[i], y[i], v[i]))
ok = abs(v[i] - 1.338) < 0.0005 and abs(x[i] - 796.26) < 0.011 and abs(y[i] - 1115.20) < 0.011 and w[0] == 'clkbuf_5_21__f_clk' and w[1] == 'VGND'
if not ok: print('== STOP: worst node does not reproduce 1.338 mV at (796.26, 1115.20) on clkbuf_5_21__f_clk/VGND; no image'); sys.exit(0)
print('== GATE PASS: CSV reproduces the ir_report.out worst node')
b = 10.0; nx = int(np.ceil((die[2] - die[0]) / b)); ny = int(np.ceil((die[3] - die[1]) / b))
Z = np.full((ny, nx), np.nan); ix = np.clip(((x - die[0]) / b).astype(int), 0, nx - 1); iy = np.clip(((y - die[1]) / b).astype(int), 0, ny - 1)
for a, c, d in zip(iy, ix, v):
    if np.isnan(Z[a, c]) or d > Z[a, c]: Z[a, c] = d
print('== map: %d x %d bins of %.0f um, %d with nodes (%.1f %%), value = worst node drop in the bin' % (nx, ny, b, int(np.isfinite(Z).sum()), 100.0 * np.isfinite(Z).sum() / Z.size))
f = plt.figure(figsize=(8, 8.6)); ax = f.add_axes([0.08, 0.20, 0.86, 0.73])
cm = plt.get_cmap('Oranges').copy(); cm.set_bad('#ffffff')
m = ax.pcolormesh(np.arange(nx + 1) * b + die[0], np.arange(ny + 1) * b + die[1], Z, cmap=cm, vmin=0, vmax=v.max(), shading='flat', rasterized=True)
for s in sram:
    bb = s['box']; ax.add_patch(pa.Rectangle((bb[0], bb[1]), bb[2] - bb[0], bb[3] - bb[1], fill=False, ec='#3a3a3a', lw=0.7))
ax.add_patch(pa.Rectangle((die[0], die[1]), die[2] - die[0], die[3] - die[1], fill=False, ec='#3a3a3a', lw=0.8))
ax.plot([x[i]], [y[i]], marker='x', ms=9, mew=1.6, color='#1f3a68')
rt = x[i] > die[0] + 0.6 * (die[2] - die[0])
ax.annotate('worst %.3f mV\n%s/%s (%.2f, %.2f) um' % (v[i], w[0], w[1], x[i], y[i]), xy=(x[i], y[i]), xytext=(x[i] + (-60 if rt else 60), y[i] + 90), ha='right' if rt else 'left',
            fontsize=7, color='#1f3a68', bbox=dict(fc='white', ec='#1f3a68', lw=0.5, pad=1.5), arrowprops=dict(arrowstyle='-', color='#1f3a68', lw=0.6))
ax.set_xlim(die[0], die[2]); ax.set_ylim(die[1], die[3]); ax.set_aspect('equal')
ax.set_xlabel('x (um)', color='#444444', fontsize=8); ax.set_ylabel('y (um)', color='#444444', fontsize=8); ax.tick_params(colors='#666666', labelsize=7)
for s in ax.spines.values(): s.set_color('#bbbbbb'); s.set_linewidth(0.6)
ax.set_title('L13  Static IR drop on VSS, edge-fed, ff 1.95 V, default activity, p63_19ns_eco\nworst %.3f mV = %.2f %% of the 90 mV budget' % (v[i], v[i] / 90 * 100), fontsize=8.5, color='#222222', loc='left')
cax = f.add_axes([0.08, 0.115, 0.86, 0.018]); cb = f.colorbar(m, cax=cax, orientation='horizontal')
cb.set_label('worst node drop in each 10 um bin, mV (white = no node)', fontsize=7.5, color='#444444'); cb.ax.tick_params(labelsize=7, colors='#666666'); cb.outline.set_edgecolor('#bbbbbb')
f.text(0.08, 0.015, 'Source: PDNSim analyze_power_grid voltage file v_edge_VSS.csv (%d nodes), 106 sources at the met5 strap ends, max SPEF (docs/evidence/ir_em_19ns_2026-10-08).\nThe PDNSim log prints the same worst case to 3 digits (1.34e-03 V). Static analysis only; SRAM current from the TT library (LIM-01). Outlines: die, 11 SRAMs.' % len(rows), fontsize=6, color='#666666', va='bottom')
p = os.path.join(O, 'img_ir_map.png')
for d in (300, 225, 175):
    f.savefig(p, dpi=d, facecolor='white'); n = os.path.getsize(p)
    if n < 5 * 1024 * 1024: break
print('== img_ir_map.png: %d x %d px, %.2f MB' % (8 * d, int(8.6 * d), n / 1048576.0))
EOF_PY
echo "== inputs: CSV $(sha256sum $C | cut -c1-16) (matches csv_sha256.txt); ir_report.out $(sha256sum $E/default/ir_report.out | cut -c1-16); l13b.py $(sha256sum $O/l13b.py | cut -c1-16)"
python3 $O/l13b.py $C $GEO $O 2>&1 | tee $O/l13b_log.txt
for p in $O/*.png; do [ -e "$p" ] && echo "   $(basename $p) $(stat -c %s $p) bytes sha16 $(sha256sum $p | cut -c1-16)"; done
echo "== outputs in $O"
