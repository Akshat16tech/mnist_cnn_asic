#!/usr/bin/env python3
"""Dump the SRAM Liberty timing groups that LIM-01 cites, with line numbers.

For pin addr0 (setup_rising, hold_rising vs clk0) and pin dout1 (vs clk1),
print every line of each matching timing() group verbatim, prefixed by its
line number, plus the lu_table_template each table uses (index_1/index_2),
the file path and its sha256. Read-only.
"""
import hashlib, re, sys

path = sys.argv[1]
raw = open(path, 'rb').read()
lines = raw.decode('utf-8', 'replace').splitlines()
print(f"file   {path}")
print(f"sha256 {hashlib.sha256(raw).hexdigest()}")
print(f"lines  {len(lines)}")

WANT = [('addr0', 'clk0', ('setup_rising', 'hold_rising')),
        ('dout1', 'clk1', None)]

# templates: name -> (start, end)
templates, stack, groups = {}, [], []
for i, ln in enumerate(lines, 1):
    m = re.match(r'\s*(\w+)\s*\(([^)]*)\)\s*\{', ln)
    if m:
        stack.append((m.group(1), m.group(2).strip().strip('"'), i))
    for _ in range(ln.count('}')):
        if not stack:
            break
        kind, name, start = stack.pop()
        if kind == 'lu_table_template':
            templates[name] = (start, i)
        if kind == 'timing':
            owner = [s for s in stack if s[0] in ('pin', 'bus')]
            groups.append((owner, start, i))

def show(a, b):
    for n in range(a, b + 1):
        print(f"{n:7d}: {lines[n-1]}")

used = set()
found = 0
for owner, a, b in groups:
    names = [o[1] for o in owner]
    body = '\n'.join(lines[a-1:b])
    rel = re.search(r'related_pin\s*:\s*"?(\w+)"?', body)
    tt = re.search(r'timing_type\s*:\s*"?(\w+)"?', body)
    rel = rel.group(1) if rel else '-'
    tt = tt.group(1) if tt else '-'
    for pin, clk, types in WANT:
        if any(nm == pin or nm.startswith(pin + '[') for nm in names) and rel == clk \
                and (types is None or tt in types):
            found += 1
            print(f"\n== pin {'/'.join(names)}  related_pin {rel}  timing_type {tt}  (lines {a}-{b})")
            show(a, b)
            used.update(re.findall(r'\w+_(?:rise|fall|constraint|transition)\s*\((\w+)\)', body))
            used.update(re.findall(r'(?:rise|fall)_constraint\s*\((\w+)\)', body))
            # one summary per table (cell_rise, rise_transition, rise_constraint, ...)
            cur = None; tabs = {}
            for l in lines[a-1:b]:
                mt = re.match(r'\s*(\w+)\s*\((\w*)\)\s*\{', l)
                if mt and mt.group(1) not in ('timing',):
                    cur = mt.group(1); tabs.setdefault(cur, []); continue
                if cur and ('values' in l or l.strip().startswith('"')):
                    tabs[cur] += [float(v) for v in re.findall(r'-?\d+\.\d+', l)]
            for k, v in tabs.items():
                if v:
                    print(f"   table {k}: values min {min(v)}  max {max(v)}  ({len(v)} entries)")
for t in sorted(used):
    if t in templates:
        print(f"\n== lu_table_template {t}")
        show(*templates[t])
print(f"\nmatched timing groups: {found}")
