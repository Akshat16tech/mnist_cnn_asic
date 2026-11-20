# Compares a 19 ns reproduction with the p63 reference and prints REPRO RESULT PASS, REVIEW or FAIL.
# usage: repro_compare.py REF_METRICS NEW_METRICS SUMMARY NEW_STA_LOGS REF_STA_LOGS NEW_STA_TCL ETAG MDRC_OUT
import json, re, sys, os, glob
rj, nj, summ, nlog, rlog = sys.argv[1:6]
tcld, etag, mdrc = sys.argv[6:9]
r = json.load(open(rj)); n = json.load(open(nj))
def f(x):
    try: return float(x)
    except (TypeError, ValueError): return None
bad = []
print('== signoff checks (reference p63 -> reproduction)')
for k in ['klayout__drc_error__count', 'magic__drc_error__count', 'design__lvs_error__count', 'design__xor_difference__count', 'route__drc_errors',
          'antenna__violating__nets', 'design__max_cap_violation__count', 'design__max_fanout_violation__count']:
    if k not in r: print('  %s: not in the reference, skipped' % k); continue
    a, b = f(r.get(k)), f(n.get(k)); ok = b is not None and b == a
    print('  %s: %s -> %s %s' % (k, r.get(k), n.get(k), 'ok' if ok else 'FAIL'))
    if not ok: bad.append(k)
cs = sorted(set(k.split(':', 1)[1] for k in r if k.startswith('timing__setup__ws__corner:')))
print('== flow STA worst slack by corner, ns (reference -> reproduction; gate: reproduction >= 0)')
if len(cs) == 0: bad.append('no corner timing keys in the reference')
for c in cs:
    for kind in ('setup', 'hold'):
        k = 'timing__%s__ws__corner:%s' % (kind, c); a, b = f(r.get(k)), f(n.get(k)); ok = b is not None and b >= 0
        print('  %s %s: %s -> %s (delta %s) %s' % (kind, c, a, b, '%+.4f' % (b - a) if a is not None and b is not None else '-', 'ok' if ok else 'FAIL'))
        if not ok: bad.append(k)
s = open(summ, errors='replace').read()
m = re.search(r'SRAM address pins above 0\.077 ns[^:]*: (\d+) of (\d+) listed; worst (\S+)', s)
ok = bool(m) and m.group(1) == '0' and int(m.group(2)) > 0
print('== SRAM address pins above 0.077 ns: %s %s' % ('%s of %s, worst %s' % m.groups() if m else 'line not found in summary.txt', 'ok' if ok else 'FAIL'))
if not ok: bad.append('address pins')
logs = sorted(glob.glob(nlog + '/*.log')); res = lambda q: [l.strip() for l in open(q, errors='replace') if l.startswith('RESULT ')]
with_res = [p for p in logs if res(p)]; dl = []
for p in logs:
    rp = os.path.join(rlog, os.path.basename(p))
    if os.path.exists(rp):
        a, b = res(rp), res(p)
        dl += ['  %s: %s -> %s' % (os.path.basename(p), x, y) for x, y in zip(a, b) if not x == y]
        if not len(a) == len(b): dl.append('  %s: %d RESULT lines in p63, %d here' % (os.path.basename(p), len(a), len(b)))
    else: dl.append('  %s: no p63 log to compare' % os.path.basename(p))
print('== estimate-library STA: %d logs, %d with RESULT lines; RESULT lines differing from p63: %d' % (len(logs), len(with_res), len(dl)))
for x in dl[:15]: print(x)
if not (len(logs) == 11 and len(with_res) == 11): bad.append('STA logs')
dif, miss = [], []
for k in sorted(r):
    a, b = f(r.get(k)), f(n.get(k))
    if a is None: continue
    if b is None: miss.append(k); continue
    if a == b: continue
    dif.append((abs(b - a) / abs(a) if a else float('inf'), k, a, b))
nn = sum(1 for k in r if f(r.get(k)) is not None)
print('== numeric metrics: %d in the reference, %d differ, %d missing here' % (nn, len(dif), len(miss)))
for rel, k, a, b in sorted(dif, reverse=True)[:20]: print('  %s: %s -> %s (%s)' % (k, a, b, '%.3f %%' % (100 * rel) if rel < float('inf') else 'from 0'))
over = [k for rel, k, a, b in dif if rel > 0.01 and not k.startswith('timing__')]
print('== bands, one-sided (reproduction may be better than the reference, not worse): setup -0.1 ns, hold -0.010 ns, hold floor 0.030 ns')
for c in cs:
    for kind, band in (('setup', 0.1), ('hold', 0.010)):
        key = 'timing__%s__ws__corner:%s' % (kind, c); a, b = f(r.get(key)), f(n.get(key))
        ok = a is not None and b is not None and b >= a - band and (kind == 'setup' or b >= 0.030)
        print('  %s %s: %s -> %s %s' % (kind, c, a, b, 'ok' if ok else 'FAIL'))
        if not ok: bad.append('band ' + key)
sk = sorted(x for x in n if x.startswith('design__max_slew_violation__count__corner:') and '_ss_' in x)
print('== max slew count at the ss corners (gate: exactly 220)')
if not sk: bad.append('no ss max slew keys')
for x in sk:
    v = f(n.get(x)); ok = v == 220; print('  %s: %s %s' % (x, n.get(x), 'ok' if ok else 'FAIL'))
    if not ok: bad.append(x)
tcls = sorted(glob.glob(tcld + '/*.tcl')); print('== db and spef origin of %d STA Tcl files (gate: both from runs/%s/final/)' % (len(tcls), etag))
if len(tcls) != 11: bad.append('STA tcl count %d' % len(tcls))
for t in tcls:
    rd = [l for l in open(t) if l.startswith(('read_db', 'read_spef'))]
    ok = len(rd) == 2 and all(('/runs/%s/final/' % etag) in l for l in rd)
    if not ok: print('  %s FAIL' % os.path.basename(t)); bad.append('origin ' + os.path.basename(t))
mres = [l.strip() for l in open(mdrc, errors='replace') if l.startswith('result')] if os.path.exists(mdrc) else []
ok = len(mres) > 0 and re.search(r'COUNT:?\s*0\b', mres[-1]) is not None
print('== hybrid Magic DRC result: %s %s' % (mres[-1] if mres else 'no result line', 'ok' if ok else 'FAIL'))
if not ok: bad.append('magic drc')
print('== gates failing: %s' % (bad or 'none'))
print('== metrics over 1 %% (timing keys excluded): %s; missing: %s' % (over or 'none', miss[:10] or 'none'))
print('REPRO RESULT %s' % ('FAIL' if bad else 'REVIEW' if over or miss else 'PASS'))
