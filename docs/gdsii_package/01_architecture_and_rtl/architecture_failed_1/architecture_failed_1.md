# Architecture, failed 1: weights as ROM logic, global route overflow

Entry:    weight ROM in logic blocked detailed routing (docs/journal/DEBUG_JOURNAL.md), classed major failure, follows nine-macro detailed routing run stopped
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-030
Date:     2026-09-25 to 2026-09-26
Run:      fp_base_707e3eb, 9 macros, 14,344 byte weight ROM synthesized into logic
Layout:   historical run before the SRAM change, not the layout of record (p119_final_t1550_s2b)
Tool:     OpenLane 2.3.10, OpenROAD global_route
Command:  grt_probe.tcl on 36-openroad-resizertimingpostcts/mnist_cnn_top.odb (in tool.png)

## Result

| item | value | source |
|---|---|---|
| GRT overflow, 5 iteration probe | 35,759 | grt_probe.log line 55 |
| overflow on met2 | 19,265 | grt_probe.log line 50 |
| flow stop | GRT-0118 routing congestion too high | summary.txt |
| detailed routing | never finished ([nine-macro detailed routing run stopped]) | DEBUG_JOURNAL.md |
| best density point (40 %) | 32,216 overflow | sweep1_d63dda5.log line 23 |

Placement density moved overflow by 9.4 % at best. No floorplan or density setting
absorbed the ROM wiring.

## Cause

The weight ROM in logic spread wires across the whole die. On the same 2,600 um die,
moving the weights into two SRAM banks removed four fifths of the routing demand
(guide_density_9_vs_11_macros_die2600.json).

## Change

Weights moved to SRAM macros (DEC-02): 9 macros to 11. Passed run in architecture_passed.

## Files

tool.png   real OpenROAD script, log and flow error
plot.svg   overflow by layer and the density sweep, drawn from the logs above

## Source

| file | taken from | sha256 |
|---|---|---|
| grt_probe.log | repo at 3a3fd70: docs/evidence/grt_probe_fp_base_2026-09-25/grt_probe.log | eec1040de9361623 |
| grt_probe.tcl | repo at 3a3fd70: docs/evidence/grt_probe_fp_base_2026-09-25/grt_probe.tcl | 7d495920e7cdd958 |
| summary.txt | repo at 3a3fd70: docs/evidence/grt_probe_fp_base_2026-09-25/summary.txt | dda61c04d10cef1c |
| sweep1_d63dda5.log | repo at 3a3fd70: docs/evidence/sweep_9macro_density_2026-09-25/sweep1_d63dda5.log | 51887d06019d7a05 |
| full congestion report | run archive grt_probe_2026-09-25/grt_probe_congestion.rpt, as recorded in summary.txt |  |
| run fp_base_707e3eb | run folder location being confirmed (the probe read its 36-openroad-resizertimingpostcts odb) |  |
