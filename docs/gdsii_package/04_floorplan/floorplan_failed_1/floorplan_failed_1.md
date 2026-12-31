# Floorplan, failed 1: Floorplan results measured on the nine-macro, ROM-in-logic design (closed 2026-09-26)

Entry:    floorplan results measured on the ROM-in-logic design (docs/DECISIONS.md), classed major failure
Date:     2026-09-26
Record:   docs/DECISIONS.md, entry LIM-06, quoted below (other entries named in [brackets])
Final:    floorplan_passed

## Result
The floorplan sweep runs while the weights are still a synthesized ROM. Density, congestion and the winning arrangement would not carry over.

## Cause
If DEC-02 later moves them into SRAM, about 9,510 cells leave the logic (standalone estimate) and two more 455.3 x 446.46 um macros enter, raising macro coverage of the die from 37.8% to 46.2%.

## Change
Closed 2026-09-26: the winning floorplan and the routed run drt_a068e00 use the eleven-macro design with the weights in two SRAM banks (weight_buffer.v, no weight_rom.v in VERILOG_FILES), so these floorplan results no longer rest on the ROM-in-logic netlist.

## Full entry from the record

The floorplan sweep runs while the weights are still a synthesized ROM. If DEC-02
later moves them into SRAM, about 9,510 cells leave the logic (standalone estimate)
and two more 455.3 x 446.46 um macros enter, raising macro coverage of the die from
37.8% to 46.2%. Density, congestion and the winning arrangement would not carry over.
Budget reserved for that case: three runs, repeating the control, the winning
arrangement and one density setting. Expected to carry over unchanged: the
GRT_LAYER_ADJUSTMENTS setting, the antenna strategy, the tap distance and the PDN fix.

Closed 2026-09-26: the winning floorplan and the routed run drt_a068e00 use the
eleven-macro design with the weights in two SRAM banks (weight_buffer.v, no weight_rom.v in
VERILOG_FILES), so these floorplan results no longer rest on the ROM-in-logic netlist.

## Files

tool.png   real lines of the routed run drt_a068e00 summary: the eleven-macro design routes to 0 DRC
plot.svg   not drawn: the record gives no before and after pair to plot

drt_a068e00 step log: not at its archive path (run archive drt_a068e00/). tool.png shows the summary kept in the repo.

## Source

| file | taken from | sha256 |
|---|---|---|
| summary.txt | repo at 3a3fd70: docs/evidence/detailed_route_drt_a068e00/summary.txt | 91da1c6b9668e91d |
| record entry text | repo at 3a3fd70: docs/DECISIONS.md | 182c321d3d1a4777 |
