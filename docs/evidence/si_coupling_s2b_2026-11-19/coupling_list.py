import sys
src = open(sys.argv[3]).read().split('conn, wl = def_nets(deff)')[0]
exec(src)
conn, wl = def_nets(deff)
tot, cc = spef_caps(spef)
def row(n):
    r = cc[n] / tot[n] if tot.get(n, 0) > 0 else 0.0
    return '%-28s %9.1f %8.4f %7.3f' % (n, wl.get(n, 0), tot.get(n, 0), r)
hdr = '%-28s %9s %8s %7s' % ('net', 'wire um', 'total pF', 'cc/tot')
clk = [n for n in tot if n == 'clk' or n.startswith('clknet')]
print('clock nets', len(clk), 'NDR count from DEF is checked separately')
print('== clock root and level 0 to 5 trunk nets (not leaf)'); print(hdr)
for n in sorted(n for n in clk if not n.startswith('clknet_leaf')): print(row(n))
print('== longest clock net'); print(hdr); print(row(max(clk, key=lambda n: wl.get(n, 0))))
sig = [n for n in tot if n not in clk and tot[n] > 0]
print('== 10 longest signal nets'); print(hdr)
for n in sorted(sig, key=lambda n: -wl.get(n, 0))[:10]: print(row(n))
lon = sorted((n for n in tot if wl.get(n, 0) > 1000), key=lambda n: -wl.get(n, 0))
print('== nets routed over 1000 um', len(lon), 'clock among them', sum(1 for n in lon if n in clk)); print(hdr)
for n in lon: print(row(n))
