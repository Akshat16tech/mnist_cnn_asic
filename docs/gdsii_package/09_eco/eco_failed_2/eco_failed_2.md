# ECO, failed 2: the post-route ECO needed two passes and a workaround for a swapMaster crash, 2026-09-30

Entry:    two-pass post-route ECO (docs/journal/DEBUG_JOURNAL.md), classed major failure
Date:     2026-09-30
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-041, quoted below (other entries named in [brackets])
Final:    eco_passed

## Result
Symptom: run 10 (so_ef854d9) ended with 41 antenna nets and 50 pins.

## Cause
OpenLane 2.3.10 has no post-route antenna step ([post-route antenna repair]). Tool problem found on the way: in OpenROAD ad808fd, swapMaster crashes unless Liberty is read before read_db, and it crashes in the incremental global-route callback, so the script legalizes the swapped cells and runs a full global route (14 s) instead.

## Change
First ECO: 3 slow-corner slew drivers upsized to x2 plus the antenna repair; antenna went 41 to 1 to 0 with 546 diodes and all signoff checks clean (chain so_ef854d9_eco, kept as the fallback). Second (margin) ECO: 22 swaps, antenna 2 to 0 in two loops, 547 diodes. Result (so_ef854d9_eco2): route DRC, KLayout DRC, hybrid Magic DRC, LVS and XOR 0; antenna 0 nets; worst setup +1.446 ns (max_ss), worst hold +0.089 ns (max_ff), TNS 0 at 9 corners with full OCV derate; 0 standard-cell slew, cap or fanout violations; 58,624 instances (+102, the added diodes); wire length +2.76 %; power 22.813 mW against 22.768 mW.

## Full entry from the record

Symptom: run 10 (so_ef854d9) ended with 41 antenna nets and 50 pins. OpenLane 2.3.10 has no post-route antenna step ([post-route antenna repair]). First ECO: 3 slow-corner slew drivers upsized to x2 plus the antenna repair; antenna went 41 to 1 to 0 with 546 diodes and all signoff checks clean (chain so_ef854d9_eco, kept as the fallback). A margin analysis followed: standalone OpenSTA on both final databases at the 3 ss RC corners reproduced the flow exactly. Second (margin) ECO: 22 swaps, antenna 2 to 0 in two loops, 547 diodes. Tool problem found on the way: in OpenROAD ad808fd, swapMaster crashes unless Liberty is read before read_db, and it crashes in the incremental global-route callback, so the script legalizes the swapped cells and runs a full global route (14 s) instead. Result (so_ef854d9_eco2): route DRC, KLayout DRC, hybrid Magic DRC, LVS and XOR 0; antenna 0 nets; worst setup +1.446 ns (max_ss), worst hold +0.089 ns (max_ff), TNS 0 at 9 corners with full OCV derate; 0 standard-cell slew, cap or fanout violations; 58,624 instances (+102, the added diodes); wire length +2.76 %; power 22.813 mW against 22.768 mW. Evidence: docs/evidence/signoff_run10_eco_2026-09-30 (scripts/eco at fd2af44).

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   antenna-violating nets after the flow and after each post-route ECO loop
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md, values: 41 / 1 / 0 | cf2e92e2d09c361c |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/signoff_run10_eco_2026-09-30/README.md | 89ae26764984b8f7 |
| README.txt | repo at 3a3fd70: docs/evidence/signoff_run10_eco_2026-09-30/README.txt | e965da3c16f8980f |
| eco1_antenna_eco.log.txt | repo at 3a3fd70: docs/evidence/signoff_run10_eco_2026-09-30/eco1_antenna_eco.log.txt | 922c21d7908ef320 |
| eco1_chain_metrics_extract.txt | repo at 3a3fd70: docs/evidence/signoff_run10_eco_2026-09-30/eco1_chain_metrics_extract.txt | d13fe12c0ecc5a79 |
| eco2_margin_eco.log.txt | repo at 3a3fd70: docs/evidence/signoff_run10_eco_2026-09-30/eco2_margin_eco.log.txt | d031969f29b4cc70 |
| eco2_metrics.json | repo at 3a3fd70: docs/evidence/signoff_run10_eco_2026-09-30/eco2_metrics.json | 310391675af929c6 |
| eco2_overnight_status.txt | repo at 3a3fd70: docs/evidence/signoff_run10_eco_2026-09-30/eco2_overnight_status.txt | a70425b2ff76e5cd |
| eco2_read.txt | repo at 3a3fd70: docs/evidence/signoff_run10_eco_2026-09-30/eco2_read.txt | e0df25f1fd5e3768 |
