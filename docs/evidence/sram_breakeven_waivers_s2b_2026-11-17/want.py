import re, sys
t = open(sys.argv[1]).read(); comp = t[t.index('\nCOMPONENTS'):t.index('END COMPONENTS')]
mst = {m.group(1): m.group(2) for m in re.finditer(r'-\s+(\S+)\s+(\S+)\s', comp)}
OUT = {'X', 'Y', 'Q', 'Q_N', 'HI', 'LO', 'COUT', 'SUM'}; only = 0; withd = 0; sram_in = 0
for s in t[t.index('\nNETS '):t.index('END NETS')].split(';'):
    s = s.strip()
    if not s.startswith('-'): continue
    cs = re.findall(r'\(\s*(\S+)\s+(\S+)\s*\)', s.split('+')[0])
    si = [1 for i, p in cs if 'sky130_sram' in mst.get(i, '') and not p.startswith('dout')]
    gi = [1 for i, p in cs if 'sky130_fd_sc' in mst.get(i, '') and 'diode' not in mst.get(i, '') and p not in OUT]
    if si: sram_in += 1
    if si and not gi: only += 1; withd += any('diode' in mst.get(i, '') for i, p in cs)
print('nets with an SRAM input pin %d; nets whose only gates are SRAM pins %d, of which with a diode %d' % (sram_in, only, withd))
