# Copy an extracted SPICE netlist and move the first pin of one top-level logic cell instance onto a new net.
# Fill, decap, tap, diode, tie and endcap cells are skipped so the plant lands on a real signal pin.
# usage: python3 canary2.py IN.spice OUT.spice TOPCELL
import re, sys
src, dst, top = sys.argv[1], sys.argv[2], sys.argv[3]
skip = re.compile(r'fill|decap|tap|diode|conb|PHY_EDGE|FILLER|TAP', re.I)
lines = open(src).read().split('\n')
inside = False; done = False
for i, ln in enumerate(lines):
    t = ln.split()
    if t[:2] == ['.subckt', top]: inside = True; continue
    if inside and t[:1] == ['.ends']: inside = False
    nxt = lines[i + 1] if i + 1 < len(lines) else ''
    if (inside and not done and ln.startswith('X') and len(t) > 4 and t[-1].startswith('sky130_fd_sc_hd__')
            and not skip.search(t[-1]) and not skip.search(t[0]) and not nxt.startswith('+')
            and t[1] not in ('VPWR', 'VGND', 'VPB', 'VNB', 'VDD', 'VSS')):
        print('before', ln); t[1] = 'canary_open'; lines[i] = ' '.join(t); print('after ', lines[i]); done = True
open(dst, 'w').write('\n'.join(lines))
print('patched', done)
