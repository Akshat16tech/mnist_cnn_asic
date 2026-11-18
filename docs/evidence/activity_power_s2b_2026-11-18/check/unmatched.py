import sys, re, collections
nl, spef = sys.argv[1], sys.argv[2]
txt = open(nl, errors='replace').read()
port_of = {}
for m in re.finditer(r'sky130_sram_1kbyte\S*\s+(\S+)\s*\((.*?)\);', txt, re.S):
    for port in ('dout0', 'dout1'):
        p = re.search(r'\.' + port + r'\s*\((.*?)\)\s*[,)]?\s*(?=\.|$)', m.group(2), re.S)
        if p:
            for t in p.group(1).strip().strip('{}').split(','):
                if t.strip():
                    port_of[t.strip().replace('\\', '')] = port
seen = set()
for l in open(spef, errors='replace'):
    if l.startswith('*') and len(l) > 1 and l[1].isdigit():
        w = l.split()
        if len(w) == 2:
            seen.add(w[1].replace('\\', ''))
    elif l.startswith('*D_NET'):
        seen.add(l.split()[1].replace('\\', ''))
flat = txt.replace('\\', '')
c = collections.Counter()
for n, port in port_of.items():
    if n in seen:
        continue
    uses = len(re.findall(r'(?<![\w.\[\]])' + re.escape(n) + r'(?![\w.\[\]])', flat))
    c[(port, min(uses, 3))] += 1
    if sum(c.values()) <= 4:
        print('  unmatched', port, n, 'netlist uses', uses)
print('unmatched by port and netlist uses (3 means 3 or more):', dict(c))
