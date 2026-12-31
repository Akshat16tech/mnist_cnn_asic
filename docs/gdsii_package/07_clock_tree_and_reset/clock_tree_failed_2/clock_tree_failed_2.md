# Clock tree and reset, failed 2: Clock pin moved above the CTS root, a negative result, 2026-10-26

Entry:    clock pin moved above the CTS root (docs/journal/DEBUG_JOURNAL.md), classed major failure
Date:     2026-10-26
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-074, quoted below (other entries named in [brackets])
Final:    clock_tree_passed

## Result
The clk pin sat at x 21.39 on the north edge only because the pin order was `.*` and clk sorts first. The CTS root clkbuf_0_clk sits at (1041.90, 1066.24), so on p90 the root net clk was 2010.0 um routed. config_ring_c40_h10_clk43.json differs from config_ring_c40_h10.json only in FP_PIN_ORDER_CFG: clk moves to slot 43 at x 1030.17, directly above the root buffer, and the 43 pins in slots 1 to 43 (rst to s_rdata[25]) each move one 23.46 um slot west, so the run changed clk and those 43 pins together.

## Cause
At max_ss the arrival at the root buffer input fell from 0.0498 to 0.0188 ns and at the level-1 inputs from 0.5163 to 0.4638 ns, but by level 3 it was 1.4186 against 1.4240 ns and at the leaf buffers 2.6784 against 2.6812 ns. The root wire was about 1.6 % of the 3.05 ns mean insertion delay at max_ss; the rest is in the six buffer levels and the leaf nets of the tree.

## Change
Stage 2 stays on config_ring_c40_h10.json with p90; the clk43 files stay committed and unused, and p98 stays in the ledger as a failed experiment.

## Full entry from the record

The clk pin sat at x 21.39 on the north edge only because the pin order was `.*` and clk sorts first. The CTS root clkbuf_0_clk sits at (1041.90, 1066.24), so on p90 the root net clk was 2010.0 um routed. config_ring_c40_h10_clk43.json differs from config_ring_c40_h10.json only in FP_PIN_ORDER_CFG: clk moves to slot 43 at x 1030.17, directly above the root buffer, and the 43 pins in slots 1 to 43 (rst to s_rdata[25]) each move one 23.46 um slot west, so the run changed clk and those 43 pins together. The PDN-only run p94_ring_c40h10clk43_pdn gave the same 59 PDN-0110, 0 PDN-0178, 0 PDN-0179 and 0 errors as p88_ring_c40h10_pdn with both nets connected, and p97_ring_c40h10clk43_io put all 88 pins on their expected slots.

p98_19ns_ring_c40h10_clk43 kept the root buffer at (1041.90, 1066.24) and routed the root net in 1001.2 um against 2010.0 on p89_19ns_ring_c40h10, with 1003.05 um predicted from the pin and buffer positions. Standalone STA reproduced the flow's worst slack at all 9 corners of both runs. At max_ss the arrival at the root buffer input fell from 0.0498 to 0.0188 ns and at the level-1 inputs from 0.5163 to 0.4638 ns, but by level 3 it was 1.4186 against 1.4240 ns and at the leaf buffers 2.6784 against 2.6812 ns. The mean flop clock arrival moved by -0.0106 to +0.0079 ns across the 9 corners (3.0488 to 3.0567 ns at max_ss), setup skew at max_ss went from 1.3825 to 1.4197 ns and hold skew from -1.3788 to -1.3773 ns. Clock wire went from 58,958.2 to 59,783.1 um in total.

p98 also brought one max-cap violation that p89 h10 did not have, u_feat_buf.g_sram[5].u_sram/dout1[6] at 0.027988 pF against 0.027560 at max_ss, and only at the three max-RC corners. The worst input-port hold at max_ss went from 0.1722 ns on s_bready to 0.2281 ns on s_wvalid, a different path. Setup at max_ss fell from +2.2199 to +1.8060 ns and max-slew rose from 238 to 256; those come from placement moving with the pins and were not used to decide.

The root wire was about 1.6 % of the 3.05 ns mean insertion delay at max_ss; the rest is in the six buffer levels and the leaf nets of the tree. I did not run the antenna ECO on p98, because the ECO does not rebuild the tree: p89 h10 to p90 moved flop clock arrivals by at most 0.0431 ns. Stage 2 stays on config_ring_c40_h10.json with p90; the clk43 files stay committed and unused, and p98 stays in the ledger as a failed experiment. The arrival read also showed that get_property arrival_max_rise on a clock buffer pin crashes this OpenROAD build unless timing has been updated first.

## Files

tool.png   real lines of the clock evidence: root net 2010.0 um on p89 against 1001.2 um on p98, and clock arrival by tree level at max_ss
plot.svg   root wire length and clock arrival by tree level, p89 against p98 clk43
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md entry text, values: 2010.0, 1001.2, 1003.05, 0.0498, 0.0188, 0.5163, 0.4638, 1.4186, 1.4240, 2.6784, 2.6812, 2.2199, 1.8060 | e565ca9f112b754a |
| p98pre.txt | repo at 3a3fd70: docs/evidence/clock_entry_2026-10-26/p98pre.txt | 383049feb029873a |
| levels3.txt | repo at 3a3fd70: docs/evidence/clock_entry_2026-10-26/levels3.txt | 29119b951d483f16 |
| tool.png | rendered from the lines above | 4a9419b49b28362e |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
