# RTL verification, failed 2: "cycle=65773" is a poll count; one image is 335,160 clocks, 2026-09-25

Entry:    poll loop counted as clocks (docs/journal/DEBUG_JOURNAL.md), classed minor failure / method error
Date:     2026-09-25
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-031, quoted below (other entries named in [brackets])
Final:    verification_passed

## Result
The 500-image regression prints `cycle=65773` for every image.

## Cause
It counts iterations of the status-poll loop in `tb/test_top/test_real_mnist.py` (lines 74 to 82), not clocks. Each iteration waits one edge and then calls `axi_read`, which takes 4 more edges because `s_arready` is registered and toggles (`rtl/axi/axi_lite_slave.v:90`). One poll is 5 clocks; one `axi_write` is 4.

## Change
Per image: reset 10, pixel load 6,272 (784 pixels, 2 writes each), start write 4, polls 328,870 (65,774 x 5), result read 4. The total, 335,160 clocks, equals the 3,351,600 ns image spacing at the 10 ns testbench clock with nothing left over. ctrl_start to done is 328,870 clocks, to within one 5-clock poll.

## Full entry from the record

The 500-image regression prints `cycle=65773` for every image. It counts iterations of the status-poll loop in `tb/test_top/test_real_mnist.py` (lines 74 to 82), not clocks. Each iteration waits one edge and then calls `axi_read`, which takes 4 more edges because `s_arready` is registered and toggles (`rtl/axi/axi_lite_slave.v:90`). One poll is 5 clocks; one `axi_write` is 4.

Per image: reset 10, pixel load 6,272 (784 pixels, 2 writes each), start write 4, polls 328,870 (65,774 x 5), result read 4. The total, 335,160 clocks, equals the 3,351,600 ns image spacing at the 10 ns testbench clock with nothing left over. ctrl_start to done is 328,870 clocks, to within one 5-clock poll.

Weight reads per image, from a scratch sim that logged every weight_rom address: each conv1 weight is read 676 times, each conv2 weight 121 times, fc1 and fc2 weights once; 201,184 reads, 61% of the compute clocks. conv_engine reloads its 36 weights at every output position: 5,224 preloads x 38 clocks = 198,512 clocks, 60%. The older figures in the discrepancy note (328,650, 354,951, 361,280, 444,023) come from earlier RTL or retired harnesses and are not reconciled here.

Evidence: docs/evidence/cycle_budget_weight_reads_2026-09-25.txt

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   clocks per image by phase, from the entry
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md entry text, values: 10, 6,272, 328,870, start write 4, result read 4, reset 10, 335,160, 65773 | 28b23b09609b5508 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| cycle_budget_weight_reads_2026-09-25.txt | repo at 3a3fd70: docs/evidence/cycle_budget_weight_reads_2026-09-25.txt | 87282b37387204e8 |
