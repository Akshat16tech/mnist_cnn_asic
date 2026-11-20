import re, sys, hashlib
if len(sys.argv) != 8: sys.exit("usage: scale.py SRC_LIB DST_LIB FACTOR TAG VOLT TEMP BASIS")
src, dst, f, tag, volt, temp, basis = sys.argv[1], sys.argv[2], float(sys.argv[3]), sys.argv[4], sys.argv[5], sys.argv[6], sys.argv[7]
t = open(src).read()
TBL = re.compile(r'\b(cell_rise|cell_fall|rise_transition|fall_transition|rise_constraint|fall_constraint)\s*\(([^)]*)\)\s*\{(.*?)\}', re.S)
VAL = re.compile(r'(values\s*\()(.*?)(\)\s*;)', re.S)
NUM = re.compile(r'-?\d+(?:\.\d*)?(?:[eE][-+]?\d+)?')
def tab(m, fn):
    a, b = m.start(3) - m.start(0), m.end(3) - m.start(0)
    return m.group(0)[:a] + VAL.sub(lambda v: v.group(1) + NUM.sub(fn, v.group(2)) + v.group(3), m.group(3)) + m.group(0)[b:]
out = TBL.sub(lambda m: tab(m, lambda x: '%.6f' % (float(x.group(0)) * f)), t)
out = re.sub(r'library\s*\(\s*([^)]+?)\s*\)', lambda m: 'library (%s_%s_EST)' % (m.group(1), tag), out, count=1)
out = re.sub(r'(nom_voltage\s*:\s*)[-\d.]+', lambda m: m.group(1) + volt, out, count=1)
out = re.sub(r'(nom_temperature\s*:\s*)[-\d.]+', lambda m: m.group(1) + temp, out, count=1)
hdr = '/* ESTIMATE, not characterized. Generated from %s (sha256 %s) by multiplying every value of every cell_rise, cell_fall,\n   rise_transition, fall_transition, rise_constraint and fall_constraint table by %.4f (%s).\n   Index axes, capacitances, power and operating_conditions are unchanged; nom_voltage %s, nom_temperature %s. */\n' % (src.split('/')[-1], hashlib.sha256(t.encode()).hexdigest()[:16], f, basis, volt, temp)
open(dst, 'w').write(hdr + out)
d = open(dst).read()[len(hdr):]
vals = lambda s: [[float(n) for v in VAL.findall(m.group(3)) for n in NUM.findall(v[1])] for m in TBL.finditer(s)]
a, b = vals(t), vals(d)
assert len(a) == len(b) and sum(map(len, a)) == sum(map(len, b)), 'table or value count changed'
err = max(abs(y - x * f) for p, q in zip(a, b) for x, y in zip(p, q))
assert err < 1e-6, 'max scaling error %g' % err
norm = lambda s: re.sub(r'library\s*\([^)]*\)', 'L', re.sub(r'(nom_voltage|nom_temperature)\s*:\s*[-\d.]+', r'\1:N', TBL.sub(lambda m: tab(m, lambda x: 'X'), s), count=2), count=1)
assert norm(t) == norm(d), 'text outside the timing tables changed'
cnt = {}
for m in TBL.finditer(t): cnt[m.group(1)] = cnt.get(m.group(1), 0) + 1
print('  %s: factor %.4f, tables %d (%s), values %d, max error %.1e, text outside tables identical' % (dst, f, len(a), ' '.join('%s %d' % kv for kv in sorted(cnt.items())), sum(map(len, a)), err))
