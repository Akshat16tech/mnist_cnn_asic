# Timing signoff, failed 5: TNS 0 measured, not assumed, 2026-10-02

Entry:    TNS 0 measured, not assumed (docs/journal/DEBUG_JOURNAL.md), classed minor failure / method error
Date:     2026-10-02
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-049, quoted below (other entries named in [brackets])
Final:    timing_passed

## Result
Symptom: the standalone timing table showed the flow's TNS and called the standalone TNS 0 by definition, because every worst slack is positive.

## Cause
A column that can only print 0 proves nothing.

## Change
The committed per-corner scripts, rerun with total and worst negative slack and report_tns, give setup and hold TNS 0.0000 at all 9 corners with worst slacks equal to the committed table to 4 decimals, and setup TNS -4.8226 ns on the 27.0 ns clock fault of [signoff checkers tested with planted faults]. Scope: the same OpenSTA engine, database, SPEF and SDC as the flow through its own script, so this shows the numbers reproduce; it is not a second-tool signoff.

## Full entry from the record

Symptom: the standalone timing table showed the flow's TNS and called the standalone TNS 0 by definition, because every worst slack is positive. A column that can only print 0 proves nothing. The committed per-corner scripts, rerun with total and worst negative slack and report_tns, give setup and hold TNS 0.0000 at all 9 corners with worst slacks equal to the committed table to 4 decimals, and setup TNS -4.8226 ns on the 27.0 ns clock fault of [signoff checkers tested with planted faults]. Scope: the same OpenSTA engine, database, SPEF and SDC as the flow through its own script, so this shows the numbers reproduce; it is not a second-tool signoff. Evidence: docs/evidence/sta_tns_2026-10-02 (a4f2f55).

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   worst setup slack per corner with TNS, and the TNS of the planted 27.0 ns canary
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| tns_table.txt | repo at 3a3fd70: docs/evidence/sta_tns_2026-10-02/tns_table.txt | 08bb1d9c527784cd |
| plot.svg | drawn from tns_table.txt, values: ws_setup per corner, TNS 0.0000 at 9 corners, canary TNS -4.8226 ns | 459b7ef85a2d1965 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/sta_tns_2026-10-02/README.md | 11bb44b9a2d3b173 |
| tns_canary27_max_ss_100C_1v60.log | repo at 3a3fd70: docs/evidence/sta_tns_2026-10-02/tns_canary27_max_ss_100C_1v60.log | b6ef1b6771e9714f |
| tns_max_ff_n40C_1v95.log | repo at 3a3fd70: docs/evidence/sta_tns_2026-10-02/tns_max_ff_n40C_1v95.log | c902e17f9ec7dea1 |
| tns_max_ss_100C_1v60.log | repo at 3a3fd70: docs/evidence/sta_tns_2026-10-02/tns_max_ss_100C_1v60.log | c183af9268ceb061 |
| tns_max_tt_025C_1v80.log | repo at 3a3fd70: docs/evidence/sta_tns_2026-10-02/tns_max_tt_025C_1v80.log | a2b290603dfefb2f |
| tns_min_ff_n40C_1v95.log | repo at 3a3fd70: docs/evidence/sta_tns_2026-10-02/tns_min_ff_n40C_1v95.log | e6f1442573cd3865 |
| tns_min_ss_100C_1v60.log | repo at 3a3fd70: docs/evidence/sta_tns_2026-10-02/tns_min_ss_100C_1v60.log | cce7ea649136cd86 |
| tns_min_tt_025C_1v80.log | repo at 3a3fd70: docs/evidence/sta_tns_2026-10-02/tns_min_tt_025C_1v80.log | 0b47e063405f366b |
