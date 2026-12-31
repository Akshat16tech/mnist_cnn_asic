# Routing and antenna, failed 1: nine-macro DRT run to deliberate stop, 2026-09-14/15

Entry:    nine-macro detailed routing run stopped (docs/journal/DEBUG_JOURNAL.md), classed major failure
Date:     2026-09-14
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-028, quoted below (other entries named in [brackets])
Final:    routing_passed

## Result
Resumed OpenROAD.DetailedRouting from pnr/openlane/runs/sram_v8/42-openroad-resizertimingpostgrt/mnist_cnn_top.odb (9 macros; GRT 0 overflow, 28.38% usage, 6,167,247 um, at GRT_ADJUSTMENT 0.05). Started 2026-09-14 12:24 Stopped 2026-09-15T00:32:52+05:30, SIGTERM to the OpenLane parent, rc=143 Elapsed 10 h 13 m 47 s Iterations 6 started (0th through 5th); iteration 4 completed DRT_OPT_ITERS 64 configured, 5 consumed Highest observed 301,045 (60% of an early iteration) Iter 4 entry 272,855 Iter 4 complete 264,654 [INFO DRT-0199] Number of violations = 264654. Iter 5 progress 264,654 -> 263,536 -> 262,705 -> 261,808 (80%) Terminal 261,808 Total reduction 39,237 from peak (13.0%) Per-iteration iter 4: -8,201 (-3.0%) iter 5: -2,846 across 80% of the pass Final log line "Completing 80% with 261808 violations." "elapsed time = 01:58:02, memory = 3559.44 (MB)." Memory 3.55-3.76 GB RSS throughout; swap 0 at every 30 s sample;

## Cause
(added) Not stated in this entry. Causes: optimistic global routing (routing_failed_2) and the weight ROM in logic (architecture_failed_1).

## Change
(added) None; the run was stopped on purpose. Fix: architecture_failed_1.

## Full entry from the record

Resumed OpenROAD.DetailedRouting from
pnr/openlane/runs/sram_v8/42-openroad-resizertimingpostgrt/mnist_cnn_top.odb
(9 macros; GRT 0 overflow, 28.38% usage, 6,167,247 um, at GRT_ADJUSTMENT 0.05).
Run tag drt_resume_2026-09-14_1224. Detached via setsid, no controlling terminal.

Started           2026-09-14 12:24
Stopped           2026-09-15T00:32:52+05:30, SIGTERM to the OpenLane parent, rc=143
Elapsed           10 h 13 m 47 s
Iterations        6 started (0th through 5th); iteration 4 completed
DRT_OPT_ITERS     64 configured, 5 consumed

Highest observed  306,544   (end of iteration 0, DRT-0199)
Iter 4 entry      272,855
Iter 4 complete   264,654   [INFO DRT-0199] Number of violations = 264654.
Iter 5 progress   264,654 -> 263,536 -> 262,705 -> 261,808 (80%)
Terminal          261,808
Total reduction   44,736 from peak (14.6%)
Per-iteration     iter 4: -8,201 (-3.0%)
                  iter 5: -2,846 across 80% of the pass
Final log line    "Completing 80% with 261808 violations."
                  "elapsed time = 01:58:02, memory = 3559.44 (MB)."

Memory            3.55-3.76 GB RSS throughout; swap 0 at every 30 s sample;
                  RSS released at each iteration boundary
Termination       deliberate. No error, no exception, no OOM in kern.log.

state_out.json        not written
or_metrics_out.json   not written
Run directory and log preserved.

Prior nine-macro DRT attempts, all truncated, none completing an iteration:
  sram_v9_drt       296,362 (DRT-0199 printed, died in 3rd iteration)
  sram_v10_nodiode  203,057 at 60%
  sram_v6, sram_v8  0 at 10% of 0th iteration
  drt2_final        stopped at DRT-0187, no count
  RUN_2026-08-29_00-51-54  no log written

## Files

tool.png   real router log lines of the resumed detailed routing run: violations by iteration
plot.svg   violations by detailed routing iteration of the resumed nine-macro run
plot.png   same plot, 300 dpi


## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from router log DRT-0199 lines in tool.png (iter 0 to 3) and the record (iter 4, 5), values: 306,544, 298,849, 296,362, 272,855 (router log DRT-0199 lines 199, 250, 300, 351); 264,654 and 261,808 (record) | 776fb1cf71c085e9 |
| openroad-detailedrouting.log | run archive drt_resume_2026-09-14_1224.tar, member drt_resume_2026-09-14_1224/01-openroad-detailedrouting/openroad-detailedrouting.log | tar c561b121a2fe2a7b |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
