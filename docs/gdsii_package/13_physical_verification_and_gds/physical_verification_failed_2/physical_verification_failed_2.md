# Physical verification and GDS, failed 2: the Magic GDS boundary was twice the die because of a unit mismatch, 2026-10-02

Entry:    Magic GDS boundary twice the die (docs/journal/DEBUG_JOURNAL.md), classed major failure
Date:     2026-10-02
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-050, quoted below (other entries named in [brackets])
Final:    physical_verification_passed

## Result
Symptom: the Magic stream-out of the signoff run draws its prBoundary box (235/4) at 0 to 4,400 um on a 2,200 um die, while the KLayout stream-out draws it at 2,200 um; the drawn layers of the two files XOR to 0.

## Cause
First explanation (mine), from the stream-out log: reading the SRAM GDS rescales Magic's internal grid, and a FIXED_BBOX set before the rescale keeps the old units. Wrong: a reproduction gives box values 0 0 440000 440000 for the 2,200 um box both before and after the GDS read. Cause: OpenLane 2.3.10's mag_gds.tcl sets property FIXED_BBOX from box values, which Magic 8.3.621 returns in internal units (0.005 um under magscale 1 2), while FIXED_BBOX is taken in lambda (0.01 um) and doubled when set; it reads back as 0 0 880000 880000. The SRAM's FIXED_BBOX in the same run is doubled the same way.

## Change
A two-cell test written to GDS and measured in KLayout gives a 4,400 um boundary as OpenLane sets it and 2,200 um with the values halved, with the drawn shape identical. No effect on the drawn layout or on LVS; the shipped GDS is the KLayout stream-out.

## Full entry from the record

Symptom: the Magic stream-out of the signoff run draws its prBoundary box (235/4) at 0 to 4,400 um on a 2,200 um die, while the KLayout stream-out draws it at 2,200 um; the drawn layers of the two files XOR to 0. First explanation (mine), from the stream-out log: reading the SRAM GDS rescales Magic's internal grid, and a FIXED_BBOX set before the rescale keeps the old units. Wrong: a reproduction gives box values 0 0 440000 440000 for the 2,200 um box both before and after the GDS read. Cause: OpenLane 2.3.10's mag_gds.tcl sets property FIXED_BBOX from box values, which Magic 8.3.621 returns in internal units (0.005 um under magscale 1 2), while FIXED_BBOX is taken in lambda (0.01 um) and doubled when set; it reads back as 0 0 880000 880000. The SRAM's FIXED_BBOX in the same run is doubled the same way. A two-cell test written to GDS and measured in KLayout gives a 4,400 um boundary as OpenLane sets it and 2,200 um with the values halved, with the drawn shape identical. No effect on the drawn layout or on LVS; the shipped GDS is the KLayout stream-out. Evidence: docs/evidence/prboundary_rootcause_2026-10-02.

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   prBoundary extent in the Magic and KLayout stream-outs
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md entry text, values: 4,400, 2,200, Magic 8.3.621, XOR to 0 | 9e96392ab959de57 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/prboundary_rootcause_2026-10-02/README.md | 351f70dbdcdfc964 |
| fix.log | repo at 3a3fd70: docs/evidence/prboundary_rootcause_2026-10-02/fix.log | b742c220ff1af452 |
| m235.txt | repo at 3a3fd70: docs/evidence/prboundary_rootcause_2026-10-02/m235.txt | f5b0ce1cd5c988a0 |
| t.log | repo at 3a3fd70: docs/evidence/prboundary_rootcause_2026-10-02/t.log | ada138dc3b93c0bb |
