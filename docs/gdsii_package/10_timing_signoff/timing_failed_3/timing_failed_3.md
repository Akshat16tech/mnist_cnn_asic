# Timing signoff, failed 3: 22% of standard-cell area was hold buffers from one global margin, 2026-09-29

Entry:    hold buffers from one global margin (docs/journal/DEBUG_JOURNAL.md), classed major failure
Date:     2026-09-29
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-037, quoted below (other entries named in [brackets])
Final:    timing_passed

## Result
Symptom: 11,722 repair buffers in run 8; 8,543 of them hold buffers, 85,528 um2, 21.9% of standard-cell area. 2,066 were inserted at the CTS-stage repair and 6,477 at the global-route repair, where GRT_RESIZER_HOLD_SLACK_MARGIN was 0.8 ns against an OpenLane default of 0.05.

## Cause
First hypothesis (mine): 0.8 stood in for the fast corner that was not analysed then. Wrong: commit c6e2163 set it for 27 input-port hold violations (worst -0.466 ns at max_tt in so_6cb33c4), when hold repair did not cover max_tt.

## Change
Since run 8 hold repair runs at max_ss, max_tt, nom_tt and min_ff; run 8's input-port hold worst is +0.821 ns with 44 hold cells on input paths. Fix: margin 0.2 ns in run 10 (2.5 times the measured global-route to RCX hold shift of 0.076 ns at tt; OCV is now in the SDC).

## Full entry from the record

Symptom: 11,722 repair buffers in run 8; 8,543 of them hold buffers, 85,528 um2, 21.9% of standard-cell area. 2,066 were inserted at the CTS-stage repair and 6,477 at the global-route repair, where GRT_RESIZER_HOLD_SLACK_MARGIN was 0.8 ns against an OpenLane default of 0.05. First hypothesis (mine): 0.8 stood in for the fast corner that was not analysed then. Wrong: commit c6e2163 set it for 27 input-port hold violations (worst -0.466 ns at max_tt in so_6cb33c4), when hold repair did not cover max_tt. Since run 8 hold repair runs at max_ss, max_tt, nom_tt and min_ff; run 8's input-port hold worst is +0.821 ns with 44 hold cells on input paths. Fix: margin 0.2 ns in run 10 (2.5 times the measured global-route to RCX hold shift of 0.076 ns at tt; OCV is now in the SDC). Evidence: docs/evidence/n3_n5_n7_hold_2026-09-29/hold_and_fanout_rootcause.txt.

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   run 8 hold buffers split by the repair stage that inserted them
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md entry text, values: 2,066, 6,477, 8,543, 11,722, 21.9%, 0.8 ns, 0.05, 0.2 ns | 65dedc9b8c3c0ba8 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| hold_and_fanout_rootcause.txt | repo at 3a3fd70: docs/evidence/n3_n5_n7_hold_2026-09-29/hold_and_fanout_rootcause.txt | 0ebda15bf2be7d94 |
