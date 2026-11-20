# Linear interpolation of slew_floor.txt at the SRAM pin capacitance, between the second and third table loads.
# usage: python3 slew_interp.py slew_floor.txt
import re, sys
L = open(sys.argv[1]).read().splitlines()
cap = float([l for l in L if l.startswith('addr0 capacitance')][0].split()[2])
print('pin capacitance pF', round(cap, 5))
for l in L:
    m = re.match(r'(\S+) (\S+) slew_in (\S+) load \[(.*?)\] slew_out \[(.*?)\]', l)
    if not m: continue
    ld = [float(x) for x in m.group(4).split(',')]; so = [float(x) for x in m.group(5).split(',')]
    f = (cap - ld[1]) / (ld[2] - ld[1]); print(m.group(1), m.group(2), 'slew_in', m.group(3), 'slew_out_ns', round(so[1] + f * (so[2] - so[1]), 4))
