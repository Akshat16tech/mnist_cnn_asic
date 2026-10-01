"""Print every values() table of a Liberty file grouped by its enclosing group,
timing_type and entry count, plus per-pin max_transition.
Usage: python3 dump_lib_tables.py FILE.lib"""
import re, sys
from collections import Counter
t = open(sys.argv[1]).read()
for m in re.finditer(r'lu_table_template\s*\(\s*(\w+)\s*\)\s*\{(.*?)\}', t, re.S):
    print("template", m.group(1), re.findall(r'(index_\d)\s*\(\s*"([^"]*)"', m.group(2)))
opens = [(m.start(), m.group(1)) for m in re.finditer(r'(\w+)\s*\([^(){};]*\)\s*\{', t)]
tts = [(m.start(), m.group(1)) for m in re.finditer(r'timing_type\s*:\s*"?(\w+)"?', t)]
def last_before(lst, pos):
    r = None
    for p, v in lst:
        if p < pos: r = v
        else: break
    return r
c = Counter(); vals = {}
for m in re.finditer(r'values\s*\((.*?)\)\s*;', t, re.S):
    g = last_before(opens, m.start())
    tt = last_before(tts, m.start()) if g in ('rise_constraint', 'fall_constraint') else '-'
    nums = [float(x) for x in re.findall(r'-?\d+(?:\.\d+)?(?:[eE]-?\d+)?', m.group(1))]
    k = (g, tt, len(nums)); c[k] += 1; vals.setdefault(k, set()).update(nums)
print("group, timing_type, entries/table, tables, distinct values")
for k, v in sorted(c.items(), key=str):
    print(f"  {k[0]:18s} {str(k[1]):16s} {k[2]:2d} {v:3d}  {sorted(vals[k])}")
for m in re.finditer(r'(pin|bus)\s*\(\s*"?(\w+)"?\s*\)\s*\{', t):
    mt = re.search(r'max_transition\s*:\s*([\d.]+)', t[m.end():m.end()+600])
    if mt: print("max_transition", m.group(1), m.group(2), mt.group(1))
d = re.search(r'default_max_transition\s*:\s*([\d.]+)', t)
print("default_max_transition", d.group(1) if d else "none")
