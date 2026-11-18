import re, sys
txt = open(sys.argv[1]).read().replace('\n+', ' ')
pins = ['clk0', 'clk1', 'addr0[0]', 'din0[0]', 'csb0', 'web0', 'wmask0[0]']
area = {p: 0.0 for p in pins}; nd = {p: 0 for p in pins}; ndev = 0
for line in txt.splitlines():
    t = line.split()
    if not t or t[0][0] not in 'XM' or 'fet' not in line: continue
    ndev += 1
    kv = dict(re.findall(r'(\w+)=([0-9.eE+-]+)u?', line))
    if t[2] in area and 'w' in kv and 'l' in kv:
        area[t[2]] += float(kv['w']) * float(kv['l']); nd[t[2]] += 1
print('devices', ndev)
for p in pins: print('GATE', p, 'devices', nd[p], 'area_um2', round(area[p], 4))
print('scale lines', [l for l in txt.splitlines() if 'scale' in l.lower()][:2])
