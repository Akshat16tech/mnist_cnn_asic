"""Cells and area per class of a sky130 layout. Usage: python3 area_split.py LIBERTY NETLIST DEF"""
import collections
import hashlib
import re
import sys

TAP_AREA = 0.46 * 2.72  # um2, footprint of tapvpwrvgnd_1; the Liberty has no tap cell
PREFIX = re.compile(r'sky130_(?:fd|ef)_sc_hd__')

def liberty_areas(path):
    area, cell = {}, None
    for line in open(path, encoding='utf-8', errors='replace'):
        m = re.match(r'\s*cell\s*\(\s*"?([\w$]+)"?\s*\)', line)
        if m:
            cell = m[1]
            continue
        m = re.match(r'\s*area\s*:\s*"?([\d.]+)', line)
        if m and cell and cell not in area:
            area[cell] = float(m[1])
    return area

def kind(inst, cell):
    if not PREFIX.match(cell):
        return 'SRAM'
    s = PREFIX.sub('', cell)
    if s.startswith('decap'):
        return 'decap'
    if s.startswith('fill'):
        return 'fill'
    if s.startswith('tapvpwrvgnd'):
        return 'taps'
    if s.startswith('diode'):
        return 'antenna diodes'
    if s.startswith('conb'):
        return 'tie cells'
    if s.startswith('df'):
        return 'flops'
    if re.match(r'clkbuf_(leaf|clk|\d)|clkload', inst):
        return 'CTS buffers and clock loads'
    if re.match(r'hold\d', inst):
        return 'hold cells'
    if re.match(r'buf|clkbuf|dlygate|dlymetal|bufbuf|bufinv|probe', s):
        return 'other buffers and delay cells'
    return 'logic'

def netlist_cells(path):
    text = open(path, errors='replace').read()
    return [(m[2].lstrip('\\'), m[1]) for m in re.finditer(r'(?m)^\s*(sky130_\w+)\s+(\\\S+|[\w$]+)\s*\(', text)]

def def_cells(path):
    out, on = [], False
    for line in open(path, errors='replace'):
        if line.startswith('COMPONENTS '):
            on = True
        elif line.startswith('END COMPONENTS'):
            break
        elif on:
            m = re.match(r'\s*- (\S+) (\S+)', line)
            if m:
                out.append((m[1].replace('\\', ''), m[2]))
    return out

lib, netlist, layout = sys.argv[1:]
for p in (lib, netlist, layout):
    print('%s  %s' % (hashlib.sha256(open(p, 'rb').read()).hexdigest()[:16], p.split('/')[-1]))
area = liberty_areas(lib)
cells = def_cells(layout)
count, total, no_area = collections.Counter(), collections.Counter(), collections.Counter()
for inst, cell in cells:
    k = kind(inst, cell)
    count[k] += 1
    if k in ('SRAM', 'decap', 'fill'):
        continue
    if k == 'taps':
        total[k] += TAP_AREA
    elif cell in area:
        total[k] += area[cell]
    else:
        no_area[cell] += 1
all_area = sum(total.values())
print('\n%-32s %8s %12s %8s' % ('class', 'cells', 'area, um2', 'share'))
for k in sorted(total, key=lambda k: -total[k]):
    print('%-32s %8d %12.1f %6.2f %%' % (k, count[k], total[k], 100 * total[k] / all_area))
print('%-32s %8d %12.1f' % ('standard cells', sum(count[k] for k in total), all_area))
ends = sum(1 for inst, cell in cells if inst.startswith('PHY_EDGE'))
wide = sum(1 for inst, cell in cells if cell.endswith('decap_12'))
print('\ndecap %d, of them %d at the row ends and %d decap_12; fill %d; both %d; SRAMs %d' % (count['decap'], ends, wide, count['fill'], count['decap'] + count['fill'], count['SRAM']))
print('cells with no area found: %s' % (dict(no_area) or 'none'))
same = collections.Counter(kind(i, c) for i, c in netlist_cells(netlist)) == count
print('netlist and DEF give the same count in every class: %s' % ('yes' if same else 'NO'))
