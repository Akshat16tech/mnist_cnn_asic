# C9 endpoint slack histograms (v2 of s1570 c9.py: endpoint lines carry the cell in brackets, long names may push the
# numbers to the next line) from report_checks -format end logs (max_ss setup, max_ff hold) of p63_19ns_eco.
#   python3 c9.py <setup log> <hold log> <outdir> <worst setup> <worst hold>
# Gate: each log parses one endpoint per MET/VIOLATED line, more than 1000, and its smallest slack equals report_worst_slack (s1569) within
# 0.0001 ns; else STOP and no image.
import sys, os, re, collections
import numpy as np
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
LS, LH, O, WS, WH = sys.argv[1], sys.argv[2], sys.argv[3], float(sys.argv[4]), float(sys.argv[5])
import re as _re
_rt = open(sys.argv[6]).read(); SL = float(_re.findall(r'(-?\d+\.\d+)\s+slack \(', _rt)[-1])
DPIN = _re.findall(r'[\^v] (\S+)', _rt.split('data arrival time')[0])[-1]
if abs(SL - 0.0458) > 0.00005: print('== STOP: signoff report slack %.4f, expected 0.0458' % SL); sys.exit(1)
print('== C9 footer adds: %+.4f into %s' % (SL, DPIN))
NUM = r'(-?\d+\.\d+)\s+(-?\d+\.\d+)\s+(-?\d+\.\d+)\s+\((MET|VIOLATED)\)$'
RF = re.compile(r'^(\S+)(?:\s+\(([^)]*)\))?\s+' + NUM); RN = re.compile(r'^' + NUM); RM = re.compile(r'^(\S+)(?:\s+\(([^)]*)\))?$')
def load(p):
    t = open(p, errors='replace').read()
    if 'MARK ends' not in t: return [], 0
    t = t.split('MARK ends', 1)[1].split('MARK done', 1)[0]
    out, pend, nst = [], None, 0
    for l in t.splitlines():
        l = l.strip()
        if re.search(r'\((MET|VIOLATED)\)$', l): nst += 1
        m = RF.match(l)
        if m: out.append((m.group(1), m.group(2) or '', float(m.group(5)))); pend = None; continue
        m = RN.match(l)
        if m and pend: out.append((pend[0], pend[1], float(m.group(3)))); pend = None; continue
        m = RM.match(l)
        pend = (m.group(1), m.group(2) or '') if (m and not l.startswith(('-', 'Endpoint', 'Required', 'max_delay', 'min_delay'))) else None
    return out, nst
def cls(n, c):
    return 'SRAM pin' if 'sram' in c else 'output port' if '/' not in n else 'flop pin' if 'df' in c else 'other cell pin'
data = {}
for tag, p, w in (('setup, max_ss', LS, WS), ('hold, max_ff', LH, WH)):
    e, nst = load(p); s = np.array([x[2] for x in e]) if e else np.array([])
    dup = len(e) - len(set(x[0] for x in e))
    print('== %s: %d endpoints parsed of %d MET/VIOLATED lines (%d duplicate names); classes %s' % (tag, len(e), nst, dup, dict(collections.Counter(cls(x[0], x[1]) for x in e))))
    if len(e) < 1001 or not len(e) == nst or abs(s.min() - w) > 0.0001:
        print('== STOP: %s parse failed (parsed %d of %d, min %s vs report_worst_slack %.4f); no image' % (tag, len(e), nst, '%.4f' % s.min() if len(s) else 'n/a', w)); sys.exit(0)
    print('   slack ns: min %.4f p1 %.4f p10 %.4f p50 %.4f max %.4f; below 0.5 ns: %d; below 1 ns: %d; violated: %d' % (s.min(), *np.percentile(s, [1, 10, 50]), s.max(), int((s < 0.5).sum()), int((s < 1).sum()), int((s < 0).sum())))
    for n, c, v in sorted(e, key=lambda x: x[2])[:3]: print('   worst: %-44s %-28s %.4f' % (n[:44], c[:28], v))
    data[tag] = (s, e)
