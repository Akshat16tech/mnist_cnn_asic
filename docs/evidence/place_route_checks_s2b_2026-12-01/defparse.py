"""Shared readers for the s2b DEF, the cell LEFs and the flat netlist.
Light Python only; every reader returns plain lists and dicts."""
import re

PHYS = ('sky130_fd_sc_hd__decap', 'sky130_ef_sc_hd__decap', 'sky130_fd_sc_hd__fill', 'sky130_fd_sc_hd__tapvpwrvgnd')
SRAM = 'sky130_sram_1kbyte_1rw1r_8x1024_8'

def clean(n):
    return n.replace('\\', '').strip()

def kind(cell):
    if cell == SRAM:
        return 'sram'
    if cell.startswith(PHYS):
        return 'phys'
    if cell.startswith('sky130_fd_sc_hd__diode'):
        return 'diode'
    return 'func'

def read_lef(paths):
    """MACRO -> {'w','h', 'pins': {pin: (cx, cy, direction)}} in um, pin centre = bbox centre of all PORT rects."""
    out = {}
    for p in paths:
        t = '\n' + open(p).read()
        for m in re.finditer(r'\nMACRO\s+(\S+)(.*?)\n\s*END[ \t]+\1\b', t, re.S):
            name, body = m.group(1), m.group(2)
            sz = re.search(r'SIZE\s+([\d.]+)\s+BY\s+([\d.]+)', body)
            pins = {}
            for pm in re.finditer(r'\n\s*PIN\s+(\S+)(.*?)\n\s*END[ \t]+(\S+)', body, re.S):
                if not pm.group(1) == pm.group(3):
                    continue
                pb = pm.group(2)
                d = re.search(r'DIRECTION\s+(\w+)', pb)
                rs = [tuple(float(v) for v in r) for r in re.findall(r'RECT\s+(-?[\d.]+)\s+(-?[\d.]+)\s+(-?[\d.]+)\s+(-?[\d.]+)', pb)]
                if rs:
                    x0 = min(r[0] for r in rs); y0 = min(r[1] for r in rs); x1 = max(r[2] for r in rs); y1 = max(r[3] for r in rs)
                    pins[pm.group(1)] = ((x0 + x1) / 2, (y0 + y1) / 2, d.group(1) if d else '')
            if sz:
                out[name] = {'w': float(sz.group(1)), 'h': float(sz.group(2)), 'pins': pins}
    return out

def orient(px, py, w, h, o):
    return {'N': (px, py), 'S': (w - px, h - py), 'FN': (w - px, py), 'FS': (px, h - py),
            'W': (h - py, px), 'E': (py, w - px), 'FW': (py, px), 'FE': (h - py, w - px)}[o]

def read_def(path):
    t = open(path).read()
    u = int(re.search(r'UNITS DISTANCE MICRONS (\d+)', t).group(1))
    die = [int(v) / u for v in re.search(r'DIEAREA \( (-?\d+) (-?\d+) \) \( (-?\d+) (-?\d+) \)', t).groups()]
    comp = t[t.index('\nCOMPONENTS'):t.index('END COMPONENTS')]
    comps = {}
    for name, cell, rest in re.findall(r'\n\s*- (\S+) (\S+)(.*?);', comp, re.S):
        m = re.search(r'\+ (?:PLACED|FIXED|COVER) \( (-?\d+) (-?\d+) \) (\w+)', rest)
        if m:
            comps[clean(name)] = (cell, int(m.group(1)) / u, int(m.group(2)) / u, m.group(3))
    pins = {}
    ps = t[t.index('\nPINS'):t.index('END PINS')]
    for e in re.split(r'\n\s*- ', ps)[1:]:
        m = re.search(r'\+ (?:PLACED|FIXED|COVER) \( (-?\d+) (-?\d+) \)', e)
        if m:
            pins[clean(e.split()[0])] = (int(m.group(1)) / u, int(m.group(2)) / u)
    ns = t[t.index('\nNETS'):t.index('END NETS')]
    nets = []
    for e in re.split(r'\n\s*- ', ns)[1:]:
        name = clean(e.split()[0])
        head = e.split('+', 1)[0]
        conns = [(clean(a), clean(b)) for a, b in re.findall(r'\(\s*(\S+)\s+(\S+)\s*\)', head)]
        use = re.search(r'\+ USE (\w+)', e)
        r = e.find('+ ROUTED')
        segs = []; bad = 0
        if r >= 0:
            route = e[r + len('+ ROUTED'):]
            route = route.split(';')[0]
            route = re.split(r'\n\s*\+ ', route)[0]
            for el in re.split(r'\bNEW\b', route):
                tok = re.findall(r'\(|\)|[^\s()]+', el)
                if not tok:
                    continue
                layer = tok[0]; i = 1; pts = []; last = None
                while i < len(tok):
                    if tok[i] == 'RECT':
                        i += 1
                        while i < len(tok) and not tok[i] == ')':
                            i += 1
                        i += 1; continue
                    if tok[i] == '(':
                        j = tok.index(')', i)
                        v = tok[i + 1:j]
                        x = last[0] if v[0] == '*' else int(v[0]) / u
                        y = last[1] if v[1] == '*' else int(v[1]) / u
                        pts.append((x, y)); last = (x, y); i = j + 1; continue
                    i += 1
                for a, b in zip(pts, pts[1:]):
                    dx, dy = abs(b[0] - a[0]), abs(b[1] - a[1])
                    if dx and dy:
                        bad += 1
                    segs.append((layer, dx, dy))
        nets.append({'name': name, 'conns': conns, 'use': use.group(1) if use else 'SIGNAL', 'segs': segs, 'diag': bad})
    return {'u': u, 'die': die, 'comps': comps, 'pins': pins, 'nets': nets}

def pin_xy(d, lef, inst, pin):
    if inst == 'PIN':
        return d['pins'].get(pin)
    c = d['comps'].get(inst)
    if not c or c[0] not in lef:
        return None
    m = lef[c[0]]; p = m['pins'].get(pin)
    if not p:
        return None
    ox, oy = orient(p[0], p[1], m['w'], m['h'], c[3])
    return (c[1] + ox, c[2] + oy)

def read_nl(path):
    """instance -> (cell, {pin: net}) from the flat netlist, names cleaned."""
    t = open(path).read()
    out = {}
    for cell, inst, body in re.findall(r'\n\s*(sky130_\w+)\s+(\\?\S+)\s*\((.*?)\);', t, re.S):
        conn = {}
        for p, n in re.findall(r'\.(\w+)\(([^()]*)\)', body):
            n = n.strip()
            if n.startswith('{'):
                bits = [clean(b) for b in n.strip('{}').split(',')]
                for k, b in enumerate(bits):
                    conn['%s[%d]' % (p, len(bits) - 1 - k)] = b
            else:
                conn[p] = clean(n)
        out[clean(inst)] = (cell, conn)
    return out

def module_of(net):
    n = clean(net)
    if '.' not in n or not n.startswith('u_'):
        return None
    parts = n.split('.')
    if any(p.startswith('u_mac_array') for p in parts):
        return 'mac array'
    return parts[0]
