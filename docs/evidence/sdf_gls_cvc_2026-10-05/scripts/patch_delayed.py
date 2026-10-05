"""Copy a cell-model library and drive every *_delayed net from its port: assign X_delayed = X;
OSS-CVC ignores the delayed reference/data arguments of $setuphold/$recrem, which leaves these
nets undriven and the flops dead. Usage: patch_delayed.py in.v out.v"""
import re, sys
src, dst = sys.argv[1:3]
t = open(src).read()
out, pos, mods, nets = [], 0, 0, 0
for m in re.finditer(r'(?ms)^\s*module\s+(\w+)\s*\((.*?)\)\s*;(.*?)^\s*endmodule', t):
    body = m.group(3)
    ports = set(re.findall(r'\w+', m.group(2)))
    ports |= set(re.findall(r'(?m)^\s*input\s+(?:\[[^\]]*\]\s*)?(\w+)', body))
    dl = sorted(set(re.findall(r'\b(\w+)_delayed\b', body)))
    add = [x for x in dl if x in ports and not re.search(r'assign\s+%s_delayed\b' % x, body)]
    if not add:
        continue
    e = m.start() + m.group(0).rfind('endmodule')
    out.append(t[pos:e])
    out.append(''.join('    assign %s_delayed = %s; // added: simulator ignores delayed $setuphold/$recrem arguments\n' % (x, x) for x in add))
    pos = e
    mods += 1; nets += len(add)
out.append(t[pos:])
open(dst, 'w').write(''.join(out))
print('modules patched %d; delayed nets tied %d' % (mods, nets))
