# Timing signoff, failed 2: the SDC derate left clock-tree and wire variation out, 2026-09-29

Entry:    SDC derate left clock and wire variation out (docs/journal/DEBUG_JOURNAL.md), classed major failure
Date:     2026-09-29
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-036, quoted below (other entries named in [brackets])
Final:    timing_passed

## Result
Symptom: none in the reports; found by auditing the SDC line by line.

## Cause
The SDC applied set_timing_derate -cell_delay -data (5%), which derates data-path cells only. OpenLane's own base.sdc derates clock and data paths, cells and nets. No reason for the narrower form was recorded.

## Change
Measurement before any change: run 8's final database re-timed at all 9 corners with a standalone OpenSTA setup that first reproduced the flow's numbers to 0.001 ns (9 of 9 corners), then with the full derate. Worst setup 1.134 to 0.970 ns (max_ss), worst hold 0.657 to 0.562 ns (min_ff), TNS 0 at every corner. Fix: full derate in both SDCs from run 10.

## Full entry from the record

Symptom: none in the reports; found by auditing the SDC line by line. The SDC applied set_timing_derate -cell_delay -data (5%), which derates data-path cells only. OpenLane's own base.sdc derates clock and data paths, cells and nets. No reason for the narrower form was recorded. Measurement before any change: run 8's final database re-timed at all 9 corners with a standalone OpenSTA setup that first reproduced the flow's numbers to 0.001 ns (9 of 9 corners), then with the full derate. Worst setup 1.134 to 0.970 ns (max_ss), worst hold 0.657 to 0.562 ns (min_ff), TNS 0 at every corner. Fix: full derate in both SDCs from run 10. Evidence: docs/evidence/sdc_derate_n2_2026-09-29.

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   worst setup (max_ss) and worst hold (min_ff) of run 8 with the data-only and the full derate
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md, values: setup 1.134 / 0.970 ns, hold 0.657 / 0.562 ns | 060ef37b54083fcc |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/sdc_derate_n2_2026-09-29/README.md | 23540656cb5c76d3 |
| n2_derate_summary.txt | repo at 3a3fd70: docs/evidence/sdc_derate_n2_2026-09-29/n2_derate_summary.txt | c437abdb456be392 |
