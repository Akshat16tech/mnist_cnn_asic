# Timing signoff, failed 1: the "ss setup -30.872 ns" was a stale pre-placement number, 2026-09-28

Entry:    stale pre-placement setup number (docs/journal/DEBUG_JOURNAL.md), classed minor failure / method error
Date:     2026-09-28
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-035, quoted below (other entries named in [brackets])
Final:    timing_passed

## Result
Symptom: mid-flow metrics of run 8 showed setup worst slack -30.872 ns at nom_ss, which read as a slow corner failing by 30 ns.

## Cause
Source: the value is written by the pre-PnR STA step (so_3660582 step 12, state_out.json: nom_tt -12.756, nom_ss -30.872, nom_ff +0.946 ns), on the unbuffered synthesis netlist. Mid-PnR STA steps load only the default corner, so every later step carries the ss and ff values unchanged. The negative pre-placement numbers themselves come from unbuffered high-fanout nets (u_fsm.state[3] drives 1,110 loads in the synthesis netlist; docs/evidence/n3_n5_n7_hold_2026-09-29).

## Change
The post-PnR STA, which loads all corners, reports nom_ss setup +1.618 ns. Rule since then: mid-PnR ss and ff metrics are never quoted.

## Full entry from the record

Symptom: mid-flow metrics of run 8 showed setup worst slack -30.872 ns at nom_ss, which read as a slow corner failing by 30 ns. Source: the value is written by the pre-PnR STA step (so_3660582 step 12, state_out.json: nom_tt -12.756, nom_ss -30.872, nom_ff +0.946 ns), on the unbuffered synthesis netlist. Mid-PnR STA steps load only the default corner, so every later step carries the ss and ff values unchanged. The post-PnR STA, which loads all corners, reports nom_ss setup +1.618 ns. Rule since then: mid-PnR ss and ff metrics are never quoted. The negative pre-placement numbers themselves come from unbuffered high-fanout nets (u_fsm.state[3] drives 1,110 loads in the synthesis netlist; docs/evidence/n3_n5_n7_hold_2026-09-29).

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   pre-PnR setup slack per corner against the post-PnR nom_ss value
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md entry text, values: -12.756, -30.872, +0.946, +1.618 | 0a0ee0d6e0a2b68c |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/n3_n5_n7_hold_2026-09-29/README.md | 78f679d5f19c641a |
| hold_and_fanout_rootcause.txt | repo at 3a3fd70: docs/evidence/n3_n5_n7_hold_2026-09-29/hold_and_fanout_rootcause.txt | 0ebda15bf2be7d94 |
| n3_warnings_inventory_v1_incomplete.txt | repo at 3a3fd70: docs/evidence/n3_n5_n7_hold_2026-09-29/n3_warnings_inventory_v1_incomplete.txt | 3291a0205edb9424 |
| n3_warnings_inventory_v2.txt | repo at 3a3fd70: docs/evidence/n3_n5_n7_hold_2026-09-29/n3_warnings_inventory_v2.txt | 3877b2278d70fc54 |
| n5_stage_timing_nom_tt.txt | repo at 3a3fd70: docs/evidence/n3_n5_n7_hold_2026-09-29/n5_stage_timing_nom_tt.txt | bb8ce5b0220e91d7 |
| n7_cell_counts.txt | repo at 3a3fd70: docs/evidence/n3_n5_n7_hold_2026-09-29/n7_cell_counts.txt | da71279f3f690136 |
