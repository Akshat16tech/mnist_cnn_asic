# Timing signoff, failed 9: The ledger's hold buffer column counted one repair step, 2026-10-26

Entry:    ledger counted one hold repair step (docs/journal/DEBUG_JOURNAL.md), classed minor failure / method error
Date:     2026-10-26
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-075, quoted below (other entries named in [brackets])
Final:    timing_passed

## Result
On p89_19ns_ring_c40h10 the post-CTS step (36) logged `RSZ-0032 Inserted 2396 hold buffers` and the post-GRT step (43) `Inserted 872 hold buffers`. The STA step after each one reported 2396 and then 872, and the ledger kept 872. The final netlist has 3268 instances named hold<N>, which is 2396 + 872 exactly, and 3208 of them are dlygate4sd3_1.

## Cause
forensics/ledger.csv fills hold_buf_count from design__instance__count__hold_buffer, and that metric holds only the cells the last resizer timing step inserted.

## Change
Neither log removes a buffer. forensics/hold_buf_recount.csv counts the final netlist of the 52 ledger runs that still have one on disk. The ledger rows stay as written and hold_buf_count keeps its meaning, the last step's insertions. The recount file has the netlist number, and forensics/hold_recount.py rebuilds it.

## Full entry from the record

forensics/ledger.csv fills hold_buf_count from design__instance__count__hold_buffer, and that metric holds only the cells the last resizer timing step inserted. On p89_19ns_ring_c40h10 the post-CTS step (36) logged `RSZ-0032 Inserted 2396 hold buffers` and the post-GRT step (43) `Inserted 872 hold buffers`. The STA step after each one reported 2396 and then 872, and the ledger kept 872. The final netlist has 3268 instances named hold<N>, which is 2396 + 872 exactly, and 3208 of them are dlygate4sd3_1. Neither log removes a buffer.

forensics/hold_buf_recount.csv counts the final netlist of the 52 ledger runs that still have one on disk. In 31 of them the two RSZ-0032 counts add up to the netlist count. The other 21 are resumed or ECO runs with no repair step of their own and are counted from the netlist only. No run disagrees. The 79 runs without a netlist on disk are not counted, p63_19ns_eco among them. Its 3,195 in the README comes from [hold cells follow the hold target, not skew] (2,424 after CTS, 771 after global route), which counted the netlist, so that number was right.

The README, [hold buffers from one global margin], PROBLEMS_SOLVED and WAIVERS all quote netlist totals. Only the ledger column and my own notes used the last step. p83_19ns_axireg had 3267 hold cells, not 896, and p90_19ns_ring_c40h10_ant has 3268, not 872, so moving from the grid to the ring changed the count by one cell. At 10.0096 um2 (tt library) the 3208 dlygate4sd3_1 cells take 32,110.8 um2, 10.97 % of p90's 292,735 um2 of standard-cell area, and the 3268 hold cells are 6.83 % of its 47,871 standard cells. 2396 of them come from the post-CTS step at PL_RESIZER_HOLD_SLACK_MARGIN 0.1, so that step is where a hold sweep has to look first.

The ledger rows stay as written and hold_buf_count keeps its meaning, the last step's insertions. The recount file has the netlist number, and forensics/hold_recount.py rebuilds it.

## Files

tool.png   real lines of the hold buffer recount: post-CTS + post-GRT equals the netlist count, the ledger kept only the last step
plot.svg   hold buffers from the logs, the ledger and the netlist
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md entry text, values: 2396, 872, 3268, 3208 | 564f1619b065bd34 |
| hold_buf_recount.csv | repo at 3a3fd70: analysis/ledgers/hold_buf_recount.csv | a9ff5a455e1c71b6 |
| tool.png | rendered from the lines above | e537b77ec76fe905 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
