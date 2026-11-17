# Classify the unconstrained endpoints and the SRAM input pins without a hold path.
# Usage: python3 endpoint_class.py <check log> <final nl.v>
import re, sys
log, nl = sys.argv[1], sys.argv[2]
L = open(log).read().split('\n')
ends, take = [], False
for l in L:
    if 'unconstrained endpoints' in l: take = True; continue
    if take:
        if l.startswith('  ') and l.strip(): ends.append(l.strip())
        else: take = False
none = [l.split()[1] for l in L if l.startswith('HOLD ') and l.endswith(' none')]
t = open(nl).read()
tie = {}
for m in re.finditer(r'sky130_fd_sc_hd__conb_1\s+(\S+)\s*\((.*?)\);', t, re.S):
    for pin, net in re.findall(r'\.(HI|LO)\(([^)]*)\)', m.group(2)):
        tie[net.strip().lstrip('\\').strip()] = pin
assigns = dict((a.strip(), b.strip()) for a, b in re.findall(r'assign\s+([^=]+)=\s*([^;]+);', t))
def drv(n):
    if n in tie: return 'tie ' + tie[n]
    if n in assigns: return 'assign ' + assigns[n]
    return 'other'
print('unconstrained endpoints %d' % len(ends))
c = {}
for e in ends:
    k = drv(e); c[k.split()[0]] = c.get(k.split()[0], 0) + 1; print('  %s %s' % (e, k))
print('by driver', c)
nc = [p for p in none if not re.search(r'/clk[01]$', p)]
print('sram input pins without a hold path %d, clock pins %d, others %d' % (len(none), len(none) - len(nc), len(nc)))
for p in nc: print('  ' + p)
