# Draft report: OpenLane 2.3.10 Magic scripts double macro FIXED_BBOX with Magic 8.3.606 and later

Status: draft, not filed, not yet checked against existing OpenLane 2 or Magic issues.

## Summary

OpenLane 2.3.10 sets FIXED_BBOX from values in internal units (`common/read.tcl` line 79, `def/mag_gds.tcl` lines 47 and 54). Those scripts are written for Magic 8.3.489, which OpenLane 2.3.10 is built against. From Magic 8.3.606, FIXED_BBOX is parsed in lambda, so the same values come out twice as large.

## Evidence

With Magic 8.3.621 on PATH, the Magic GDS of one design put the die boundary at 4,400 um for a 2,200 um die, and all 6 flipped or rotated SRAM macros sat one macro height or width away from their placement; the KLayout GDS of the same run had them in place (15,035,709 differing shapes). With Magic 8.3.489 from rev 0c36365 first on PATH, the die boundary is 2,200 um, all 11 macros sit at the configured placement, and XOR against the KLayout GDS is 0.

## Suggested fix

Pin Magic below 8.3.606 in the environment check, or convert the FIXED_BBOX values to lambda in the two scripts when Magic is 8.3.606 or later.
