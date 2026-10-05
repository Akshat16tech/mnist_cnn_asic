"""Write arrmon.vh for tb_gls.v (+define+ARRMON): for each named flop, the latest time its D pin
changes after a rising edge at its own CLK pin, maximised over the run (the dynamic arrival that the
simulation's setup check sees), and the earliest change after the edge (dynamic hold side).
Usage: gen_arrmon.py out.vh inst1 inst2 ..."""
import sys
out, insts = sys.argv[1], sys.argv[2:]
L = []
for i, n in enumerate(insts):
    L += ['real am_c%d, am_max%d, am_min%d; integer am_n%d;' % (i, i, i, i),
          'initial begin am_c%d = -1.0; am_max%d = 0.0; am_min%d = 1.0e9; am_n%d = 0; end' % (i, i, i, i),
          'always @(posedge tb.dut.%s.CLK) am_c%d = $realtime;' % (n, i),
          'always @(tb.dut.%s.D) if (am_c%d >= 0.0) begin am_n%d = am_n%d + 1;' % (n, i, i, i),
          '  if ($realtime - am_c%d > am_max%d) am_max%d = $realtime - am_c%d;' % (i, i, i, i),
          '  if ($realtime - am_c%d < am_min%d) am_min%d = $realtime - am_c%d; end' % (i, i, i, i)]
L.append('task am_report; begin')
for i, n in enumerate(insts):
    L.append('  $display("ARRMON %s D changes %%0d: latest after CLK %%0.3f ns, earliest after CLK %%0.3f ns", am_n%d, am_max%d, am_min%d);' % (n, i, i, i))
L += ['  $fflush;', 'end endtask']
open(out, 'w').write('\n'.join(L) + '\n')
print('arrmon.vh: %d flops' % len(insts))
