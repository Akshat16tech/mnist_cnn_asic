"""R12: routed wire length per layer from the DEF NETS section, split into
preferred and non-preferred direction. Preferred directions are read from the
technology LEF given as TLEF and listed in the output.
usage: r12.py DEF TLEF OUTDIR"""
import sys, re, json, collections
import defparse as dp
defp, tlef, out = sys.argv[1:4]
t = '\n' + open(tlef).read()
pref = {}
for m in re.finditer(r'\nLAYER (\S+)(.*?)\nEND \1\b', t, re.S):
    if re.search(r'TYPE\s+ROUTING', m.group(2)):
        dm = re.search(r'DIRECTION\s+(\w+)', m.group(2))
        pref[m.group(1)] = dm.group(1) if dm else '?'
d = dp.read_def(defp)
L = collections.defaultdict(lambda: [0.0, 0.0]); per = {}; diag = 0
for n in d['nets']:
    s = 0.0
    for layer, dx, dy in n['segs']:
        p = pref.get(layer, '?')
        along = dx if p == 'HORIZONTAL' else dy
        across = dy if p == 'HORIZONTAL' else dx
        L[layer][0] += along; L[layer][1] += across; s += dx + dy
    per[n['name']] = s; diag += n['diag']
tot = sum(a + b for a, b in L.values())
lines = ['R12 routed wire length per layer, NETS section of the final DEF of p119_final_t1550_s2b (special nets excluded)',
         'nets %d, routed %d, diagonal segments %d' % (len(d['nets']), sum(1 for n in d['nets'] if n['segs']), diag),
         'layer  preferred   preferred (um)  non-preferred (um)  total (um)  share  non-preferred share']
for layer in sorted(L, key=lambda l: (not l[:2] == 'li', l)):
    a, b = L[layer]
    lines.append('%-6s %-10s %14.1f %18.1f %11.1f %6.2f%% %8.2f%%' % (layer, pref.get(layer, '?'), a, b, a + b, 100 * (a + b) / tot, 100 * b / (a + b) if a + b else 0))
lines.append('total  %.1f um' % tot)
open(out + '/r12_layers.txt', 'w').write('\n'.join(lines) + '\n')
json.dump({'pref': pref, 'layers': {k: v for k, v in L.items()}, 'total': tot, 'per_net': per}, open(out + '/r12.json', 'w'))
print('\n'.join(lines))
