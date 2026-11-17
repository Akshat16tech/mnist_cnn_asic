import sys, re
src, dst, mode, val = sys.argv[1:5]; val = float(val)
t = open(src).read(); out = []; pos = 0; n = 0
def fix(mm):
    global n; n += 1
    f = (lambda v: v * val) if mode.endswith('mul') else (lambda v: v + val)
    return mm.group(1) + re.sub(r'-?\d+\.\d+', lambda x: '%.6f' % f(float(x.group(0))), mm.group(2)) + mm.group(3)
for m in re.finditer(r'timing\s*\(\s*\)\s*\{', t):
    if m.start() < pos: continue
    i = m.end(); d = 1
    while d: d += (t[i] == '{') - (t[i] == '}'); i += 1
    g = t[m.start():i]; tt = re.search(r'timing_type\s*:\s*"?(\w+)"?', g); tt = tt.group(1) if tt else ''
    if mode == 'ssmul': kinds = ('cell_rise', 'cell_fall') if tt == 'falling_edge' else ('rise_constraint', 'fall_constraint') if tt == 'setup_rising' else ()
    else: kinds = ('rise_constraint', 'fall_constraint') if tt == 'hold_rising' else ()
    for k in kinds: g = re.sub(r'(%s\s*\(\s*"?\w+"?\s*\)\s*\{[^{}]*?values\s*\()([^;]*?)(\)\s*;)' % k, fix, g)
    out.append(t[pos:m.start()]); out.append(g); pos = i
out.append(t[pos:]); open(dst, 'w').write(''.join(out)); print(dst.split('/')[-1], mode, val, 'tables changed', n)
