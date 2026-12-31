# ECO, failed 1: a larger slew margin moved violations instead of removing them, 2026-09-29

Entry:    slew margin moved violations between corners (docs/journal/DEBUG_JOURNAL.md), classed minor failure / method error
Date:     2026-09-29
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-039, quoted below (other entries named in [brackets])
Final:    eco_passed

## Result
Symptom: run 8 had 10 / 2 / 2 non-SRAM slew violations at max / nom / min ss. Raising the resizer slew margins from 5/10 to 20/20 ([resizer slew margins]) gave 5 / 8 / 5 in run 9: fewer at max_ss, more at the other two.

## Cause
The violators were 2 nets across all ss corners, driven by weak multi-input cells (nor4_1 at 0.822 ns, a2111oi_1 at 0.750 ns) with 2 to 3 loads each: they met the pre-route target and crossed 0.75 ns after detailed routing, where no repair runs. Run 9 also had one fanout net at 17 (12 logic loads plus 5 antenna diodes).

## Change
Fix for run 10: PnR-only max transition 0.6 ns and max fanout 10, signoff limits unchanged at 0.75 ns and 16. Both slews are inside the Liberty's 1.5 ns limit, so timing numbers were valid either way.

## Full entry from the record

Symptom: run 8 had 10 / 2 / 2 non-SRAM slew violations at max / nom / min ss. Raising the resizer slew margins from 5/10 to 20/20 ([resizer slew margins]) gave 5 / 8 / 5 in run 9: fewer at max_ss, more at the other two. The violators were 2 nets across all ss corners, driven by weak multi-input cells (nor4_1 at 0.822 ns, a2111oi_1 at 0.750 ns) with 2 to 3 loads each: they met the pre-route target and crossed 0.75 ns after detailed routing, where no repair runs. Run 9 also had one fanout net at 17 (12 logic loads plus 5 antenna diodes). Fix for run 10: PnR-only max transition 0.6 ns and max fanout 10, signoff limits unchanged at 0.75 ns and 16. Both slews are inside the Liberty's 1.5 ns limit, so timing numbers were valid either way. Evidence: docs/evidence/signoff_run9_2026-09-29.

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   non-SRAM slew violations at the three ss corners, run 8 and run 9
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md entry text, values: 10 / 2 / 2, 5 / 8 / 5 | fb18465c6a97c05e |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/signoff_run9_2026-09-29/README.md | 63e0c0ed0871ef61 |
| run9_fanout_violators.txt | repo at 3a3fd70: docs/evidence/signoff_run9_2026-09-29/run9_fanout_violators.txt | 0e24c41b6b2738d9 |
| run9_final_metrics.json | repo at 3a3fd70: docs/evidence/signoff_run9_2026-09-29/run9_final_metrics.json | 82c0d8ae237f7c05 |
| run9_non_sram_slew_violators.txt | repo at 3a3fd70: docs/evidence/signoff_run9_2026-09-29/run9_non_sram_slew_violators.txt | e6ea13373de4157b |
| run9_sta_summary.rpt | repo at 3a3fd70: docs/evidence/signoff_run9_2026-09-29/run9_sta_summary.rpt | 0ab959c697a7f187 |
