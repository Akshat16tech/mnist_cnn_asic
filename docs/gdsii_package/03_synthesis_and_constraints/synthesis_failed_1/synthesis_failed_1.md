# Synthesis and constraints, failed 1: The resizer undid my manual buffer sizing

Entry:    resizer undid manual buffer sizing (docs/DECISIONS.md), classed major failure
Date:     2026-09-06
Record:   docs/DECISIONS.md, entry REF-03, quoted below (other entries named in [brackets])
Final:    synthesis_passed

## Result
Ten of twelve were re-sized: | Instance | Intended | After P&R | |---|---|---| | `u_rstbuf_conv` | `buf_16` | `buf_8` | | `u_cbsbuf_a` | `buf_16` | `buf_1` | | `u_rstbuf_featbuf` | `buf_4` | `buf_1` | | `u_rstbuf_imgbuf` | `buf_4` | `buf_1` | | `u_rstbuf_pooltot` | `buf_4` | `buf_1` | `clkbuf_*` cells also appeared on the reset nets for axi, bload and maxpool. `u_rstbuf_conv` was the one deliberately sized up for the heaviest fanout and ended weaker than `u_rstbuf_axi`, which became `clkbuf_16`.

## Cause
The flag only prevents deletion; the resizer can still change the size of a cell. `RSZ_DONT_TOUCH_LIST` was `null` in all 28 runs on disk until 2026-09-06, so the instances were unprotected in every run that exists.

## Change
The buffers are gone (see [RTL fanout split never happened]). Fanout is handled by constraint, which is where it belonged. Commit `4d243e7` deleted every hand-instantiated buffer from `rtl/top/mnist_cnn_top.v`. The list is now empty and the RTL instantiates no standard cells.

## Full entry from the record

What I assumed. `DESIGN_REPAIR_REMOVE_BUFFERS: false` protected the eleven
hand-instantiated reset and bank-select buffers.

What the DEF says. `canonical_v6_rszcorners`,
`53-odb-cellfrequencytables`. Ten of twelve were re-sized:

| Instance | Intended | After P&R |
|---|---|---|
| `u_rstbuf_conv` | `buf_16` | `buf_8` |
| `u_cbsbuf_a` | `buf_16` | `buf_1` |
| `u_rstbuf_featbuf` | `buf_4` | `buf_1` |
| `u_rstbuf_imgbuf` | `buf_4` | `buf_1` |
| `u_rstbuf_pooltot` | `buf_4` | `buf_1` |

`clkbuf_*` cells also appeared on the reset nets for axi, bload and maxpool.
`u_rstbuf_conv` was the one deliberately sized up for the heaviest fanout and
ended weaker than `u_rstbuf_axi`, which became `clkbuf_16`.

Why. The flag only prevents deletion; the resizer can still change the size of a cell. `RSZ_DONT_TOUCH_LIST` was
`null` in all 28 runs on disk until 2026-09-06, so the instances were
unprotected in every run that exists.

The reset domains stayed split, but the resizer changed the size of 10 of the 12 buffers.

What changed. The buffers are gone (see [RTL fanout split never happened]). Fanout is handled by
constraint, which is where it belonged.

Closed 2026-09-23. Commit `4d243e7` deleted every hand-instantiated buffer
from `rtl/top/mnist_cnn_top.v`. Three counts in this entry did not agree, so for
the record: the DEF above came from a run whose RTL held twelve buffers, including
`u_rstbuf_featbuf`, which no longer exists; HEAD held eleven at the time of
removal; and `RSZ_DONT_TOUCH_LIST` listed ten of those eleven, with
`u_rstbuf_imgbuf` never protected at all. The list is now empty and the RTL
instantiates no standard cells.

## Files

tool.png   real STA lines: u_rstbuf_conv is buf_16 before placement and buf_8 after place and route; the dont-touch list is null
plot.svg   not drawn: the record gives no before and after pair to plot

No DEF or netlist kept for this run. The STA reports show only the buffers on a reported path: u_rstbuf_conv buf_16 to buf_8, u_rstbuf_fsm buf_4 after PnR. Other rows of the table: not kept.

## Source

| file | taken from | sha256 |
|---|---|---|
| max.rpt, resolved.json | run archive canonical_v6_rszcorners.tar: step 12 max.rpt (81ff53b3d67e7046), step 55 max.rpt (543c413d124efb65), resolved.json | tar 9807d2ae04aea712 |
| record entry text | repo at 3a3fd70: docs/DECISIONS.md | 182c321d3d1a4777 |
