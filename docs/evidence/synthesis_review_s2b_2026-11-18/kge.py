import sys, re
t = open(sys.argv[1]).read()
area = float(re.search(r"Chip area for module '\\?\S+': ([0-9.]+)", t).group(1))
seq = float(re.search(r'used for sequential elements: ([0-9.]+)', t).group(1))
cnt = dict((m, int(n)) for m, n in re.findall(r'^\s+(sky130_fd_sc_hd__\S+)\s+(\d+)\s*$', t, re.M))
cells = int(re.search(r'Number of cells:\s+(\d+)', t).group(1))
nb = (cnt.get('sky130_fd_sc_hd__buf_1', 0) + cnt.get('sky130_fd_sc_hd__conb_1', 0)) * 3.7536
print('cells %d, area %.4f um2, sequential %.4f um2 (%.2f%%)' % (cells, area, seq, seq / area * 100))
print('kGE at 3.75 um2: all %.2f, without buf_1 and conb_1 %.2f, combinational %.2f' % (area / 3750, (area - nb) / 3750, (area - seq) / 3750))
