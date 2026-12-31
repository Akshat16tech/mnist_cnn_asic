# Architecture, failed 2: linter warnings do not stop the flow

Entry:    linter warnings do not stop the flow (docs/DECISIONS.md), classed minor failure, open
Record:   docs/DECISIONS.md, entry LIM-10
Run:      drt_a068e00, 2026-09-26 (the warnings); p119_final_t1550 (run of record, for comparison)
Tool:     Verilator (lint step of OpenLane 2.3.10); 5.048 in the run of record
Command:  in tool.png, from 01-verilator-lint/COMMANDS of the run of record

## Result

| item | value | source |
|---|---|---|
| TIMESCALEMOD warnings, drt_a068e00 | 442, all on the SRAM blackbox stubs OpenLane generates | DECISIONS.md [linter warnings do not stop the flow] (log not kept) |
| warnings, run of record | 0 | p119_final_t1550 verilator-lint.log |
| ERROR_ON_LINTER_WARNINGS | false | p119_final_t1550 resolved.json |

## Cause

The warnings sat on code the design does not own: the blackbox stubs OpenLane writes
for the SRAM macro. OpenLane's own waiver file does not cover that code.

## Change

None. Turning the switch on would stop every run on files outside rtl/. The run of
record lints clean with the switch off; a warning in rtl/ would still not stop the flow,
which is why this stays stated as an open item.

## Source

| file | taken from | sha256 |
|---|---|---|
| record entry text | repo at 3a3fd70: docs/DECISIONS.md | 182c321d3d1a4777 |
| drt_a068e00 lint log | not kept |  |
| verilator-lint.log | pnr/openlane/runs/p119_final_t1550/01-verilator-lint/verilator-lint.log | 55f9471fc64dcd88 |
| COMMANDS | pnr/openlane/runs/p119_final_t1550/01-verilator-lint/COMMANDS | 3a5eba5efe56bd52 |
| resolved.json | pnr/openlane/runs/p119_final_t1550/resolved.json | d117a48dda3c0d53 |