print('== GATE PASS: both logs parse and reproduce report_worst_slack')
f, axs = plt.subplots(1, 2, figsize=(10, 4.2)); f.subplots_adjust(left=0.07, right=0.98, top=0.82, bottom=0.27, wspace=0.22)
for ax, (tag, (s, e)) in zip(axs, data.items()):
    bw = 0.25 if tag.startswith('setup') else 0.05
    hi = s.max() if tag.startswith('setup') else 1.5
    sv = s[s <= hi]; nout = int((s > hi).sum())
    bins = np.arange(np.floor(s.min() / bw) * bw, hi + bw, bw)
    ax.hist(sv, bins=bins, color='#2f6db5', edgecolor='white', linewidth=0.4)
    ax.axvline(s.min(), color='#d9541e', lw=1.0)
    ax.text(s.min(), ax.get_ylim()[1] * 0.92, ' worst %.4f ns' % s.min(), color='#8a2f0a', fontsize=7.5, va='top')
    nb = int((s < 0).sum()); n1 = int((s < 1).sum())
    if tag.startswith('setup'): ttl = '%s: %d endpoints, %d below 1 ns, %d violated' % (tag, len(s), n1, nb)
    else:
        print('== hold: %d of %d endpoints (%.1f %%) below 1 ns; %d above %.1f ns (largest %.4f ns)' % (n1, len(s), 100.0 * n1 / len(s), nout, hi, s.max()))
        ttl = ('%s: %d violated; most within 1 ns (normal for hold)' % (tag, nb)) if n1 > len(s) / 2 else ('%s: %d violated; %d of %d within 1 ns' % (tag, nb, n1, len(s)))
        ax.set_xlim(min(0.0, s.min()), hi)
        if nout: ax.text(0.98, 0.95, '%d of %d endpoints have hold slack above %.1f ns\n(largest %.2f ns); not drawn' % (nout, len(s), hi, s.max()), transform=ax.transAxes, ha='right', va='top', fontsize=7, color='#444444')
    ax.set_title(ttl, fontsize=8.5, color='#222222', loc='left')
    ax.set_xlabel('slack (ns), bin %.2f ns' % bw, fontsize=8, color='#444444'); ax.set_ylabel('endpoints', fontsize=8, color='#444444')
    ax.tick_params(colors='#666666', labelsize=7); ax.grid(axis='y', color='#e5e5e5', lw=0.6); ax.set_axisbelow(True)
    for k in ('top', 'right'): ax.spines[k].set_visible(False)
    for k in ('left', 'bottom'): ax.spines[k].set_color('#bbbbbb')
f.suptitle('C9  Endpoint slack, p63_19ns_eco, 19 ns clock (one line per endpoint, worst path to each)', x=0.07, ha='left', fontsize=9.5, color='#222222')
cc = collections.Counter(cls(x[0], x[1]) for x in data['setup, max_ss'][1]); print('== setup endpoint classes: %s' % dict(cc))
if not cc['flop pin'] == 2714: print('== WARN: %d setup flop-pin endpoints, the footer assumes 2,714 (2,715 flops less _28526_)' % cc['flop pin'])
f.text(0.07, 0.015, 'Source: OpenSTA report_checks -format end on the final odb and max SPEF, syn/constraints.sdc, propagated clocks; worst values equal\nreport_worst_slack and metrics.json. Setup endpoints: %d flop pins (of 2,715 flops in metrics.json; the other one, _28526_, the first\nreset-synchronizer stage, has a tie-cell D: LIM-14), %d SRAM pins, %d output ports.\nSRAM pins here are timed with the TT Liberty. With the SS/FF estimate libraries (signoff audit) the worst hold is %+.4f ns at max_ff, into %s (figure C8).' % (cc['flop pin'], cc['SRAM pin'], cc['output port'], SL, DPIN), fontsize=6.5, color='#666666', va='bottom')
p = os.path.join(O, 'fig_slack_histogram.png'); f.savefig(p, dpi=300, facecolor='white'); print('== fig_slack_histogram.png: 3000 x 1260 px, %.2f MB' % (os.path.getsize(p) / 1048576.0))
