# Timing signoff, failed 8: Input hold at the slow corner padded the AXI write decode, 2026-10-23

Entry:    input hold padded the AXI write decode (docs/journal/DEBUG_JOURNAL.md), classed major failure
Date:     2026-10-23
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-071, quoted below (other entries named in [brackets])
Final:    timing_passed

## Result
It passed DRC, LVS and XOR with setup +0.403 ns at max_ss (p81 +0.617) and 828 hold buffers (p81 767). The worst setup path, s_awaddr[1] to _29537_, still carried 4 dlygate4sd3_1 cells: 4.76 ns of the 11.12 ns after the input delay.

## Cause
One -min input delay serves every corner, while the capture flops get their clock 2.5 to 3.5 ns late at ss, so short input paths fail hold there and the padding lands on the setup-critical path at the corner where each cell costs about 1 ns. The slave let s_awaddr, s_wdata and s_bready reach wr_go and the register decode in the cycle the handshake finished.

## Change
A write now takes effect from aw_addr_q and w_data_q the cycle after both halves are held and B is empty (875d372). The AXI inputs reach only the hold registers, the readies, s_bvalid and the read-channel registers. Each write now ends one clock later; image 0 is done after 69,526 status polls, 68,866 before. test_axi 8/8, test_pool 5/5, test_real_mnist 6 passed and 1 skipped with 50 of 50, test_coverage_gaps 3/3 and test_layer_cycles 1/1 pass on the new slave; the 500-image run gives 497/500 with the same misses on 340, 449 and 460, and 500/500 equal to the INT8 model (docs/evidence/regression_500_2026-10-24.log). p83_19ns_axireg (875d372, same SDC) passes DRC, LVS and XOR with setup +1.865 ns at max_ss and hold +0.107 ns at max_ff.

## Full entry from the record

p82_19ns_iomodel (c5ac69a) moved the AXI input delays onto the clock tree: -min 0.3 + 0.954 = 1.254 ns, -max 6.0 + 3.459 = 9.459 ns, from the insertion measured on p81. It passed DRC, LVS and XOR with setup +0.403 ns at max_ss (p81 +0.617) and 828 hold buffers (p81 767). The worst setup path, s_awaddr[1] to _29537_, still carried 4 dlygate4sd3_1 cells: 4.76 ns of the 11.12 ns after the input delay.

STA on p82's final odb and SPEF shows what each cell was for. Without its delay cells the s_awaddr[1] branch through hold2515 and hold61 has +0.279 ns hold slack at min_ff and -0.802 ns at max_ss. s_wdata[29] to _29537_ through hold146 is -0.815 ns at max_ss without padding, and the worst hold path in the design at max_ss, s_awvalid to _29545_, is +0.354 ns with hold64 and -0.726 ns without it. Only hold147 fixes a fast-corner path, the feedback of _29537_ onto itself (+0.050 ns at min_ff without it). One -min input delay serves every corner, while the capture flops get their clock 2.5 to 3.5 ns late at ss, so short input paths fail hold there and the padding lands on the setup-critical path at the corner where each cell costs about 1 ns.

The slave let s_awaddr, s_wdata and s_bready reach wr_go and the register decode in the cycle the handshake finished. A write now takes effect from aw_addr_q and w_data_q the cycle after both halves are held and B is empty (875d372). The AXI inputs reach only the hold registers, the readies, s_bvalid and the read-channel registers. Each write now ends one clock later; image 0 is done after 69,526 status polls, 68,866 before. test_axi 8/8, test_pool 5/5, test_real_mnist 6 passed and 1 skipped with 50 of 50, test_coverage_gaps 3/3 and test_layer_cycles 1/1 pass on the new slave; the 500-image run gives 497/500 with the same misses on 340, 449 and 460, and 500/500 equal to the INT8 model (docs/evidence/regression_500_2026-10-24.log).

p83_19ns_axireg (875d372, same SDC) passes DRC, LVS and XOR with setup +1.865 ns at max_ss and hold +0.107 ns at max_ff. The worst setup path is now flop to flop, _29106_ to _29184_, and its 3 delay cells are hold fixes: hold3189 and hold130 sit on the feedback of _29106_ and _29184_ onto themselves, which have +0.176 and +0.048 ns at min_ff without them, under the 0.2 ns margin; hold129 is one of 3 cells on s_wdata[30] to _29184_, -0.886 ns at max_ss without them. The worst hold path at max_ss is now s_araddr[0] to _31718_, a pin-to-register path. Hold buffers went from 828 to 896; where the extra ones sit was not counted. The ECO for the 226 max-slew violations and 31 antenna nets has not been run on this layout.

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   setup at max_ss and hold buffer count, p81 and p82
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md entry text, values: +0.617, +0.403, 767, 828, 4.76, 11.12 | d4fbc4f9d0bbd276 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| regression_500_2026-10-24.log | repo at 3a3fd70: docs/evidence/regression_500_2026-10-24.log | 97f1359131b1a863 |
