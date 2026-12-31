# Gate-level simulation, failed 1: gate-level runs stopped because Windows went to sleep, not because the netlist hung, 2026-10-01

Entry:    gate-level run stopped by Windows sleep (docs/journal/DEBUG_JOURNAL.md), classed minor failure / method error
Date:     2026-10-01
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-043, quoted below (other entries named in [brackets])
Final:    gls_passed

## Result
Symptom: an earlier gate-level run of image 0 on the signoff netlist stopped partway, with a START line and no END line.

## Cause
The logs of that first run do not record why it stopped. The cause was seen on the next stop: on 2026-10-01 at 00:56:56 Windows suspended mid-run (event 187, Application API) and stopped a multi-day gate-level simulation.

## Change
Fix: scripts/run. run_guarded.sh refuses to launch unless Windows reports AC power and the AC lid action is do-nothing, and holds the machine awake for the run's life; power_watch.sh stops each shard at its next finished image when AC is lost or charge is low, so the run resumes from its result files without losing an image. Limit: an explicit sleep request still suspends the machine.

## Full entry from the record

Symptom: an earlier gate-level run of image 0 on the signoff netlist stopped partway, with a START line and no END line. The same netlist and test, rerun, finished with exit status 0 after 971 s wall and 3,506,340 ns simulated, with simulated time rising steadily to the end: the netlist does not hang (docs/evidence/gls_1img_eco2_2026-09-30). The logs of that first run do not record why it stopped. The cause was seen on the next stop: on 2026-10-01 at 00:56:56 Windows suspended mid-run (event 187, Application API) and stopped a multi-day gate-level simulation. Fix: scripts/run. run_guarded.sh refuses to launch unless Windows reports AC power and the AC lid action is do-nothing, and holds the machine awake for the run's life; power_watch.sh stops each shard at its next finished image when AC is lost or charge is low, so the run resumes from its result files without losing an image. Limit: an explicit sleep request still suspends the machine. Evidence: scripts/run/README.md (ea301e6).

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   not drawn: the record gives no before and after pair to plot

## Source

| file | taken from | sha256 |
|---|---|---|
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| EXTERNAL.md | repo at 3a3fd70: docs/evidence/gls_1img_eco2_2026-09-30/EXTERNAL.md | 94828a87aa119a67 |
| EXTERNAL.txt | repo at 3a3fd70: docs/evidence/gls_1img_eco2_2026-09-30/EXTERNAL.txt | c12f658467e62568 |
| README.md | repo at 3a3fd70: docs/evidence/gls_1img_eco2_2026-09-30/README.md | e75e957a65e0c3a3 |
| only.txt | repo at 3a3fd70: docs/evidence/gls_1img_eco2_2026-09-30/only.txt | 8e8532ccd8efc822 |
| progress.txt | repo at 3a3fd70: docs/evidence/gls_1img_eco2_2026-09-30/progress.txt | 443f162255337e96 |
| run.log | repo at 3a3fd70: docs/evidence/gls_1img_eco2_2026-09-30/run.log | 8f288de17681f6f6 |
| stopped_run.log | repo at 3a3fd70: docs/evidence/gls_1img_eco2_2026-09-30/stopped_run.log | 342d306317114305 |
| stopped_run_tail.txt | repo at 3a3fd70: docs/evidence/gls_1img_eco2_2026-09-30/stopped_run_tail.txt | 37d4c5d0fafb7933 |
