import re, sys
t = open(sys.argv[1]).read()
OUT = {'X','Y','Q','Q_N','LO','HI'}; PWR = {'VPWR','VGND','VPB','VNB'}
drv = {}
for m in re.finditer(r'^\s*(sky130_\w+)\s+(\\\S+\s|\S+)\s*\((.*?)\);', t, re.M | re.S):
    cell, inst, body = m.group(1), m.group(2).strip(), m.group(3)
    pins = {p: v.strip() for p, v in re.findall(r'\.(\w+)\(\s*([^()]*?)\s*\)', body)}
    for p, v in pins.items():
        if p in OUT and v: drv[v] = (cell, inst, p, pins)
def trace(net, depth=0):
    while depth < 5:
        if net not in drv: print('   '*depth + f'{net}  <- no cell driver (port or constant)'); return
        cell, inst, p, pins = drv[net]
        ins = {k: v for k, v in pins.items() if k not in OUT and k not in PWR}
        print('   '*depth + f'{net}  <- {cell} {inst} .{p}  inputs {ins}')
        if not ins or cell.startswith('sky130_fd_sc_hd__df'): return
        net = next(iter(ins.values())); depth += 1
for n in sys.argv[2:]:
    print(f'== {n}'); trace(n)
