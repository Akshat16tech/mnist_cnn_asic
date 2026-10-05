"""Write xcheck.vh for tb_gls.v (enabled by +define+XCHECK):
- every 100 clocks, each flop of the netlist is sampled 1 ns after the rising edge; a flop that had a
  known value and is now X is logged to xevents.txt with the time (first 500 events): the first such
  event that the other model does not have is the root, the later ones are its spread;
- at the end, every flop whose Q is X is listed in xflops.txt.
Usage: gen_xcheck.py netlist.v out.vh"""
import re, sys
nl, out = sys.argv[1:3]
t = open(nl).read()
fl = [(ty, nm) for ty, nm, body in re.findall(r'(?ms)^\s*(sky130_fd_sc_hd__\w+)\s+(\\\S+|\S+)\s*\((.*?)\)\s*;', t)
      if re.search(r'\.Q\s*\(', body)]   # every cell instance with a Q pin (flops and latches; not dlygate/dlymetal delay cells)
N = len(fl)
def ref(nm): return 'tb.dut.%s .Q' % nm if nm.startswith('\\') else 'tb.dut.%s.Q' % nm
def lab(nm, ty): return '%s %s' % (nm.replace('\\', '\\\\'), ty)
L = ['reg [0:%d] xc_k; integer xc_n, xc_fd, xc_ev, xc_efd;' % (N - 1),
     'initial begin xc_k = 0; xc_ev = 0; xc_efd = $fopen("xevents.txt"); end',
     'task xc_scan; begin']
for i, (ty, nm) in enumerate(fl):
    L.append('  if (^%s === 1\'bx) begin if (xc_k[%d]) begin xc_k[%d] = 0; xc_ev = xc_ev + 1; if (xc_ev <= 500) $fdisplay(xc_efd, "%%0t %s", $time); end end else xc_k[%d] = 1;' % (ref(nm), i, i, lab(nm, ty), i))
L += ['end endtask',
      'always begin repeat (100) @(posedge tb.clk); #1; xc_scan; end',
      'task xc_report; begin', '  xc_n = 0; xc_fd = $fopen("xflops.txt");']
for ty, nm in fl:
    L.append('  if (^%s === 1\'bx) begin xc_n = xc_n + 1; $fdisplay(xc_fd, "%s"); end' % (ref(nm), lab(nm, ty)))
L += ['  $fclose(xc_fd); $fclose(xc_efd);',
      '  $display("%%0t X flops at end: %%0d of %d; known-to-X events: %%0d", $time, xc_n, xc_ev); $fflush;' % N, 'end endtask']
open(out, 'w').write('\n'.join(L) + '\n')
print('flops %d (types %d) -> %s' % (N, len(set(ty for ty, _ in fl)), out))
